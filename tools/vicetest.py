#!/usr/bin/env python3
"""Plays the real C64 game in VICE (binary monitor). Saves PNG pictures."""
import os, socket, struct, subprocess, sys, time, zlib
import robot
OUT = sys.argv[1]; PORT = 6534 if robot.DE else 6533
DE = robot.DE
L = lambda en, de: de if DE else en
class Vice:
    def __init__(s, *args):
        s.p = subprocess.Popen(['x64sc','-default','-minimized','-warp','-sounddev','dummy','-binarymonitor',
            '-binarymonitoraddress','ip4://127.0.0.1:%d' % PORT, '-trapdevice8','+drive8truedrive', *args], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        for _ in range(100):
            try: s.s = socket.create_connection(('127.0.0.1', PORT)); break
            except OSError: time.sleep(.2)
        s.id = 0; s.addr = None
    def rx(s, n):
        b = b''
        while len(b) < n:
            c = s.s.recv(n-len(b)); assert c, 'VICE closed'; b += c
        return b
    def req(s, cmd, body=b''):
        s.id += 1
        s.s.sendall(struct.pack('<BBIIB', 2, 2, len(body), s.id, cmd)+body)
        while True:
            h = s.rx(12); ln, = struct.unpack('<I', h[2:6]); rid, = struct.unpack('<I', h[8:12])
            b = s.rx(ln)
            if rid == s.id: assert h[7] == 0, (hex(cmd), h[7]); return b
    def mem(s, a, b):
        r = s.req(1, struct.pack('<BHHBH', 0, a, b, 0, 0)); return r[2:]
    def go(s): s.req(0xaa)
    def feed(s, t): s.req(0x72, bytes([len(t)])+t); s.go()
    def screen(s):
        m = s.mem(0xC400, 0xC7E7); s.go()
        def ch(c):
            c &= 127
            return chr(c+96) if 1 <= c <= 26 else chr(c) if 32 <= c < 91 else '#'
        return [''.join(ch(c) for c in m[i*40:i*40+40]) for i in range(25)]
    def png(s, name):
        d = s.req(0x84, b'\x01\x00')
        ln, w, h, x, y, iw, ih, bpp = struct.unpack('<IHHHHHHB', d[:17])
        px = d[4+ln:][4:] if False else d[-w*h:]
        p = s.req(0x91, b'\x01'); s.go()
        n, = struct.unpack('<H', p[:2]); pal = b''.join(p[2+i*4+1:2+i*4+4] for i in range(n))
        rows = b''.join(b'\0'+px[(y+r)*w+x:(y+r)*w+x+iw] for r in range(ih))
        c = lambda t, b: struct.pack('>I', len(b))+t+b+struct.pack('>I', zlib.crc32(t+b))
        open(OUT+'/'+name+'.png','wb').write(b'\x89PNG\r\n\x1a\n'+c(b'IHDR',struct.pack('>IIBBBBB',iw,ih,8,3,0,0,0))
            +c(b'PLTE',pal)+c(b'IDAT',zlib.compress(rows))+c(b'IEND',b''))
    def until(s, f, t=60):
        e = time.time()+t
        while time.time() < e:
            x = s.screen()
            if f(x): return x
            if any(L('-- key --', '-- Taste --') in l for l in x[20:]) : s.feed(b' ')
            time.sleep(.03)
        raise RuntimeError('timeout\n'+'\n'.join(x))
    def quit(s):
        try: s.req(0xbb)
        except Exception: pass
        s.p.wait(20)

class Game(Vice):
    text = ''
    def boot(s, key=b'N', hero=b'1'):
        s.until(lambda x: L('load game', 'l = laden') in ' '.join(x), 120); time.sleep(.5); s.png('title')
        s.feed(key)
        if key == b'N':
            s.until(lambda x: L('Press 1', 'cke 1, 2') in ' '.join(x)); s.feed(hero)
            s.until(lambda x: L('Type HELP', '(HILFE') in ' '.join(x)); s.png('intro'); s.feed(b' ')
        s.wait()
    def wait(s):
        # ready = the game stands at "> " with an empty line and the turn is over
        def ready(x):
            s.last = x
            if 'RETURN.' in ' '.join(x): return True
            y = max(i for i in range(25) if x[i].strip()) if any(l.strip() for l in x) else 0
            return x[y][:2] == '> ' and not x[y][2:].replace('#','').strip()
        s.until(ready); s.text = '\n'.join(s.last)
        if 'RETURN.' in s.text: s.end = s.text; raise robot.Dead
        if s.addr is None:
            m = s.mem(0x0800, 0xCFFF); s.go()
            s.addr = 0x0800+m.rindex(b'\xc4\xcd\x31\x00')
        g = s.mem(s.addr, s.addr+37); s.go()
        s.room=g[4]; s.hp,s.maxhp,s.mp,s.maxmp,s.gold=g[7:12]; s.score=g[13]; s.spells=g[17]; s.foe=g[19]; s.potion=g[23+12]
    def cmd(s, c):
        c = robot.tr(c)
        for i in range(0, len(c), 8): s.feed(c[i:i+8].upper().encode()); time.sleep(.05)
        s.until(lambda x: any(c.lower() == l[2:].replace('#','').strip().lower() for l in x if l[:2]=='> '), 20)
        s.feed(b'\r'); time.sleep(.12); s.wait()
        if s.n in s.shots: pass
        s.n += 1
    n = 0; shots = ()

if __name__ == '__main__':
    d64 = OUT+'/test.d64'
    open(d64,'wb').write(open(robot.ROOT+'/build/diemagie%s.d64' % L('', '-de') + '','rb').read())
    g = Game('-autostart', d64)
    try:
        g.boot(); g.png('start')
        g.cmd('help'); g.png('help')
        g.cmd('n'); robot.fight(g, False); g.cmd('save'); print('save:', L('Saved.', 'Gespeichert.') in g.text)
        g.cmd('w'); robot.fight(g, False)
        g.cmd('load'); print('load:', L('Loaded.', 'Geladen.') in g.text, 'room', g.room)
        g.cmd('save'); print('save again:', g.text.count(L('Saved.', 'Gespeichert.')), 'x Saved on screen')
        if DE:      # umlaut keys : ; @
            g.feed(b'\r'); time.sleep(.2); g.feed(b'B;UME '); g.feed(b'@:;'); time.sleep(.3); g.png('umlaut')
            g.feed(b'\x14'*9); time.sleep(.4); g.cmd('stats'); g.png('stats')
        g.cmd('pics'); g.png('picsoff'); g.cmd('map'); g.png('mapfull'); g.cmd('pics')
        real = g.cmd; rooms = set()
        def cmd(c):
            real(c)
            if c == 'map': g.png('map')
            if g.foe and g.room == robot.SPIDER: g.png('fight')
            if g.room not in rooms: rooms.add(g.room); g.png('room%02d' % g.room)
            if c == 'open coffin': g.png('crypt')
        g.cmd = cmd
        r = robot.play(g, False); g.png('end'); print('result:', r); print(g.end)
        g.feed(b'\r'); g.until(lambda x: L('load game', 'l = laden') in ' '.join(x)); g.boot(b'L'); print('load from title: room', g.room)
    finally:
        g.quit()
    print(subprocess.run(['c1541', d64, '-list'], capture_output=True, text=True).stdout)
