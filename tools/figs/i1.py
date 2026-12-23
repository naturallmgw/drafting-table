from svg import Fig
f = Fig(900, 400)
f.text(20, 28, 'The navmesh: walkable floor as polygons, and a path the AI follows', size=15, weight=700, mono=False)
f.rect(40, 60, 560, 300, fill='g', stroke='g', op=.10, r=4)
f.text(50, 78, 'Nav Mesh Bounds Volume (press P to see the green)', size=11, fill='mute')
for x, y, w, h in [(180, 110, 70, 150), (360, 200, 120, 60)]:
    f.rect(x, y, w, h, fill='bad', stroke='bad', op=.25, r=3)
    f.rect(x - 16, y - 16, w + 32, h + 32, fill='none', stroke='bad', r=6, dash='4 3')
f.text(272, 118, 'crate: a hole in the', size=10.5, fill='mute'); f.text(272, 132, 'navmesh, widened by', size=10.5, fill='mute'); f.text(272, 146, 'the agent radius', size=10.5, fill='mute')
f.rect(470, 90, 110, 70, fill='c', stroke='c', op=.20, r=3); f.text(476, 108, 'Nav Modifier', size=10.5); f.text(476, 122, 'area: Water', size=10.5); f.text(476, 136, 'cost x5', size=10.5)
pts = [(80, 320), (150, 300), (290, 280), (330, 180), (520, 190), (560, 300)]
f.path('M' + ' L'.join(f'{x} {y}' for x, y in pts), stroke='acc', sw=2.5, arrow=True)
for x, y in pts: f.circle(x, y, 4, fill='acc', stroke='acc')
f.circle(80, 320, 10, fill='b', stroke='b'); f.text(66, 346, 'guard', size=11)
f.text(530, 330, 'waypoint', size=11)
f.path('M610 220 C650 180, 680 180, 700 200', stroke='i', sw=2, arrow=True, dash='5 3'); f.text(616, 176, 'Nav Link Proxy: jump down', size=10.5, fill='i')
f.rect(690, 200, 180, 160, fill='g', stroke='g', op=.10, r=4); f.text(700, 222, 'lower floor', size=11, fill='mute')
f.note(702, 262, 'path = corners', size=13); f.note(702, 280, 'between polygons;', size=13); f.note(702, 298, 'the AI walks', size=13); f.note(702, 316, 'corner to corner', size=13)
f.save('i1-navmesh')
