// Sérialisation fidèle d'une valeur JavaScript en JSON : les fonctions gardent leur code source,
// les tableaux typés passent en base64, les nombres non finis et undefined sont balisés.
window.__velSer = function (v) {
  const stats = { fn: 0, typed: 0, cycles: 0, dom: 0, special: 0 };
  const stack = [];
  const b64 = (u8) => { let s = ''; for (let i = 0; i < u8.length; i += 0x8000) s += String.fromCharCode.apply(null, u8.subarray(i, i + 0x8000)); return btoa(s); };
  function s(x) {
    if (x === undefined) { stats.special++; return { __undef__: 1 }; }
    if (x === null || typeof x === 'string' || typeof x === 'boolean') return x;
    if (typeof x === 'number') { if (Number.isFinite(x)) return x; stats.special++; return { __num__: String(x) }; }
    if (typeof x === 'function') { stats.fn++; return { __fn__: x.toString() }; }
    if (typeof x === 'bigint' || typeof x === 'symbol') { stats.special++; return { __other__: String(x) }; }
    if (ArrayBuffer.isView(x)) { stats.typed++; return { __typed__: x.constructor.name, b64: b64(new Uint8Array(x.buffer, x.byteOffset, x.byteLength)) }; }
    if ((typeof HTMLElement !== 'undefined' && x instanceof HTMLElement) || (typeof Image !== 'undefined' && x instanceof Image)) { stats.dom++; return { __dom__: x.tagName || 'node' }; }
    if (stack.includes(x)) { stats.cycles++; return { __cycle__: 1 }; }
    stack.push(x);
    let r;
    if (Array.isArray(x)) { r = new Array(x.length); for (let i = 0; i < x.length; i++) r[i] = (i in x) ? s(x[i]) : { __hole__: 1 }; }
    else if (x instanceof Map) r = { __map__: [...x.entries()].map(([k, w]) => [s(k), s(w)]) };
    else if (x instanceof Set) r = { __set__: [...x].map(s) };
    else { r = {}; for (const k of Object.keys(x)) r[k] = s(x[k]); }
    stack.pop();
    return r;
  }
  return { value: s(v), stats };
};
// Comparaison profonde entre la valeur vivante et sa forme exportée relue (fonctions comparées par leur source).
window.__velCmp = function (live, exp, path, out) {
  const ser = window.__velSer(live).value;
  const a = JSON.stringify(ser), b = JSON.stringify(exp);
  if (a !== b) out.push(path);
};
// Relecture : reconstruit les valeurs JavaScript à partir du JSON exporté (fonctions gardées sous forme de source).
window.__velDeser = function (x) {
  if (x === null || typeof x !== 'object') return x;
  if (Array.isArray(x)) return x.map(window.__velDeser);
  if ('__undef__' in x) return undefined;
  if ('__num__' in x) return Number(x.__num__);
  if ('__fn__' in x) return { __src__: x.__fn__ };
  if ('__typed__' in x) { const bin = atob(x.b64); const u8 = new Uint8Array(bin.length); for (let i = 0; i < bin.length; i++) u8[i] = bin.charCodeAt(i); return new (window[x.__typed__])(u8.buffer); }
  if ('__map__' in x) return new Map(x.__map__.map(([k, v]) => [window.__velDeser(k), window.__velDeser(v)]));
  if ('__set__' in x) return new Set(x.__set__.map(window.__velDeser));
  const r = {}; for (const k of Object.keys(x)) r[k] = window.__velDeser(x[k]); return r;
};
// Égalité profonde indépendante du sérialiseur : renvoie le premier chemin différent, ou null.
window.__velEq = function (a, b, path) {
  if (typeof a === 'function') return (b && b.__src__ === a.toString()) ? null : path + ' (fonction)';
  if (typeof a === 'number' && Number.isNaN(a)) return Number.isNaN(b) ? null : path;
  if (a === b) return null;
  if (a === null || b === null || typeof a !== 'object' || typeof b !== 'object') return path + ' : ' + String(a).slice(0, 40) + ' ≠ ' + String(b).slice(0, 40);
  if (ArrayBuffer.isView(a)) { if (!ArrayBuffer.isView(b) || a.length !== b.length || a.constructor !== b.constructor) return path + ' (tableau typé)'; for (let i = 0; i < a.length; i++) if (a[i] !== b[i]) return path + '[' + i + ']'; return null; }
  if (Array.isArray(a) !== Array.isArray(b)) return path + ' (tableau / objet)';
  if (a instanceof HTMLElement || a instanceof Image) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  if (ka.length !== kb.length || ka.some((k, i) => k !== kb[i])) return path + ' (clés ou ordre des clés)';
  for (const k of ka) { const d = window.__velEq(a[k], b[k], path + '.' + k); if (d) return d; }
  return null;
};
