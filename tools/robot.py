#!/usr/bin/env python3
"""Plays Die Magie from start to end with a fixed plan.
   python3 tools/robot.py           -> many games in the Mac test build
   python3 tools/robot.py -v 1 0    -> show one game (hero 1-3, seed)"""
import os, subprocess, sys
from collections import Counter, deque
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EDGE,OAK,FAIRY,HUT,BRIDGE,SPIDER,DRAGON,CROSS,VILLAGE,TAVERN,SWAMP,WITCH,GRAVE,\
SMITH,STONES,CRYPT,MINE,CAVE,TOWER,HEART = range(1, 21)
EX = {EDGE:{'n':OAK},OAK:{'n':BRIDGE,'e':FAIRY,'s':EDGE,'w':HUT},FAIRY:{'e':SPIDER,'w':OAK},
 HUT:{'e':OAK},BRIDGE:{'n':CROSS,'s':OAK},SPIDER:{'w':FAIRY},DRAGON:{'w':CAVE},
 CROSS:{'n':STONES,'e':VILLAGE,'s':BRIDGE,'w':SWAMP},VILLAGE:{'e':SMITH,'s':TAVERN,'w':CROSS},
 TAVERN:{'n':VILLAGE},SWAMP:{'e':CROSS,'s':GRAVE,'w':WITCH},WITCH:{'e':SWAMP},
 GRAVE:{'n':SWAMP,'d':CRYPT},SMITH:{'w':VILLAGE},STONES:{'n':TOWER,'e':MINE,'s':CROSS},
 CRYPT:{'u':GRAVE},MINE:{'e':CAVE,'w':STONES},CAVE:{'e':DRAGON,'w':MINE},
 TOWER:{'s':STONES,'u':HEART},HEART:{'d':TOWER}}

DE = bool(os.environ.get('LANG_DE'))
class Dead(Exception): pass

class Host:
    def __init__(s, hero, seed, verbose=False):
        s.v = verbose; s.log = ''
        s.p = subprocess.Popen([ROOT+'/build/host'+('-de' if DE else '')], stdin=subprocess.PIPE,
            stdout=subprocess.PIPE, env=dict(os.environ, SEED=str(seed)))
        s.p.stdin.write(b'n\n%d\n\n' % hero); s.p.stdin.flush(); s.read()
    def read(s):
        b = b''
        while not (b.endswith(b'\n> ') or b.endswith(b'RETURN.\n')):
            c = s.p.stdout.read(1)
            if not c: raise RuntimeError('game crashed: ' + b.decode('latin1'))
            b += c
        t = b.decode('latin1'); s.log += t
        if s.v: print(t, end='')
        s.text = t
        if t.endswith('RETURN.\n'): s.end = t; raise Dead
        x = list(map(int, t[t.rindex('[st]')+4:].split('\n')[0].split()))
        s.room,s.hp,s.maxhp,s.mp,s.maxmp,s.gold,s.spells,s.foe,s.score,s.potion = x
    def cmd(s, c):
        c = tr(c)
        if s.v: print(c)
        s.p.stdin.write(c.encode()+b'\n'); s.p.stdin.flush(); s.read()
    def close(s): s.p.kill(); s.p.wait(); s.p.stdin.close(); s.p.stdout.close()

def fight(g, mage):
    while g.foe:
        if g.hp <= 8 and g.spells & 4 and g.mp >= 3: g.cmd('cast sana')
        elif g.hp <= 8 and g.potion == 255: g.cmd('drink potion')
        elif mage and g.spells & 2 and g.mp >= 3: g.cmd('cast flam')
        else: g.cmd('attack')

def recover(g, mage):
    fight(g, mage)
    while g.hp < g.maxhp*0.9 or g.mp < min(g.maxmp, 10):
        if g.room in (CRYPT, DRAGON, HEART): return
        g.cmd('rest'); fight(g, mage)

def goto(g, to, mage):
    n = 0
    while g.room != to or g.foe:
        n += 1
        assert n < 60, 'stuck in %d, want %d:\n%s' % (g.room, to, g.text)
        recover(g, mage)
        if g.room == to: continue
        prev = {g.room: None}; q = deque([g.room])
        while q:
            r = q.popleft()
            for d, x in EX[r].items():
                if x not in prev: prev[x] = (r, d); q.append(x)
        r = to
        while prev[r] and prev[r][0] != g.room: r = prev[r][0]
        g.cmd(prev[r][1])
        fight(g, mage)

