from svg import Fig
f = Fig(900, 380)
f.text(20, 28, 'One server, many clients: the server decides, clients see copies', size=15, weight=700, mono=False)
f.box(340, 60, 220, 150, '', col='i', fill_op=.08); f.text(450, 84, 'SERVER (authority)', size=12.5, weight=700, anchor='middle')
f.lines(356, 110, ['GameMode (server only)', 'GameState  → all', 'PlayerState ×2 → all', 'Pawn A, Pawn B → all', 'PlayerController A, B'], size=11)
for i, (x, t) in enumerate([(40, 'CLIENT A'), (640, 'CLIENT B')]):
    f.box(x, 60, 220, 150, '', col='c', fill_op=.06); f.text(x + 110, 84, t, size=12.5, weight=700, anchor='middle')
    own = 'A' if i == 0 else 'B'
    other = 'B' if i == 0 else 'A'
    f.lines(x + 16, 110, ['GameState (copy)', 'PlayerStates (copies)', f'Pawn {own}: autonomous', f'Pawn {other}: simulated', f'PlayerController {own} only'], size=11)
f.arrow(262, 120, 338, 120, stroke='ink'); f.arrow(338, 150, 262, 150, stroke='ok')
f.arrow(638, 120, 562, 120, stroke='ink'); f.arrow(562, 150, 638, 150, stroke='ok')
f.text(300, 112, 'input, RPCs', size=10, anchor='middle', fill='mute'); f.text(300, 168, 'replicated', size=10, anchor='middle', fill='ok'); f.text(300, 180, 'state', size=10, anchor='middle', fill='ok')
f.lines(40, 250, ['Role on the server: Authority for everything.', 'Role on client A: its own pawn is AutonomousProxy (it predicts its own movement),', '  the other pawn is SimulatedProxy (it only shows what the server sends).', 'Listen server: one player is also the server. Dedicated server: no player, no rendering.'], size=12, mono=False)
f.save('m1-network')
