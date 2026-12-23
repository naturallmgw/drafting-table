from svg import Fig
f = Fig(900, 330)
f.text(20, 28, 'Capstone 2: a round loop the server runs and every client can see', size=15, weight=700, mono=False)
ph = [('Warmup', 'wait for players', 120), ('Playing', 'kills score, timer runs', 380), ('Round over', 'show winner 8 s', 640)]
for t, sub, x in ph:
    f.box(x, 80, 180, 60, t, col='i' if t == 'Playing' else 'c', sub=sub, size=13)
f.arrow(302, 110, 378, 110); f.arrow(562, 110, 638, 110)
f.path('M730 142 C730 220, 470 220, 470 144', stroke='ok', arrow=True, dash='5 3'); f.text(600, 214, 'reset scores, respawn all', size=10.5, anchor='middle', fill='ok')
f.lines(40, 250, ['GameMode (server): decides when phases change. GameState (everyone): replicates the Phase and the', 'server time the phase ends, so every HUD counts down locally without sending the clock each second.'], size=12, mono=False)
f.save('s6-arena')
