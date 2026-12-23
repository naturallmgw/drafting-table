from svg import Fig
f = Fig(900, 360)
f.text(20, 28, 'Two products answer most game questions: dot for "in front?", cross for "left or right?"', size=15, weight=700, mono=False)
cx, cy = 200, 210
f.add(f'<path d="M{cx} {cy} L{cx+150*0.5} {cy-150*0.866} A150 150 0 0 1 {cx+150*0.5} {cy+150*0.866} Z" fill="var(--ok)" fill-opacity=".14" stroke="var(--ok)" stroke-width="1.2"/>')
f.text(cx + 82, cy - 140, '60° each side', size=10, fill='ok')
f.circle(cx, cy, 8, fill='acc', stroke='acc'); f.text(cx - 10, cy + 26, 'turret', size=11, anchor='middle')
f.arrow(cx, cy, cx + 120, cy, stroke='ink', sw=2); f.text(cx + 124, cy + 4, 'Forward', size=11)
f.circle(cx + 100, cy - 30, 6, fill='c', stroke='c'); f.text(cx + 110, cy - 34, 'A: dot 0.96, seen', size=11)
f.circle(cx + 40, cy + 120, 6, fill='i', stroke='i'); f.text(cx + 52, cy + 124, 'B: dot 0.32, outside 60°', size=11)
f.circle(cx - 90, cy - 50, 6, fill='mute', stroke='mute'); f.text(cx - 160, cy - 62, 'C: dot −0.87, behind', size=11)
f.lines(470, 90, ['Dot(Forward, ToTarget.GetSafeNormal())', '  1 = straight ahead, 0 = to the side, −1 = behind', '  inside a 60° half-angle cone when ≥ cos(60°) = 0.5', '', 'Cross(Forward, ToTarget).Z', '  > 0: target is to the right (Unreal: Z up, left-handed)', '  < 0: target is to the left', '', 'FRotator: Pitch, Yaw, Roll in degrees, easy to read', 'FQuat: no gimbal lock, use for blending rotations'], size=11.5, gap=21)
f.save('c9-maths')
