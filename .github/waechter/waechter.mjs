// waechter.mjs: vergleicht die veröffentlichten Versionen mit den zuletzt getesteten und meldet Unterschiede als Issue.
// Läuft täglich bei GitHub (.github/workflows/waechter.yml). Ändert nie Dateien im Repo.
// Ansehen, ohne etwas anzulegen: node .github/waechter/waechter.mjs --probe
import fs from 'fs'; import path from 'path'; import { fileURLToPath } from 'url';
import { frageAlle } from './quellen.mjs';

export const WARNUNG = 45, ERINNERUNG = 55, ABSCHALTUNG = 60; // Tage ohne Commit; nach 60 schaltet GitHub den Zeitplan ab
const TAG = 86400000;

const marke = (art, daten) => `<!-- waechter:${art} ${JSON.stringify(daten)} -->`;
/** Angaben, die ein früherer Lauf unsichtbar ins Issue geschrieben hat; null = nicht von dieser Art */
export function liesMarke(issue, art) {
  const m = new RegExp(`<!-- waechter:${art} (\\{.*?\\}) -->`).exec(issue.body || '');
  try { return m && JSON.parse(m[1]); } catch { return null; }
}
const adresse = q => q.guid ? `https://reforger.armaplatform.com/workshop/${q.guid}` : 'https://store.steampowered.com/news/app/1874880';

function updateText(quellen, getestet, versionen) {
  const zeilen = quellen.filter(q => versionen[q.name]).map(q => `| [${q.name}](${adresse(q)}) | ${getestet[q.name] ?? 'noch nicht getestet'} | ${versionen[q.name]} |`);
  return ['Diese Versionen sind veröffentlicht, aber noch nicht mit dieser Mod getestet:', '', '| Was | Zuletzt getestet | Veröffentlicht |', '|---|---|---|', ...zeilen, '',
    'Nach einem erfolgreichen Test kommen die Versionen in `.github/waechter/waechter.json`, dann wird dieses Issue geschlossen.', '', marke('update', versionen)].join('\n');
}
function pauseText(tage, commit, stufe) {
  return [`Der letzte Commit in diesem Repo ist ${tage} Tage alt. Nach ${ABSCHALTUNG} Tagen ohne Aktivität schaltet GitHub zeitgesteuerte Abläufe in öffentlichen Repos ab. Dann meldet dieser Wächter keine Updates mehr.`, '',
    '**Soll er weiterlaufen?**', '- Vorher: irgendeinen Commit hochladen.', '- Danach: unter Actions den Ablauf „Wächter“ öffnen und „Enable workflow“ drücken.', '', 'Soll er ruhen, ist nichts zu tun.', '', marke('pause', { commit, stufe })].join('\n');
}

/**
 * Was ist zu tun? Ohne Netz und ohne Uhr, damit die Gegenproben jeden Fall prüfen können.
 * issues: neueste zuerst, nur vom Wächter selbst angelegte. ausfaelle: wie viele Läufe direkt davor gescheitert sind.
 */
export function entscheide({ quellen, getestet, online, issues, commit, jetzt, ausfaelle = 0 }) {
  const r = [], finde = art => issues.map(i => ({ i, m: liesMarke(i, art) })).filter(x => x.m);

  const neu = quellen.filter(q => !online[q.name].fehler && online[q.name].version !== getestet[q.name]), letztes = finde('update')[0];
  if (neu.some(q => letztes?.m[q.name] !== online[q.name].version)) {
    const offen = letztes?.i.state === 'open', versionen = Object.fromEntries(neu.map(q => [q.name, online[q.name].version]));
    // Was offen gemeldet ist und heute nur nicht abrufbar war, bleibt stehen
    if (offen) for (const q of quellen) if (online[q.name].fehler && letztes.m[q.name] && letztes.m[q.name] !== getestet[q.name]) versionen[q.name] = letztes.m[q.name];
    const frisch = neu.filter(q => letztes?.m[q.name] !== online[q.name].version).map(q => `${q.name} ${online[q.name].version}`), body = updateText(quellen, getestet, versionen);
    r.push(offen ? { art: 'ergaenzen', nummer: letztes.i.number, body, kommentar: `Neu dazugekommen: ${frisch.join(', ')}` }
      : { art: 'anlegen', titel: `Testen: ${frisch.length > 2 ? `${frisch[0]} und ${frisch.length - 1} weitere` : frisch.join(', ')}`, body });
  }

  const tage = Math.floor((jetzt - Date.parse(commit.datum)) / TAG), pause = finde('pause').find(x => x.m.commit === commit.sha);
  if (tage >= WARNUNG && !pause) r.push({ art: 'anlegen', titel: `Wächter pausiert in ${Math.max(0, ABSCHALTUNG - tage)} Tagen`, body: pauseText(tage, commit.sha, tage >= ERINNERUNG ? 2 : 1) });
  else if (tage >= ERINNERUNG && pause.i.state === 'open' && pause.m.stufe < 2) r.push({ art: 'ergaenzen', nummer: pause.i.number, body: pauseText(tage, commit.sha, 2), kommentar: `Erinnerung: In ${Math.max(0, ABSCHALTUNG - tage)} Tagen schaltet GitHub den Wächter ab.` });

  const gestoert = quellen.filter(q => online[q.name].fehler);
  if (gestoert.length && ausfaelle >= 2 && !finde('ausfall').some(x => x.i.state === 'open')) r.push({ art: 'anlegen', titel: 'Wächter: Versionen nicht abrufbar',
    body: ['Seit mindestens drei Läufen lassen sich nicht alle Versionen abfragen. Solange bleiben Updates dort unbemerkt.', '', ...gestoert.map(q => `- [${q.name}](${adresse(q)}): ${online[q.name].fehler}`), '', marke('ausfall', {})].join('\n') });
  return { aktionen: r, gestoert: gestoert.map(q => q.name) };
}

