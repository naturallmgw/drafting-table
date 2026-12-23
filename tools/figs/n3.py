from svg import Fig
f = Fig(900, 360)
f.text(20, 28, 'A montage: sections, a damage window and a combo window', size=15, weight=700, mono=False)
X0, Y0, W = 60, 120, 780
f.rect(X0, Y0, W, 40, fill='c', stroke='c', op=.08, r=3)
secs = [('Attack1', 0, .32), ('Attack2', .32, .64), ('Attack3', .64, 1.0)]
for n, a, b in secs:
    f.rect(X0 + a * W, Y0, (b - a) * W, 40, fill='c', stroke='c', op=.18, r=3)
    f.text(X0 + (a + b) / 2 * W, Y0 + 26, n, size=12.5, anchor='middle', weight=700)
for a, b in [(.08, .16), (.40, .48), (.72, .84)]:
    f.rect(X0 + a * W, Y0 + 56, (b - a) * W, 18, fill='bad', stroke='bad', op=.35, r=2)
f.text(X0 - 8, Y0 + 70, 'damage', size=10, anchor='end', fill='bad')
for a, b in [(.18, .30), (.50, .62)]:
    f.rect(X0 + a * W, Y0 + 84, (b - a) * W, 18, fill='ok', stroke='ok', op=.35, r=2)
f.text(X0 - 8, Y0 + 98, 'combo', size=10, anchor='end', fill='ok')
f.text(X0, Y0 - 12, 'Slot: DefaultGroup.UpperBody', size=11, fill='mute')
f.note(X0, 280, 'press attack inside the green window → jump to the next section', size=14)
f.note(X0, 304, 'damage window: a notify state turns the weapon\'s hitbox on, then off', size=14)
f.note(X0, 328, 'miss the window → the section plays out and blends back to locomotion', size=14, fill='mute')
f.save('n3-montage')
