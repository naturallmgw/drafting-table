from svg import Fig
import math
f = Fig(900, 380)
f.text(20, 28, 'Outdoor lighting: sun, sky and bounce; Lumen fills in the indirect light', size=15, weight=700, mono=False)
f.path('M40 330 H860', stroke='line', sw=2)
cx, cy = 450, 330
for name, ang, col in [('morning 20°', 160, 'c'), ('noon 70°', 110, 'acc'), ('evening 10°', 15, 'bad')]:
    a = math.radians(ang); r = 250
    x, y = cx + r * math.cos(a), cy - r * math.sin(a)
    f.circle(x, y, 14, fill=col, stroke=col); f.text(x, y - 22, name, size=11, anchor='middle')
f.path(f'M{cx - 250} {cy} A250 250 0 0 1 {cx + 250} {cy}', stroke='mute', dash='4 4')
f.rect(400, 250, 100, 80, fill='n', stroke='n', op=.3, r=2); f.text(450, 296, 'courtyard', size=11, anchor='middle')
f.line(450 + 250 * math.cos(math.radians(110)), 330 - 250 * math.sin(math.radians(110)), 440, 250, stroke='acc', arrow=True)
f.path('M500 300 C540 280, 560 300, 580 330', stroke='ok', dash='3 3'); f.text(560, 290, 'bounce (Lumen GI)', size=10.5, fill='ok')
f.lines(40, 60, ['Directional Light: the sun', 'Sky Atmosphere: sky colour', '  from the sun angle', 'Sky Light: ambient, captured', '  from the sky (real-time)', 'Exponential Height Fog', 'Volumetric Clouds'], size=11)
f.save('l3-lighting')
