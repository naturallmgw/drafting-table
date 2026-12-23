from svg import Fig
f = Fig(900, 400)
f.text(20, 28, 'EQS: generate points, test them, keep the best one', size=15, weight=700, mono=False)
f.rect(300, 140, 60, 140, fill='line', stroke='line', op=.6, r=2); f.text(304, 300, 'wall', size=10.5, fill='mute')
f.circle(110, 210, 10, fill='b', stroke='b'); f.text(80, 240, 'player', size=11)
f.circle(500, 210, 10, fill='bad', stroke='bad'); f.text(482, 240, 'enemy', size=11)
f.text(380, 352, 'green: hidden from the player (passes the trace test); grey: filtered out', size=10.5, fill='mute')
import itertools
best = (380, 190)
for gx, gy in itertools.product(range(380, 640, 40), range(110, 330, 40)):
    if abs(gx - 500) < 45 and abs(gy - 210) < 45: continue
    hidden = gx < 420 and 130 < gy < 290
    col = 'ok' if hidden else 'mute'
    f.circle(gx, gy, 6, fill=col, stroke=col)
f.circle(*best, 11, stroke='acc', sw=2.5); f.text(best[0] - 60, 92, 'chosen: hidden, closest', size=11, fill='acc')
for y in (150, 210, 270): f.line(120, 210, 300, y, stroke='acc', sw=1, dash='3 3')
f.lines(680, 80, ['Generator: grid', '  around the enemy', 'Test: trace to player', '  (filter: must be hidden)', 'Test: distance to me', '  (score: closer is better)', 'Test: on navmesh', 'Result: best point'], size=11.5)
f.save('i4-eqs')
