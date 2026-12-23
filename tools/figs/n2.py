from svg import Fig
f = Fig(900, 420)
f.text(20, 28, 'An Animation Blueprint: a state machine whose Locomotion state is a blend space', size=15, weight=700, mono=False)
W, H = 170, 52
S = {'Idle/Move': (60, 150, 'g'), 'Jump start': (330, 60, 'c'), 'Falling': (620, 150, 'c'), 'Land': (330, 230, 'c')}
for n, (x, y, col) in S.items(): f.box(x, y, W, H, n, col=col, size=13)
f.path('M230 160 C270 120, 290 90, 328 86', stroke='ink', sw=1.4, arrow=True); f.text(212, 112, 'is falling', size=10.5, fill='mute')
f.path('M500 86 C560 90, 600 120, 640 148', stroke='ink', sw=1.4, arrow=True); f.text(560, 96, 'time left < 0.1', size=10.5, fill='mute')
f.path('M690 202 C650 240, 560 256, 502 256', stroke='ink', sw=1.4, arrow=True); f.text(600, 268, 'on ground', size=10.5, fill='mute')
f.path('M328 256 C280 254, 200 240, 150 204', stroke='ink', sw=1.4, arrow=True); f.text(186, 262, 'anim done', size=10.5, fill='mute')
f.rect(40, 300, 360, 100, fill='g', stroke='g', op=.06, r=4)
f.text(52, 320, 'Inside Idle/Move: BS_Locomotion (1D, Speed)', size=11.5, weight=700)
for i, (t, v) in enumerate([('idle', 0), ('walk', 200), ('jog', 450), ('run', 650)]):
    x = 60 + v * 0.45
    f.circle(x, 360, 6, fill='g', stroke='g'); f.text(x, 384, t, size=10.5, anchor='middle'); f.text(x, 346, str(v), size=9.5, anchor='middle', fill='mute')
f.line(60, 360, 60 + 650 * .45, 360, stroke='g', sw=1.2)
f.text(460, 320, 'Event Graph (game thread): read Speed, IsFalling', size=11.5, mono=False)
f.text(460, 340, 'Thread-safe update: copy them in parallel, faster', size=11.5, mono=False)
f.text(460, 360, 'AnimGraph: State Machine → Slot → Output Pose', size=11.5, mono=False)
f.note(460, 392, 'the graph reads variables; it never asks the pawn directly', size=13)
f.save('n2-statemachine')
