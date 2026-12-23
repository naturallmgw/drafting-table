from svg import Fig
import math
f = Fig(900, 380)
f.text(20, 28, 'AI Perception: senses send stimuli; the controller decides what they mean', size=15, weight=700, mono=False)
cx, cy = 220, 220
a0, a1 = math.radians(-45), math.radians(45)
r = 160
f.path(f'M{cx} {cy} L{cx + r * math.cos(a0):.1f} {cy + r * math.sin(a0):.1f} A{r} {r} 0 0 1 {cx + r * math.cos(a1):.1f} {cy + r * math.sin(a1):.1f} Z', stroke='b', sw=2)
f.rect(0, 0, 0, 0)
f.circle(cx, cy, 120, stroke='c', sw=1.2)
f.circle(cx, cy, 10, fill='bad', stroke='bad'); f.text(cx - 20, cy + 30, 'guard', size=11)
f.text(cx + 60, 82, 'sight cone 90°, 1600 cm', size=10.5, fill='b'); f.text(cx - 150, cy + 120, 'hearing 1200 cm', size=10.5, fill='c')
f.circle(cx + 130, cy + 20, 8, fill='ok', stroke='ok'); f.text(cx + 142, cy + 24, 'player: seen', size=10.5)
f.circle(cx - 90, cy - 50, 8, fill='mute', stroke='mute'); f.text(cx - 160, cy - 64, 'noise: heard', size=10.5)
f.line(cx - 90, cy - 50, cx - 6, cy - 4, stroke='c', dash='3 3')
f.box(470, 60, 180, 44, 'OnTargetPerceptionUpdated', col='i', size=11)
f.lines(470, 130, ['Stimulus: sight, sensed', '  → TargetActor = player', 'Stimulus: sight, lost', '  → LastKnownLocation = where', 'Stimulus: hearing', '  → NoiseLocation = where', 'Stimulus: damage', '  → turn to the shooter'], size=11.5)
f.note(680, 80, 'teams decide', size=13); f.note(680, 98, 'who counts as', size=13); f.note(680, 116, 'an enemy', size=13)
f.save('i3-perception')
