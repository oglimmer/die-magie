// Runs web/c64.js without a browser. One JSON request per line on stdin, one answer per line.
import { readFileSync } from 'node:fs';
import { createInterface } from 'node:readline';
import { C64 } from '../web/c64.js';
const root = new URL('..', import.meta.url).pathname, disk = {};
const c = new C64(new Uint8Array(readFileSync(process.argv[2])), new Uint8Array(readFileSync(root + 'web/font.bin')), {
  load: n => /^p\d\d$/.test(n) ? new Uint8Array(readFileSync(root + 'build/web/pics/' + n + '.pic')) : disk[n] ?? null,
  save: (n, d) => { disk[n] = d; return true; },
}, 12345);
let notes = 0;
for await (const l of createInterface({input: process.stdin})) {
  const q = JSON.parse(l);
  if (q.keys) c.keys.push(...q.keys);
  for (let i = 0; i < (q.frames ?? 0); i++) { c.frame(); notes += c.sid.length; c.sid = []; if (c.waiting) await new Promise(r => setTimeout(r)); }
  const out = {notes};
  if (q.mem) out.mem = Buffer.from(c.ram.subarray(q.mem[0], q.mem[1] + 1)).toString('hex');
  if (q.fb) out.fb = Buffer.from(c.fb.buffer).toString('hex');
  console.log(JSON.stringify(out));
}
