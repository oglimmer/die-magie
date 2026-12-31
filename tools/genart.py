#!/usr/bin/env python3
"""Makes the raw pictures with Seedream (key is in .env). Each picture costs money!
   python3 tools/genart.py NAME...   makes only these (skips files that exist)
   python3 tools/genart.py all"""
import json, os, sys, urllib.request, urllib.error
from concurrent.futures import ThreadPoolExecutor
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
env = dict(l.strip().split('=', 1) for l in open(ROOT+'/.env') if '=' in l and l[0] != '#')
STYLE = ("Very wide panorama for a 1985 Commodore 64 adventure game. Flat cel-shaded poster art, only 6 flat "
  "bright saturated colours, very large simple shapes, thick black outlines, plain dark background, "
  "the main subject is a close-up and fills the full height of the picture, bright lighting on the subject, "
  "no texture, no small details, no text, no letters, no border. Scene: ")
ART = {
 'p01': "edge of a dark forest seen from a green meadow at dusk, tall black trees, narrow path leading into darkness, old wooden sign post in the grass, purple evening sky",
 'p02': "one giant ancient oak with grey leaves standing in the middle of a forest path, dark green forest left and right, thin smoke in the distance",
 'p03': "forest clearing with a ring of white mushrooms, a tiny glowing sad fairy with wings sitting in the centre, sparks of light, dark green trees",
 'p04': "inside a cold abandoned hunter's log cabin, a bed on the left, a heavy wooden treasure chest in the middle, a stone fireplace on the right, moonlight through a window",
 'p05': "a broken wooden bridge over a deep rocky gorge, the middle part missing, blue wild river far below, strong wooden posts on both sides, forest on the cliffs",
 'p06': "one giant hairy purple spider with eight long legs and red eyes, standing in front of big white spider webs between black tree trunks, dark green background, a few white bones on the ground",
 'p07': "a huge old red dragon lying on a big heap of gold coins in a cave hall, one yellow eye open, orange glow",
 'p08': "crossroads with a crooked wooden signpost with four arms, blank signs, a black crow sitting on top, open fields, cloudy orange sunset sky",
 'p09': "small medieval village square with crooked roof houses, lit yellow windows, a round stone well in the centre, a pedlar's cart with red potion bottles",
 'p10': "inside a cosy medieval tavern, big innkeeper behind the bar with beer mugs and barrels, candle light, an old thin gravedigger sitting alone at a table",
 'p11': "landscape without people: a dark swamp, dead twisted black trees standing in green water, pale mist, five small round bright blue lights floating over the water",
 'p12': "a witch's cottage standing on giant chicken legs in a swamp at night, purple sky, smoking chimney, glowing green window",
 'p13': "an old graveyard at night with crooked gravestones, wet grass, a stone stair going down to an iron gate in the middle, big pale moon",
 'p14': "inside a smithy, a broad dwarf blacksmith with a big beard hammering glowing red iron on an anvil, sparks, forge fire, horseshoes on the wall",
 'p15': "a circle of nine tall grey standing stones on a bare green hill, glowing blue runes on the tallest stone, far black tower on the horizon, blue evening sky",
 'p16': "an underground crypt with walls of skulls and bones, a stone coffin in the middle, a skeleton knight with helmet, sword and shield standing beside it, cold blue light",
 'p17': "the entrance gate of an old dwarf mine in a brown mountain, wooden beams, rusty mine cart, a huge green troll with a club sitting in front of the gate",
 'p18': "a cave full of huge glowing crystals in cyan, blue and purple, dark cave walls, reflections",
 'p19': "a tall black tower without windows covered in black thorn vines, iron door, dark purple stormy sky with lightning",
 'p20': "a round dark throne hall under a black glass dome, a glass cage hanging in the centre with a bright small golden flame inside, a tall shadow king with a crown standing beside it",
 'title': "a lone hero with a sword and cloak seen from behind on a hill, looking at a distant black tower with a small golden light at its top, dark forest between, starry blue night sky",
 'good': "a green valley in bright sunshine, golden light bursting from the top of a broken black tower, rainbow, flowers, happy tiny fairy flying, blue sky",
 'dark': "a dark hollow king with a crown and glowing golden eyes sitting on a black throne in a grey dead world, a small hero with a sword far away at the door",
}
def make(n):
    out = ROOT+'/art/raw/%s.img' % n
    if os.path.exists(out): return n+': exists'
    body = {'model': env['SEEDREAM_MODEL'], 'prompt': STYLE+ART[n], 'size': os.environ.get('SIZE', '3840x960'),
            'response_format': 'url', 'watermark': False}
    r = urllib.request.Request(env['SEEDREAM_BASE_URL'].rstrip('/')+'/images/generations', json.dumps(body).encode(),
        {'Content-Type': 'application/json', 'Authorization': 'Bearer '+env['SEEDREAM_API_KEY']})
    try:
        j = json.load(urllib.request.urlopen(r, timeout=170))
        d = urllib.request.urlopen(j['data'][0]['url'], timeout=60).read()
    except urllib.error.HTTPError as e: return '%s: HTTP %d %s' % (n, e.code, e.read()[:500].decode())
    except Exception as e: return '%s: %r' % (n, e)
    open(out, 'wb').write(d)
    return '%s: ok %d bytes %s %s' % (n, len(d), j['data'][0].get('size'), j.get('usage'))
if __name__ == '__main__':
    os.makedirs(ROOT+'/art/raw', exist_ok=True)
    names = list(ART) if sys.argv[1:] == ['all'] else sys.argv[1:]
    with ThreadPoolExecutor(6) as p:
        for r in p.map(make, names): print(r, flush=True)
