from svg import Fig
f = Fig(900, 400)
f.text(20, 28, 'Damage flows through the engine; health lives in one component', size=15, weight=700, mono=False)
f.box(24, 70, 200, 58, 'Bullet / explosion', col='acc', sub='ApplyDamage(Target, 25)')
f.box(270, 70, 200, 58, 'Target actor', col='b', sub='OnTakeAnyDamage')
f.box(520, 60, 340, 220, '', col='g', fill_op=.06)
f.text(536, 84, 'UHealthComponent', size=13, weight=700)
f.lines(536, 110, ['if invulnerable or dead: ignore', 'Health −= Damage × resist (min 0)', 'OnHealthChanged.Broadcast(...)', 'if Health == 0: OnDied.Broadcast(...)', '', 'regen: after 4 s without damage,', '        +10 per second'], size=11.5)
f.arrow(224, 99, 268, 99, stroke='ink'); f.arrow(470, 99, 518, 99, stroke='ink')
for i, (t, col) in enumerate([('HUD health bar', 'u'), ('Hit flash, sound', 'l'), ('Ragdoll, respawn', 'n')]):
    y = 300 + i * 30
    f.rect(560, y, 260, 24, fill=col, stroke=col, op=.16, r=3); f.text(572, y + 17, t, size=11.5)
f.path('M690 280 V296', stroke='mute', arrow=True)
f.text(24, 170, 'Damage types (classes) say what kind:', size=12, mono=False)
f.lines(24, 196, ['UDamageType_Fire', 'UDamageType_Fall', 'UDamageType_Explosive'], size=11.5, fill='mute')
f.note(24, 300, 'Same component on the player, an enemy and a crate.', size=14)
f.note(24, 322, 'Each listens to OnDied in its own way.', size=14)
f.save('g4-damage')
