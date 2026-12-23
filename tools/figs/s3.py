from svg import Fig
f = Fig(900, 300)
f.text(20, 28, 'Packaging: build the code, cook the content, stage it, put it in pak files', size=15, weight=700, mono=False)
steps = [('Build', 'compile C++ for the\ntarget platform'), ('Cook', 'convert assets to the\nplatform\'s format'), ('Stage', 'gather exe, config,\ncontent in one folder'), ('Package', 'pak / IoStore files,\nAPK on Android'), ('Archive', 'the folder you\nzip or upload')]
for i, (t, sub) in enumerate(steps):
    x = 30 + i * 172
    f.box(x, 70, 150, 54, t, col='i' if i in (1, 3) else 'c', size=13)
    f.lines(x + 75, 146, sub.split('\n'), size=10.5, anchor='middle', fill='mute')
    if i: f.arrow(x - 20, 97, x - 2, 97)
f.lines(30, 210, ['Development build: logs, console, stat commands, checks on. For testing.', 'Shipping build: no console, no debug code (#if !UE_BUILD_SHIPPING), fastest. For players.', 'Only assets that a map, a primary asset or a cook rule references get cooked: the rest is left out.'], size=12, mono=False)
f.save('s3-packaging')
