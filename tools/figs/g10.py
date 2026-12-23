from svg import Fig
f = Fig(900, 340)
f.text(20, 28, 'A Chaos vehicle: one pawn, a movement component, four wheel settings and an engine curve', size=15, weight=700, mono=False)
f.rect(120, 120, 300, 90, fill='c', stroke='c', op=.15, r=18); f.text(270, 170, 'AWheeledVehiclePawn', size=12, anchor='middle', weight=700)
for x, y, lab in [(150, 110, 'FL steer'), (390, 110, 'FR steer'), (150, 220, 'RL handbrake'), (390, 220, 'RR handbrake')]:
    f.rect(x - 22, y - 14, 44, 28, fill='i', stroke='i', op=.4, r=6); f.text(x, y + 34 if y > 150 else y - 22, lab, size=10, anchor='middle')
f.lines(470, 70, ['UChaosWheeledVehicleMovementComponent', '  Throttle, Brake, Steering, Handbrake inputs', '  Engine: max RPM, torque curve', '  Transmission: gears, automatic shifting', '  Differential: rear, front or all-wheel drive', '', 'UChaosVehicleWheel (one class per axle)', '  radius, width, suspension travel', '  max steer angle, affected by handbrake', '  friction force multiplier', '', 'Per wheel at runtime: contact, surface, skid'], size=11.5, gap=20)
f.path('M60 300 C120 260, 200 300, 260 280 S 380 250, 420 290', stroke='mute', dash='4 4'); f.text(60, 320, 'ground: asphalt (grip 1.0), gravel (0.7), mud (0.5)', size=10.5, fill='mute')
f.save('g10-vehicles')
