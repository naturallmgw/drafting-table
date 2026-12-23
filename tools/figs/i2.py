from svg import Fig
f = Fig(900, 420)
f.text(20, 28, 'A Behavior Tree runs top-down, left to right, every time something changes', size=15, weight=700, mono=False)
def b(x, y, w, t, col, sub=None): f.box(x, y, w, 44, t, col=col, size=12, sub=sub)
b(380, 50, 140, 'ROOT', 'n')
b(370, 120, 160, 'Selector', 'c', 'first child that works')
f.line(450, 94, 450, 120, stroke='mute')
kids = [(60, 'Sequence: Chase', 'TargetActor is set', 'abort lower'), (340, 'Sequence: Search', 'LastKnownLocation set', ''), (620, 'Sequence: Patrol', '', '')]
for x, t, dec, ab in kids:
    f.path(f'M450 164 L{x + 110} 220', stroke='mute')
    if dec:
        f.rect(x, 200, 220, 22, fill='b', stroke='b', op=.25, r=4); f.text(x + 8, 215, 'if ' + dec + ('  (' + ab + ')' if ab else ''), size=10)
    b(x, 222, 220, t, 'i')
tasks = {60: ['Move To TargetActor', 'Attack'], 340: ['Move To LastKnown', 'Look Around 3 s', 'Clear LastKnown'], 620: ['Find Next Waypoint', 'Move To Waypoint', 'Wait 2 s']}
for x, ts in tasks.items():
    for i, t in enumerate(ts):
        y = 290 + i * 38
        f.rect(x + 20, y, 200, 30, fill='g', stroke='g', op=.15, r=4); f.text(x + 30, y + 19, t, size=11)
        f.line(x + 10, y + 15, x + 20, y + 15, stroke='mute')
    f.line(x + 10, 266, x + 10, 290 + (len(ts) - 1) * 38 + 15, stroke='mute')
f.text(620, 196, 'service: update target every 0.5 s', size=10, fill='acc')
f.save('i2-behaviortree')
