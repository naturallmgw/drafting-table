from svg import Fig
f = Fig(900, 400)
f.text(20, 28, 'One skeleton, many meshes; retargeting moves animation between skeletons', size=15, weight=700, mono=False)
def skel(ox, oy, s, col):
    pts = {'pelvis': (0, 0), 'spine': (0, -60), 'neck': (0, -110), 'head': (0, -130), 'hand_l': (-50, -40), 'hand_r': (50, -40), 'foot_l': (-20, 90), 'foot_r': (20, 90), 'knee_l': (-16, 45), 'knee_r': (16, 45), 'el_l': (-35, -75), 'el_r': (35, -75)}
    P = {k: (ox + x * s, oy + y * s) for k, (x, y) in pts.items()}
    for a, b in [('pelvis', 'spine'), ('spine', 'neck'), ('neck', 'head'), ('neck', 'el_l'), ('el_l', 'hand_l'), ('neck', 'el_r'), ('el_r', 'hand_r'), ('pelvis', 'knee_l'), ('knee_l', 'foot_l'), ('pelvis', 'knee_r'), ('knee_r', 'foot_r')]:
        f.line(*P[a], *P[b], stroke=col, sw=3)
    for k, (x, y) in P.items(): f.circle(x, y, 3.5, fill=col, stroke=col)
    return P
P = skel(120, 210, 1.0, 'n')
f.text(120, 340, 'SK_Mannequin skeleton', size=11.5, anchor='middle'); f.text(120, 356, '(bones, no surface)', size=10.5, anchor='middle', fill='mute')
for i, (t, col) in enumerate([('SKM_Manny', 'b'), ('SKM_Quinn', 'b'), ('Your hero (same skeleton)', 'g')]):
    y = 90 + i * 70
    f.box(250, y, 200, 46, t, col=col, size=12)
    f.path(f'M172 {150 + i * 30} C210 {150 + i * 30}, 210 {y + 23}, 248 {y + 23}', stroke='mute', arrow=True, dash='4 3')
f.note(250, 320, 'meshes sharing a skeleton', size=13); f.note(250, 338, 'share every animation', size=13)
Q = skel(720, 210, 1.25, 'i')
f.text(720, 360, 'A downloaded character (other skeleton)', size=11.5, anchor='middle')
f.box(500, 150, 140, 60, 'IK Retargeter', col='acc', sub='chain → chain')
f.arrow(468, 180, 498, 180, stroke='ink'); f.arrow(640, 180, 668, 180, stroke='ink')
f.text(500, 236, 'IK Rig on each skeleton names', size=10.5, fill='mute', mono=False); f.text(500, 252, 'its chains: Spine, LeftArm, LeftLeg…', size=10.5, fill='mute', mono=False)
f.circle(Q['hand_r'][0], Q['hand_r'][1], 9, stroke='acc', sw=2); f.text(Q['hand_r'][0], Q['hand_r'][1] + 26, 'socket on hand_r', size=11, fill='acc', anchor='middle')
f.save('n1-skeletons')
