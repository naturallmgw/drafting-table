from svg import Fig
f = Fig(900, 330)
f.text(20, 28, 'A second camera can draw into a texture; post process changes the whole screen', size=15, weight=700, mono=False)
f.box(30, 70, 220, 60, 'Scene Capture 2D', col='c', sub='a camera with no screen', size=12.5)
f.box(330, 70, 220, 60, 'Render Target', col='i', sub='a texture it draws into', size=12.5)
f.arrow(250, 100, 328, 100)
for y, t in [(170, 'Minimap widget (Image brush)'), (220, 'Monitor material (CCTV)'), (270, 'Mirror, portal, inventory 3D view')]:
    f.box(620, y - 20, 250, 40, t, col='n', size=11)
    f.path(f'M550 100 C590 100, 580 {y}, 618 {y}', stroke='mute', arrow=True)
f.box(30, 200, 430, 90, '', col='c', fill_op=.05)
f.text(46, 224, 'Post process', size=12.5, weight=700)
f.lines(46, 248, ['volumes and camera settings: exposure, colour, vignette', 'post process materials: outlines, low-health red edge'], size=11, gap=20)
f.save('l8-render-targets')
