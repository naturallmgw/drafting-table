from svg import Fig
f = Fig(900, 400)
f.text(20, 28, 'A squad: perception shared, attack tokens limited, cover from EQS', size=15, weight=700, mono=False)
f.circle(120, 200, 11, fill='b', stroke='b'); f.text(96, 230, 'player', size=11)
for x, y in [(380, 110), (380, 260), (560, 190)]:
    f.rect(x - 30, y - 10, 16, 50, fill='line', stroke='line', op=.6, r=2)
sold = [(400, 120, 'token', 'ok'), (400, 270, 'token', 'ok'), (580, 200, 'waits', 'mute'), (660, 120, 'flanks', 'i')]
for x, y, t, col in sold:
    f.circle(x, y, 10, fill='bad', stroke='bad'); f.text(x + 16, y + 4, t, size=11, fill=col)
for x, y, *_ in sold[:2]: f.line(x - 10, y, 132, 200, stroke='acc', dash='4 3')
f.path('M660 120 C560 40, 260 40, 160 160', stroke='i', dash='5 3', arrow=True)
f.rect(720, 240, 160, 110, fill='c', stroke='c', op=.12, r=8); f.text(732, 262, 'Squad manager', size=12, weight=700)
f.lines(732, 284, ['tokens: 2 of 2', 'last seen: shared', 'roles: suppress,', '  flank, hold'], size=10.5)
f.note(40, 360, 'only token holders shoot; others reposition. Spread grows with distance and movement.', size=13)
f.save('i6-squad')
