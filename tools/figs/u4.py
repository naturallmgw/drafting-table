from svg import Fig
f = Fig(900, 360)
f.text(20, 28, 'CommonUI: a stack of activatable screens; the top one gets input', size=15, weight=700, mono=False)
for i, (t, col) in enumerate([('HUD (layer: Game)', 'g'), ('Pause menu', 'c'), ('Settings', 'c'), ('Confirm dialog', 'i')]):
    y = 260 - i * 50
    f.rect(60 + i * 16, y, 300, 44, fill=col, stroke=col, op=.18 if i < 3 else .35, r=6)
    f.text(76 + i * 16, y + 27, t, size=12, weight=700 if i == 3 else 400)
f.text(90, 320, 'Widget stack: push to open, Back to pop', size=11, fill='mute')
f.note(420, 110, 'only the top screen is active:', size=13)
f.note(420, 130, 'it receives focus and input', size=13)
f.rect(420, 170, 400, 120, fill='n', stroke='n', op=.06, r=6)
f.text(436, 194, 'Input action → shows the right icon', size=12, weight=700)
f.text(436, 222, 'Keyboard: [Esc] Back    [Enter] Select', size=11.5)
f.text(436, 246, 'Xbox:     (B) Back      (A) Select', size=11.5)
f.text(436, 270, 'PlayStation: (○) Back   (×) Select', size=11.5)
f.save('u4-commonui')
