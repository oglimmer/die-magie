import { C64 } from './c64.js';
import { boot } from './boot.js';

const $ = id => document.getElementById(id);
const want = new URLSearchParams(location.search).get('lang');
// navigator.languages is the Accept-Language list of the browser, best language first
const lang = [want, ...navigator.languages].map(l => l?.slice(0, 2).toLowerCase()).find(l => l === 'de' || l === 'en') ?? 'en';
const T = {
  de: {other: 'English', lic: 'Lizenzen', on: 'Ton aus', off: 'Ton an', hint: 'Klicke oder tippe auf das Bild. Dann schreibe Befehle wie NIMM AXT und drücke Return. Spielstände bleiben in diesem Browser.', err: 'Das Spiel konnte nicht geladen werden. Bitte lade die Seite neu.', input: 'Befehl eingeben'},
  en: {other: 'Deutsch', lic: 'Licenses', on: 'Sound off', off: 'Sound on', hint: 'Click or tap the picture. Then type commands like TAKE AXE and press Return. Saved games stay in this browser.', err: 'The game could not be loaded. Please reload the page.', input: 'Type a command'},
}[lang];
document.documentElement.lang = lang;
$('lang').textContent = T.other; $('lang').href = '?lang=' + (lang === 'de' ? 'en' : 'de'); $('lang').lang = lang === 'de' ? 'en' : 'de';
$('lic').textContent = T.lic;
$('hint').textContent = T.hint; $('type').setAttribute('aria-label', T.input);

const get = async f => { const r = await fetch(f); if (!r.ok) throw new Error(f); return new Uint8Array(await r.arrayBuffer()); };
const slot = name => 'diemagie.' + lang + '.' + name;
const files = {
  load(name) {
    if (/^p\d\d$/.test(name)) return get('pics/' + name + '.pic');
    const s = localStorage.getItem(slot(name));
    return s ? Uint8Array.from(atob(s), c => c.charCodeAt(0)) : null;
  },
  save(name, bytes) {
    try { localStorage.setItem(slot(name), btoa(String.fromCharCode(...bytes))); return true; } catch { return false; }
  },
};

// ---- sound: browsers allow it only after a key or a click ----
let audio, sid, sound = true;
async function startAudio() {
  if (audio) { if (sound && audio.state !== 'running') audio.resume(); return; }
  audio = new AudioContext();
  try {
    await audio.audioWorklet.addModule('sid.js');
    sid = new AudioWorkletNode(audio, 'sid', {outputChannelCount: [1]});
    sid.connect(audio.destination);
    sid.port.postMessage(Array.from(c64.io.subarray(0x400, 0x419)).flatMap((v, i) => [i, v]));
  } catch (e) { console.warn('no sound', e); }
}
$('sound').textContent = T.on;
$('sound').onclick = () => {
  sound = !sound; $('sound').textContent = sound ? T.on : T.off;
  if (!sound) audio?.suspend(); else startAudio();
  $('type').focus();
};

// ---- keyboard ----
let c64, skipped = false;
const SPECIAL = {Enter: 13, Backspace: 20, F1: 0x85, F3: 0x86, F5: 0x87, F7: 0x88};
const UML = {'ä': ';', 'ö': ':', 'ü': '@', 'ß': 'ss'};      // the game reads : ; @ as umlauts
function send(text) {
  for (let ch of text.toLowerCase()) {
    if (UML[ch]) ch = lang === 'de' ? UML[ch] : '';
    else if (';:@'.includes(ch) && lang === 'de') continue;
    for (const c of ch) { const k = c.toUpperCase().charCodeAt(0); if (k >= 32 && k <= 90 && c64.keys.length < 60) c64.keys.push(k); }
  }
}
addEventListener('keydown', e => {
  if (e.ctrlKey || e.metaKey || e.altKey && e.key.length > 1) return;
  if (!c64) {                                  // start screen: any key goes on
    if (e.key.length === 1 || SPECIAL[e.key] || e.key === 'Escape') { skipped = true; e.preventDefault(); }
    return;
  }
  if (e.target.closest?.('a,button') && (e.key === 'Enter' || e.key === ' ')) return;
  if (SPECIAL[e.key]) c64.keys.push(SPECIAL[e.key]);
  else if (e.key.length === 1 && !e.isComposing) send(e.key);
  else return;                                  // phones: see the input event below
  e.preventDefault(); startAudio();
});
// phone keyboards (with word suggestions) only change the text field: send the difference
const box = $('type'), EMPTY = '  ';
let last = box.value = EMPTY;
box.addEventListener('input', () => {
  const now = box.value; let i = 0;
  while (i < last.length && i < now.length && last[i] === now[i]) i++;
  for (let k = i; k < last.length; k++) c64?.keys.push(20);
  if (c64) send(now.slice(i));
  last = now; startAudio();
  if (now.length < 1 || now.length > 60) last = box.value = EMPTY;
});
$('screen').onclick = () => { box.focus(); box.setSelectionRange(99, 99); if (c64) startAudio(); else skipped = true; };

// ---- run ----
const canvas = $('screen').getContext('2d'), img = canvas.createImageData(320, 200), pix = new Uint32Array(img.data.buffer);
let t0 = 0;
function loop(t) {
  if (t - t0 > 200) t0 = t - 20;                // the tab was asleep: do not catch up
  let n = 0;
  try {
    while (t - t0 >= 20) {
      c64.frame(); t0 += 20; n++;
      if (sid) sid.port.postMessage(c64.sid);
      c64.sid = [];
    }
  } catch (e) { console.error(e); $('hint').textContent = T.err; return; }
  if (n) { pix.set(c64.fb); canvas.putImageData(img, 0, 0); }
  requestAnimationFrame(loop);
}
try {
  const [prg, font] = await Promise.all([get(lang + '.prg'), get('font.bin')]);
  document.documentElement.classList.add('boot');
  await boot(font, pix, () => canvas.putImageData(img, 0, 0), () => skipped);
  document.documentElement.classList.remove('boot');
  c64 = new C64(prg, font, files, Math.random() * 65536 | 0);
  requestAnimationFrame(t => { t0 = t; loop(t); });
} catch (e) { console.error(e); $('hint').textContent = T.err; }