async function github(pfad, methode = 'GET', daten) {
  const schluessel = process.env.GITHUB_TOKEN;
  const r = await fetch(`https://api.github.com/repos/${pfad}`, { method: methode, body: daten && JSON.stringify(daten), signal: AbortSignal.timeout(30000),
    headers: { accept: 'application/vnd.github+json', 'user-agent': 'waechter', ...(schluessel ? { authorization: `Bearer ${schluessel}` } : {}) } });
  if (!r.ok) throw new Error(`GitHub ${methode} ${pfad}: HTTP ${r.status}`);
  return r.json();
}

async function lauf(probe) {
  const k = JSON.parse(fs.readFileSync(path.join(path.dirname(fileURLToPath(import.meta.url)), 'waechter.json'), 'utf8')), repo = process.env.GITHUB_REPOSITORY || k.repo;
  let online = await frageAlle(k.quellen);
  for (let i = 0; i < 2 && Object.values(online).some(o => o.fehler); i++) { // kurze Störung: nur die Ausfälle noch einmal fragen
    await new Promise(r => setTimeout(r, 10000)); online = { ...online, ...await frageAlle(k.quellen.filter(q => online[q.name].fehler)) };
  }
  const [alle, [c]] = await Promise.all([github(`${repo}/issues?state=all&per_page=100`), github(`${repo}/commits?per_page=1`)]);
  const issues = alle.filter(i => i.user?.login === 'github-actions[bot]'); // fremde Issues könnten dieselbe Marke tragen
  let ausfaelle = 0;
  if (Object.values(online).some(o => o.fehler) && !probe) for (const l of (await github(`${repo}/actions/workflows/waechter.yml/runs?status=completed&per_page=2`)).workflow_runs) { if (l.conclusion !== 'failure') break; ausfaelle++; }

  const { aktionen, gestoert } = entscheide({ quellen: k.quellen, getestet: k.zuletztGetestet, online, issues, commit: { sha: c.sha, datum: c.commit.committer.date }, jetzt: Date.now(), ausfaelle });
  for (const q of k.quellen) console.log(`${q.name}: getestet ${k.zuletztGetestet[q.name] ?? 'noch nie'}, veröffentlicht ${online[q.name].version ?? online[q.name].fehler}`);
  for (const a of aktionen) {
    if (probe) { console.log(`\nWÜRDE ${a.art}: ${a.titel || '#' + a.nummer + ' ' + a.kommentar}\n${a.body}`); continue; }
    if (a.art === 'anlegen') { const i = await github(`${repo}/issues`, 'POST', { title: a.titel, body: a.body, assignees: [repo.split('/')[0]] }); console.log(`Issue ${i.number} angelegt: ${a.titel}`); }
    else { await github(`${repo}/issues/${a.nummer}`, 'PATCH', { body: a.body }); await github(`${repo}/issues/${a.nummer}/comments`, 'POST', { body: a.kommentar }); console.log(`Issue ${a.nummer} ergänzt: ${a.kommentar}`); }
  }
  if (!aktionen.length) console.log('Nichts Neues zu melden.');
  if (gestoert.length) console.log('Nicht abrufbar: ' + gestoert.join(', '));
  return gestoert.length ? 1 : 0; // ein roter Lauf ist zugleich der Zähler für die Ausfallmeldung
}

if (process.argv[1] && path.resolve(process.argv[1]) === fileURLToPath(import.meta.url)) process.exitCode = await lauf(process.argv.includes('--probe'));
