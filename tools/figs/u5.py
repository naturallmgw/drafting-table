from svg import Fig
f = Fig(900, 320)
f.text(20, 28, 'Localisation: write FText once, gather it, translate it, switch culture at runtime', size=15, weight=700, mono=False)
steps = [('FText in code', 'LOCTEXT, String Tables,\nwidget text'), ('Gather', 'Localization Dashboard\nfinds every text'), ('Translate', 'en → bn in the editor\nor .po files'), ('Compile', 'builds .locres files'), ('Switch', 'Set Current Culture "bn"')]
for i, (t, sub) in enumerate(steps):
    x = 24 + i * 176
    f.box(x, 70, 156, 54, t, col='i' if i == 4 else 'c', size=12.5)
    f.lines(x + 78, 146, sub.split('\n'), size=10.5, anchor='middle', fill='mute')
    if i: f.arrow(x - 18, 97, x - 2, 97)
f.box(40, 210, 380, 70, '', col='n', fill_op=.05)
f.text(56, 236, 'Play', size=14, weight=700); f.text(220, 236, 'খেলুন', size=14, weight=700)
f.text(56, 264, '3 enemies left', size=12); f.text(220, 264, '৩ শত্রু বাকি', size=12)
f.lines(460, 220, ['Bangla needs a font that has its letters', '(for example Noto Sans Bengali) as a sub-font,', 'and numbers and plurals follow the culture.'], size=11.5, mono=False)
f.save('u5-localisation')
