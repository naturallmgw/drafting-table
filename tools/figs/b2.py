from svg import Fig
f = Fig(900, 380)
f.text(20, 28, 'An enum names the states; Switch on Enum picks what each one does', size=15, weight=700, mono=False)
states = [('Green', 'ok', 6), ('Amber', 'warn', 2), ('Red', 'bad', 5), ('RedAmber', 'acc', 1)]
cx = [90, 290, 490, 690]
for i, (n, col, t) in enumerate(states):
    f.circle(cx[i], 120, 46, fill=col, stroke=col); f.add(f'<circle cx="{cx[i]}" cy="120" r="46" fill="var(--bg)" fill-opacity=".55"/>')
    f.text(cx[i], 116, n, size=13, anchor='middle', weight=700); f.text(cx[i], 134, f'{t} s', size=11, anchor='middle', fill='mute')
    j = (i + 1) % 4
    if i < 3: f.arrow(cx[i] + 48, 120, cx[j] - 50, 120, stroke='ink')
f.path('M690 168 C 690 220, 90 220, 90 168', stroke='ink', arrow=True)
f.text(390, 236, 'Next State: Switch on ELightState → set the next one, set a timer for its duration', size=11.5, anchor='middle', fill='mute', mono=False)
f.rect(20, 262, 420, 100, fill='c', stroke='c', op=.08, r=3)
f.text(34, 284, 'enum ELightState  (Enumeration asset)', size=12.5, weight=700)
f.text(34, 306, 'Green · Amber · Red · RedAmber', size=12, fill='mute')
f.text(34, 330, 'one value at a time; Switch on ELightState gives one', size=11.5, fill='mute', mono=False)
f.text(34, 348, 'exec pin per value, so you can\'t forget a case', size=11.5, fill='mute', mono=False)
f.rect(460, 262, 420, 100, fill='n', stroke='n', op=.08, r=3)
f.text(474, 284, 'struct FPlayerScore  (Structure asset)', size=12.5, weight=700)
f.text(474, 306, 'Name: Text · Score: Integer · Time: Float', size=12, fill='mute')
f.text(474, 330, 'many values bundled into one; an array of them', size=11.5, fill='mute', mono=False)
f.text(474, 348, 'is a scoreboard table', size=11.5, fill='mute', mono=False)
f.save('b2-states')
