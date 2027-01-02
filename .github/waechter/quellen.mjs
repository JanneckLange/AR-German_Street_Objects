// quellen.mjs: veröffentlichte Versionen abfragen. Nur Node, keine Pakete und keine Pfade dieses PCs, damit es auch bei GitHub läuft.

async function hole(url) {
  const r = await fetch(url, { headers: { 'user-agent': 'Mozilla/5.0' }, cache: 'no-store', signal: AbortSignal.timeout(30000) });
  if (!r.ok) throw new Error(`HTTP ${r.status}`);
  return r.text();
}

/** Die Angaben landen in Issues: nur einfache Versionsnummern durchlassen */
const geprueft = v => { if (!/^[\w.-]{1,40}$/.test(v)) throw new Error('unerwartete Versionsangabe'); return String(v); };

/** Build-Nummer im öffentlichen Zweig. steamcmd.net ist ein Drittanbieter, Valve bietet dafür keine offene Abfrage */
export async function steamBuild(app) {
  const zweig = JSON.parse(await hole(`https://api.steamcmd.net/v1/info/${app}`)).data?.[app]?.depots?.branches?.public;
  if (!zweig?.buildid) throw new Error('Antwort ohne Build-Nummer');
  return { version: geprueft(zweig.buildid), datum: zweig.timeupdated ? new Date(zweig.timeupdated * 1000).toISOString().slice(0, 10) : null };
}

/** Version laut Workshop-Seite. Der Zusatz t= umgeht den Zwischenspeicher, sonst kommt eine Stunden alte Kopie */
export async function workshop(guid) {
  const seite = await hole(`https://reforger.armaplatform.com/workshop/${guid}?t=${Date.now()}`);
  const daten = /<script id="__NEXT_DATA__"[^>]*>([\s\S]*?)<\/script>/.exec(seite)?.[1];
  const a = daten && JSON.parse(daten).props?.pageProps?.asset;
  if (!a?.currentVersionNumber) throw new Error('Seite ohne Versionsangabe');
  return { version: geprueft(a.currentVersionNumber), datum: a.updatedAt?.slice(0, 10) ?? null, spiel: a.gameVersion ?? null };
}

/** Alles gleichzeitig abfragen. Ein Ausfall steht als { fehler } da und reißt die übrigen nicht mit */
export async function frageAlle(liste) {
  const paare = await Promise.all(liste.map(async e => {
    try { return [e.name, await (e.app ? steamBuild(e.app) : workshop(e.guid))]; } catch (f) { return [e.name, { fehler: f.message }]; }
  }));
  return Object.fromEntries(paare);
}
