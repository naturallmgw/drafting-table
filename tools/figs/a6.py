from svg import Fig
f = Fig(900, 360)
f.text(20, 28, 'Enhanced Input: keys become actions through a mapping context', size=15, weight=700, mono=False)
keys = ['W  S  A  D', 'Left stick', 'Mouse XY', 'Left Shift', 'Gamepad L3']
for i, k in enumerate(keys):
    y = 58 + i * 46
    f.rect(20, y, 130, 32, fill='a', stroke='a', op=.14, r=4); f.text(85, y + 21, k, size=12, anchor='middle', weight=700)
f.rect(200, 50, 260, 230, fill='b', stroke='b', op=.07, r=4)
f.text(214, 74, 'IMC_Default  (mapping context)', size=12.5, weight=700)
f.lines(214, 98, ['W → IA_Move   Swizzle (YXZ)', 'S → IA_Move   Swizzle, Negate', 'D → IA_Move', 'A → IA_Move   Negate', 'Left stick → IA_Move  Dead Zone', 'Mouse XY → IA_Look  Negate Y', 'Shift, L3 → IA_Sprint', '', 'priority 0 · added on BeginPlay'], size=11, gap=19, fill='mute')
for i in range(5): f.arrow(150, 74 + i * 46, 198, 74 + i * 42 + 10, stroke='mute')
acts = [('IA_Move', 'Axis2D (Vector2D)', 'c'), ('IA_Look', 'Axis2D (Vector2D)', 'c'), ('IA_Sprint', 'Digital (bool)  trigger: Down', 'c')]
for i, (n, t, col) in enumerate(acts):
    y = 70 + i * 70
    f.rect(510, y, 180, 48, fill=col, stroke=col, op=.14, r=4)
    f.text(522, y + 20, n, size=12.5, weight=700); f.text(522, y + 38, t, size=10.5, fill='mute', mono=False)
    f.arrow(460, 165, 508, y + 24, stroke='b')
evs = ['Started', 'Triggered (every frame held)', 'Completed']
for i, e in enumerate(evs):
    f.rect(730, 90 + i * 52, 150, 36, fill='g', stroke='g', op=.14, r=4); f.text(740, 112 + i * 52, e, size=11, weight=700)
f.arrow(690, 234, 728, 160, stroke='g')
f.note(20, 322, 'Gameplay code only ever listens to actions. Change keys, add a gamepad or let players rebind:', size=14)
f.note(20, 344, 'the pawn\'s code never changes.', size=14)
f.save('a6-input')