PLAN = [(HUT,['take axe','take the rope','get bread','take diary','read diary','open chest*','take potion']),
 (SPIDER,['examine webs','take star shard','take silver bell']),
 (FAIRY,['give bell to fairy','cast lux']),
 (BRIDGE,['tie rope to post']),
 (VILLAGE,['search well','talk to pedlar']),(TAVERN,['talk','buy ale','give ale to gravedigger','buy ale','sleep']),
 (SWAMP,['pick up mushroom']),(WITCH,['talk to witch','give glowcap to witch']),
 (STONES,['read stones']),(MINE,['give ale to troll']),(CAVE,['take silver ore']),
 (DRAGON,['talk to dragon','say magie']),(SMITH,['give silver ore to smith']),
 (GRAVE,['open gate with key']),(CRYPT,['open coffin']),(TAVERN,['sleep']),
 (TOWER,['burn thorns','use shards']),(HEART,['END'])]

GERMAN = dict(zip([c for _, cs in PLAN for c in cs], [
 'nimm die axt','heb das seil auf','brot nehmen','nimm tagebuch','lies tagebuch','','nimm trank',
 'untersuche die netze','nimm sternsplitter','nimm das silberglöckchen','gib der fee die glocke','zaubere lux',
 'binde seil an pfosten','durchsuche brunnen','rede mit haendler','rede','kaufe bier','gib dem totengraeber das bier','kaufe bier','schlafe',
 'pflücke pilz','sprich mit der hexe','gib leuchtpilz der hexe','lies zeichen','gib troll bier','nimm silbererz',
 'rede mit dem drachen','sag magie','gib dem schmied das silbererz','öffne tor mit schluessel','sarg oeffnen','schlafe',
 'zünde dornen an','benutze splitter','END']))
GERMAN.update({'open chest':'truhe öffnen','map':'karte','stats':'werte','free magie':'befreie die magie','take the light':'nimm das licht',
 'attack':'kämpfe','cast sana':'heile mich','drink potion':'trink trank','cast flam':'flam','rest':'raste','e':'o','u':'hoch','d':'runter',
 'help':'hilfe','save':'speichern','load':'laden','pics':'bilder'})
def tr(c):
    if not DE: return c
    c = GERMAN.get(c, c)
    for a, b in zip('äöüß', ('ae','oe','ue','ss')): c = c.replace(a, b)
    return c

def play(g, mage, ending='free magie'):
    """returns 'win' or 'dead'"""
    try:
        for room, cmds in PLAN:
            for c in cmds:
                goto(g, room, mage)
                if c == 'END': g.cmd('map'); g.cmd('stats'); goto(g, room, mage); g.cmd(ending)
                elif c == 'open chest*':
                    g.cmd('open chest')
                    while any(x in g.text for x in ('failed','does not move','misslungen','missl','bewegt sich nicht')): g.cmd('open chest')
                else: g.cmd(c)
    except Dead:
        return 'win' if 'END' in g.end.split('RETURN')[0].replace('ENDE','END') else 'dead'
    raise RuntimeError('plan finished, but no end')

if __name__ == '__main__':
    if len(sys.argv) > 3 and sys.argv[1] == '-v':
        g = Host(int(sys.argv[2]), int(sys.argv[3]), True)
        print(play(g, sys.argv[2] == '3')); g.close(); sys.exit()
    for hero, name in ((1,'Warrior'),(2,'Ranger'),(3,'Mage')):
        c = Counter(); where = Counter(); saved = 0; fame = Counter()
        for seed in range(100):
            g = Host(hero, seed)
            r = play(g, hero == 3, ('free magie','take the light')[seed & 1])
            c[r] += 1; saved += ('You helped me' in g.log or 'Du hast mir geholfen' in g.log)
            if r == 'dead': where[g.room] += 1
            else: fame[g.end.split('Ruhm ' if DE else 'Fame ')[1].split(',')[0]] += 1
            g.close()
        print(name, dict(c), 'fairy helped:', saved, 'died in room:', dict(where), 'fame:', dict(fame))
