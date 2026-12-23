from svg import Fig
f = Fig(900, 360)
f.text(20, 28, 'One master material, many instances; dynamic instances change at runtime', size=15, weight=700, mono=False)
f.box(40, 70, 230, 70, 'M_Master', col='i', sub='Tint, Roughness, Glow, Dissolve', size=12)
for i, (t, s) in enumerate([('MI_Red', 'Tint red'), ('MI_Rusty', 'Roughness 0.8'), ('MI_Gold', 'Tint gold, metal 1')]):
    x = 320 + i * 190
    f.box(x, 70, 170, 60, t, col='c', sub=s, size=12)
    f.path(f'M155 140 C155 175, {x + 85} 175, {x + 85} 132', stroke='mute', arrow=True)
f.box(320, 200, 230, 64, 'Dynamic instance (MID)', col='g', sub='made per actor at runtime', size=12)
f.path('M405 130 L405 198', stroke='ink', arrow=True)
f.lines(600, 200, ['SetScalarParameterValue("Glow", 5)', '  → this enemy flashes on hit', 'SetScalarParameterValue("Dissolve", t)', '  → this enemy dissolves on death'], size=11)
f.note(40, 320, 'instances never recompile shaders; editing a parameter is instant', size=13)
f.save('l2-instances')
