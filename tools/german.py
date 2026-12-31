#!/usr/bin/env python3
"""Makes the German source files in build/de/ from the English ones.
Every text in game.c and ui.c is looked up in src/de.txt (English line, German
line, empty line). A missing text stops the build."""
import os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = ROOT+'/build/de/'
UML = {'ä':0xE1,'ö':0xE2,'ü':0xE3,'ß':0xE4,'Ä':0xE5,'Ö':0xE6,'Ü':0xE7}
def octal(s):
    s = ''.join('\\%03o' % UML[c] if c in UML else c for c in s)
    assert s.isascii(), s
    return s
def plain(s):   # same rule as plain() in game.c
    for a, b in (('ä','a'),('ö','o'),('ü','u'),('ß','s'),('ae','a'),('oe','o'),('ue','u'),('ss','s')): s = s.replace(a, b)
    return s
def main():
    os.makedirs(OUT, exist_ok=True)
    pairs = [p.split('\n') for p in open(ROOT+'/src/de.txt', encoding='utf-8').read().rstrip('\n').split('\n\n')]
    assert all(len(p) == 2 for p in pairs), [p for p in pairs if len(p) != 2]
    table, used, missing = dict(pairs), set(), []
    SAME = re.compile(r'^(?:[^A-Za-z]*|[X ]+|.*\.sav|DM1|p00|SEED|wb|/dev/null|TITLE|.*%d.*)$')
    def lit(m):
        s = m.group(2)
        if s is None: return m.group(0)
        if s in table: used.add(s); return '"'+octal(table[s])+'"'
        if not SAME.match(s.replace('\\n', '')): missing.append(s)
        return m.group(0)
    for f in ('game.c', 'ui.c'):
        t = open(ROOT+'/src/'+f).read()
        # comments and chars are matched first, so that quotes in them do no harm
        t = re.sub(r'(/\*.*?\*/|\'(?:\\.|[^\'\\])\'|#include[^\n]*)|"((?:\\.|[^"\\])*)"', lit, t, flags=re.S)
        open(OUT+f, 'w').write(t)
    if missing: sys.exit('No German text for:\n' + '\n'.join(missing))
    if set(table) - used: sys.exit('Not used in src/de.txt:\n' + '\n'.join(set(table)-used))
    w = open(ROOT+'/src/words_de.h', encoding='utf-8').read()
    lists = {}
    for name in ('verbs', 'nouns'):
        a = w.index('struct word %s[]' % name); e = w.index('{0,0}', a); seen = {}
        def norm(m):
            k = plain(m.group(1))
            if seen.setdefault(k, m.group(2)) != m.group(2): sys.exit('two meanings: '+k)
            return '{"%s",%s}' % (k, m.group(2))
        w = w[:a] + re.sub(r'\{"([^"]+)",(\w+)\}', norm, w[a:e]) + w[e:]
    a = w.index('fill[]'); e = w.index('};', a)
    w = w[:a] + re.sub(r'"([^"]+)"', lambda m: '"'+plain(m.group(1))+'"', w[a:e]) + w[e:]
    w = re.sub(r'/\*.*?\*/', '', w, flags=re.S)
    open(OUT+'words.h', 'w').write(''.join(l for l in octal(w)))
    for f in ('ui.h', 'world.h'): open(OUT+f, 'w').write(open(ROOT+'/src/'+f).read())
main()
