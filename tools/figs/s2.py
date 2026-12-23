from svg import Fig
f = Fig(900, 360)
f.text(20, 28, 'Spend work where the player is looking: detail and updates fall off with distance', size=15, weight=700, mono=False)
cx, cy = 200, 200
for r, lab, col in [(150, 'far: tick every 0.5 s, LOD2, no shadows', 'mute'), (100, 'mid: tick 10×/s, LOD1', 'n'), (50, 'near: every frame, LOD0', 'ok')]:
    f.circle(cx, cy, r, stroke=col, sw=1.5)
f.circle(cx, cy, 7, fill='acc', stroke='acc'); f.text(cx, cy + 24, 'player', size=11, anchor='middle')
f.lines(380, 80, ['near (0–15 m): full detail, tick every frame', 'mid (15–40 m): LOD1, tick 10 times a second', 'far (40 m+): LOD2 or HLOD, tick twice a second', 'not rendered recently: animation and FX paused', 'outside World Partition range: not loaded at all'], size=12.5, gap=26, mono=False)
f.note(380, 250, 'measure first (lesson 10-1), then cut the biggest cost', size=13)
f.lines(380, 290, ['Nanite handles LODs for static meshes automatically;', 'skeletal meshes, foliage cards and Tick still need you.'], size=11.5, mono=False)
f.save('s2-optimisation')
