from svg import Fig
f = Fig(900, 380)
f.text(20, 28, 'Shooting online: the shooter predicts, the server decides, everyone sees', size=15, weight=700, mono=False)
cols = [('Shooter (client)', 40), ('Server', 340), ('Other clients', 640)]
for t, x in cols:
    f.box(x, 56, 220, 40, t, col='c' if x != 340 else 'i', size=12.5)
    f.line(x + 110, 96, x + 110, 340, stroke='line', dash='3 4')
steps = [(150, 450, 120, 'ServerFire(start, dir)', 'acc'), (450, 450, 160, 'trace, ApplyDamage', None), (450, 150, 200, 'Health replicates (OnRep)', 'ok'), (450, 750, 200, '', 'ok'), (450, 750, 250, 'MulticastFireFX', 'mute')]
f.text(70, 130, 'muzzle flash + sound', size=10.5); f.text(70, 144, 'right away (predicted)', size=10.5, fill='mute')
for x1, x2, y, t, col in steps:
    if x1 == x2:
        f.rect(x1 - 90, y - 16, 180, 26, fill='i', stroke='i', op=.2, r=4); f.text(x1, y + 1, t, size=10.5, anchor='middle'); continue
    f.arrow(x1, y, x2, y, stroke=col)
    if t: f.text((x1 + x2) / 2, y - 6, t, size=10.5, anchor='middle', fill=col)
f.text(690, 274, 'skip if it\'s my own shot', size=10.5, fill='mute')
f.note(40, 360, 'the client never applies damage itself: the server owns health', size=13)
f.save('m3-combat')
