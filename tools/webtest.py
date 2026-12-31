#!/usr/bin/env python3
"""Plays the whole game in the web emulator (Node). LANG_DE=1 for German."""
import json, os, struct, subprocess, sys, time, zlib
import robot, vicetest
OUT = sys.argv[1]
class Web(vicetest.Game):
    def __init__(s):
        s.p = subprocess.Popen(['node', robot.ROOT+'/tools/webcore.mjs', robot.ROOT+'/build/web/%s.prg' % ('de' if robot.DE else 'en')],
            stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True)
        s.addr = None
    def ask(s, **q):
        s.p.stdin.write(json.dumps(q)+'\n'); s.p.stdin.flush(); return json.loads(s.p.stdout.readline())
    def mem(s, a, b): return bytes.fromhex(s.ask(mem=[a, b], frames=0)['mem'])
    def go(s): s.ask(frames=8)
    def feed(s, t): s.ask(keys=list(t), frames=4)
    def quit(s): s.p.kill()
    def png(s, name):
        fb = bytes.fromhex(s.ask(fb=1)['fb'])
        rows = b''.join(b'\0'+fb[y*1280:y*1280+1280] for y in range(200))
        c = lambda t, b: struct.pack('>I', len(b))+t+b+struct.pack('>I', zlib.crc32(t+b))
        open(OUT+'/'+name+'.png', 'wb').write(b'\x89PNG\r\n\x1a\n'+c(b'IHDR', struct.pack('>IIBBBBB', 320, 200, 8, 6, 0, 0, 0))+c(b'IDAT', zlib.compress(rows))+c(b'IEND', b''))
vicetest.time = type('T', (), {'sleep': staticmethod(lambda x: None), 'time': staticmethod(time.time)})
g = Web()
g.boot(); g.png('start'); g.cmd('help'); g.png('help')
g.cmd('n'); robot.fight(g, False); g.cmd('save'); print('save:', vicetest.L('Saved.', 'Gespeichert.') in g.text)
g.cmd('w'); g.cmd('load'); print('load:', vicetest.L('Loaded.', 'Geladen.') in g.text, 'room', g.room)
real, rooms = g.cmd, set()
def cmd(c):
    real(c)
    if g.room not in rooms: rooms.add(g.room); g.png('room%02d' % g.room)
g.cmd = cmd
print('result:', robot.play(g, False)); g.png('end'); print('rooms:', len(rooms), 'sound writes:', g.ask()['notes'])
g.feed(b'\r'); g.boot(b'L'); print('load from title: room', g.room); g.quit()
