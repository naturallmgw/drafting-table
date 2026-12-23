from svg import Fig
f = Fig(900, 400)
f.text(20, 28, 'Subsystems live as long as the thing they belong to', size=15, weight=700, mono=False)
X0, X1 = 200, 860
f.line(X0, 60, X1, 60, stroke='mute', sw=1)
for x, t in [(200, 'launch'), (330, 'open menu'), (480, 'load Level_1'), (680, 'load Level_2'), (850, 'quit')]:
    f.line(x, 54, x, 66, stroke='mute'); f.text(x, 50, t, size=10.5, anchor='middle', fill='mute')
R = [('Engine', 'UEngineSubsystem', [(200, 850)], 'a'), ('GameInstance', 'UGameInstanceSubsystem', [(200, 850)], 'c'),
     ('World', 'UWorldSubsystem', [(330, 480), (480, 680), (680, 850)], 'g'), ('LocalPlayer', 'ULocalPlayerSubsystem', [(205, 850)], 'u')]
for i, (n, c, spans, col) in enumerate(R):
    y = 86 + i * 46
    f.text(24, y + 18, n, size=12.5, weight=700); f.text(24, y + 32, c, size=9.5, fill='mute')
    for a, b in spans: f.rect(a + 2, y + 4, b - a - 4, 26, fill=col, stroke=col, op=.25, r=3)
f.note(560, 280, 'quest progress → GameInstance subsystem', size=14)
f.note(560, 302, '(survives level loads)', size=13, fill='mute')
f.text(24, 290, 'DT_Quests.csv', size=12, weight=700)
f.cells(24, 300, ['Name', 'Title', 'Goal', 'Reward'], w=90, col='l', size=11)
f.cells(24, 334, ['Q_Wolves', 'Pest control', '5', '100'], w=90, col='l', size=11)
f.cells(24, 368 - 2, ['Q_Herbs', 'For the healer', '3', '40'], w=90, col='l', size=11)
f.text(400, 340, '← one row per quest, a USTRUCT', size=11, fill='mute', mono=False)
f.text(400, 356, '   deriving from FTableRowBase', size=11, fill='mute', mono=False)
f.save('c8-subsystems')
