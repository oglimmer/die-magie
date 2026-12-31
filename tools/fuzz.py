#!/usr/bin/env python3
"""Plays part of the plan, then sends random commands. Looks for crashes."""
import os, random, re
import robot
w = open(robot.ROOT+('/build/de/words.h' if robot.DE else '/src/words.h'), encoding='latin1').read()
v, n = [re.findall(r'\{"([a-z]+)",', w.split(k)[1].split('{0,0}')[0]) for k in ('verbs[] = {', 'nouns[] = {')]
v = [x for x in v if x not in ('quit', 'load', 'ende', 'aufhoren')]
n += ['', 'blah', 'the']
PLAN, rooms, ends = robot.PLAN, set(), 0
for seed in range(180):
    random.seed(seed)
    robot.PLAN = PLAN[:seed % (len(PLAN))]
    g = robot.Host(seed % 3 + 1, seed)
    try: robot.play(g, seed % 3 == 2)
    except RuntimeError as e: assert 'plan finished' in str(e), e
    try:
        for _ in range(500):
            g.cmd(random.choice('neswud') if random.random() < .15 else
                  ' '.join([random.choice(v), random.choice(n), random.choice(n)])[:35])
            rooms.add(g.room)
    except robot.Dead: ends += 1
    g.close()
print('no crash. rooms:', len(rooms), 'games that ended:', ends)
