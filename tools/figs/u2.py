from svg import Fig
f = Fig(900, 380)
f.text(20, 28, 'Menus: input modes, pausing and settings that are saved', size=15, weight=700, mono=False)
for i, (t, s, col) in enumerate([('Main menu level', 'Input: UI only, cursor on', 'c'), ('Gameplay', 'Input: Game only, cursor off', 'g'), ('Pause menu', 'Input: Game and UI, game paused', 'i')]):
    f.box(40 + i * 280, 60, 240, 60, t, col=col, sub=s, size=13)
f.arrow(280, 90, 318, 90, stroke='ink'); f.arrow(560, 90, 598, 90, stroke='ink')
f.text(299, 80, 'Play', size=10.5, anchor='middle', fill='mute'); f.text(579, 80, 'Esc', size=10.5, anchor='middle', fill='mute')
f.rect(40, 160, 820, 190, fill='n', stroke='n', op=.06, r=6)
f.text(56, 184, 'Settings screen', size=13, weight=700)
rows = [('Resolution / window mode', 'GameUserSettings → GameUserSettings.ini'), ('Quality (Low to Epic)', 'GameUserSettings: scalability'), ('Master / music / effects volume', 'Sound Classes + Sound Mix → save game'), ('Mouse sensitivity, invert Y', 'save game → applied by the controller'), ('Key bindings', 'Enhanced Input user settings'), ('Head bob on / off', 'save game → read by the camera code')]
for i, (a, b) in enumerate(rows):
    y = 210 + i * 22
    f.text(56, y, a, size=11.5); f.text(380, y, b, size=11.5, fill='mute')
f.save('u2-menus')
