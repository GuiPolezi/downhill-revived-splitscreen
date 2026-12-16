"""The optional effects of REVIVED SETTINGS > Graphics > Performance (finding 183): each is switched
off where the game decides to draw it, by asking port/hle/pc_settings.c (port_fx_*). With a switch
on, the patched code does what the retail code does; off, the effect's draw data is not made or
not linked into the frame's chain. Nothing the game logic reads changes. Merged into
port/patches.py's PATCHES (same entry kinds, same checks).

- Shadows and sun glow: the riders' shadows (0021D250: func_0021D950 marks a shadow for the frame
  in scratchpad 0x70000208; every later step of it, the riders' silhouettes, the blur, the second
  scene walk and the ground's darkening, runs only for a marked one) and the sun's glow chain
  (00228328: the sun's request to func_00238740, the only place that sets the chain's pending flag
  D_0029E3A0, which func_002388F0 reads). The sun disc is the flare's first pass and stays.
- Lens flare: the flare object's header gives VU1 program 0x26D8 its pass count (00225DB0 writes
  18, one per row of its tables): pass 0 the source's disc, pass 1 its halo, passes 2-17 the
  ghosts along the line through the screen's centre. Off: 2 passes. The flare's Z probe
  (func_00228328) is not touched.
- Particles: func_0022E560 adds each visible emitter's packet to the frame's chain (from the asm
  func_0022E9A0); off, it adds none. The heat haze's two 64 x 64 textures (VU1 program 0x29C0,
  packets made once by func_00237918) are drawn only for those emitters: off, the program's MSCAL
  and MSCNT words are VIF NOPs.
"""

FX = 'extern int port_fx_shadows(void), port_fx_lens_flare(void), port_fx_particles(void), port_fx_split_skymap(void), port_fx_split_delta(void), port_fx_split_lens_flare(void);\n'


def add(PATCHES):
    def more(unit, *entries):
        PATCHES['unsorted/' + unit] = PATCHES.get('unsorted/' + unit, []) + list(entries)

    # Shadows: no shadow is marked for the frame.
    more('0021D250.c',
         ('text', 'extern void func_0021E1B0(float *, float *);', 'extern void func_0021E1B0(float *, float *);\n' + FX),
         ('text', 'if ((particle->flags >> buffer) & 1) {', 'if (((particle->flags >> buffer) & 1) && port_fx_shadows()) {'))
    # Sun glow: the sun asks for no glow chain.
    # 3-4P lens flare (finding 288): retail skips flare projection & Z-probes when >= 3 viewports.
    more('00228328.c',
         ('text', 'extern void func_00238740(int, int, int);', 'extern void func_00238740(int, int, int);\n' + FX),
         ('text', '    if (func_0023D608() >= 3) return 0;',
          '    if (func_0023D608() >= 3 && !port_fx_split_lens_flare()) return 0;'),
         ('text', '                func_00238740((int)(proj.x * 16.0f), (int)(proj.y * 16.0f), index);',
          '                if (port_fx_shadows()) func_00238740((int)(proj.x * 16.0f), (int)(proj.y * 16.0f), index);'))
    # 3-4P lens flare (finding 288): retail skips particle/pickup flare collection at 4 players.
    more('00228090.c',
         ('text', 'extern int func_0023D608(void);',
          'extern int func_0023D608(void);\nextern int port_fx_split_lens_flare(void);'),
         ('text', ' if(*count<74 && func_0023D608()<4) {',
          ' if(*count<74 && (func_0023D608()<4 || port_fx_split_lens_flare())) {'))
    # Lens flare: the disc and its halo only.
    more('00226588.c',
         ('text', 'extern char D_26D8[];', 'extern char D_26D8[];\n' + FX),
         ('text', 'base[6]=count;', 'base[6]=count; base[5]=port_fx_lens_flare() ? 18 : 2;'))
    # Particles: no emitter's packet in the chain, and the haze textures' program not started.
    more('0022E560.c',
         ('text', 'extern int func_00219EE8(int, Entry *, int *);',
          'extern int func_00219EE8(int, Entry *, int *);\n' + FX + 'extern void port_fx_haze(int on);\n'),
         ('text', '    Entry *entry = &D_0067DF90[obj->x2814];\n    int n;\n',
          '    Entry *entry = &D_0067DF90[obj->x2814];\n    int n;\n\n'
          '    port_fx_haze(port_fx_particles());\n'
          '    if (!port_fx_particles()) return p;\n'))
    # The program runs in two parts: MSCAL 0x29C0 into the first target, then MSCNT (continue at
    # the address it stopped at) into the second. Both words become NOPs together: an MSCNT alone
    # would continue the program before it.
    more('002370E0.c',
         ('text', '    p3->x7C=((unsigned int)D_29C0>>3)|0x14000000;',
          '    p3->x7C=((unsigned int)D_29C0>>3)|0x14000000;\n'
          '    { extern void port_fx_haze_word(unsigned int *); port_fx_haze_word((unsigned int *)&p3->x7C); }'),
         ('text', '    p6->x0=0x11000000; p6->x4=0x17000000; p6->x8=0; p6->xC=0x11000000;',
          '    p6->x0=0x11000000; p6->x4=0x17000000; p6->x8=0; p6->xC=0x11000000;\n'
          '    { extern void port_fx_haze_word(unsigned int *); port_fx_haze_word((unsigned int *)&p6->x4); }'))
    # 3-4P skymaps: retail skips func_00216690 when func_0023D608() >= 3 (PS2 hardware limits);
    # func_001589A8 already registers the skymap node for all 3-4 viewports via func_0023D0B0.
    # 3-4P bottle throw target flash & dynamic rider lighting (finding 289): retail downgrades
    # lit VU1 programs D_1050/D_12F0 to unlit D_1638/D_6F0 via func_0022F870(0, ...) at >= 3P,
    # discarding func_0012D660's per-viewport red blinking flash and rider lighting.
    more('00215B68.c',
         ('text', 'extern void func_00216690(int arg);',
          'extern int port_fx_split_skymap(void);\nextern void func_00216690(int arg);'),
         ('text', ' if(D_0029E200 && func_0023D608()<3) {',
          ' if(D_0029E200 && (func_0023D608()<3 || port_fx_split_skymap())) {'),
         ('text', '    if (func_0023D608() >= 3) {\n        func_0022F870(0, (void *)0x70000000);\n    }',
          '    if (0 && func_0023D608() >= 3) {\n        func_0022F870(0, (void *)0x70000000);\n    }'))
    # 3-4P checkpoint split-time board (finding 287): retail only loads 0x1FA4 for players 0-1 and
    # only initializes 0x1FA5/0x1FA6 textures for players 0-1, then skips populating (func_0017C2A0),
    # positioning (func_00176A80), and drawing/stepping (func_00176ED8) at 3-4 players.
    more('00175A78.c',
         ('text', '    case_1FA4:\n        func_00176090(&obj->players[index], msg);\n        goto end;',
          '    case_1FA4:\n        func_00176090(&obj->players[index], msg);\n'
          '        if (D_004B2828[0] >= 3 && index == 0) func_00176090(&obj->players[2], msg);\n'
          '        if (D_004B2828[0] >= 4 && index == 1) func_00176090(&obj->players[3], msg);\n        goto end;'),
         ('text', '        if (D_004B2828[0] >= 2)\n            func_00176138(&obj->players[1], msg);',
          '        if (D_004B2828[0] >= 2) func_00176138(&obj->players[1], msg);\n'
          '        if (D_004B2828[0] >= 3) func_00176138(&obj->players[2], msg);\n'
          '        if (D_004B2828[0] >= 4) func_00176138(&obj->players[3], msg);'),
         ('text', '        if (D_004B2828[0] >= 2)\n            func_001761D8(&obj->players[1], msg);',
          '        if (D_004B2828[0] >= 2) func_001761D8(&obj->players[1], msg);\n'
          '        if (D_004B2828[0] >= 3) func_001761D8(&obj->players[2], msg);\n'
          '        if (D_004B2828[0] >= 4) func_001761D8(&obj->players[3], msg);'))
    more('0017C010.c',
         ('text', 'extern void func_0017C2A0(Obj *obj);',
          'extern void func_0017C2A0(Obj *obj);\nextern int port_fx_split_delta(void);'),
         ('text', '    if (obj->track == 0 || D_004B25A0.x10C == 5) {',
          '    if (obj->track == 0 || D_004B25A0.x10C == 5 || (D_004B25A0.x288 >= 3 && !port_fx_split_delta())) {'),
         ('text', '    if (D_004B25A0.x288 == 1) {',
          '    if (D_004B25A0.x288 == 1 || D_004B25A0.x288 >= 3) {'))
    more('0017C2A0.c',
         ('text', 'void func_0017C2A0(Hud *hud) {',
          'extern int port_fx_split_delta(void);\nvoid func_0017C2A0(Hud *hud) {'),
         ('text', '    if (D_004B2828[0] < 3) {',
          '    if (D_004B2828[0] < 3 || port_fx_split_delta()) {'))
    more('00176A80.c',
         ('text', 'void func_00176A80(struct Obj *arg0) {',
          'extern int port_fx_split_delta(void);\nvoid func_00176A80(struct Obj *arg0) {'),
         ('text', '            if (temp_a1 != 0) {\n                func_00176930(arg0, temp_a1, arg0->x11A0, 1.2300000190734863f, 1.2000000476837158f, 0.4000000059604645f);\n            }',
          '            if (temp_a1 != 0) {\n                func_00176930(arg0, temp_a1, arg0->x11A0, 1.2300000190734863f, 1.2000000476837158f, 0.4000000059604645f);\n            }\n'
          '            if (arg0->x1310 > 0 && port_fx_split_delta() && arg0->x117C != 0) {\n'
          '                float split_off[4] = { arg0->x11F0[0] + 3.5f, arg0->x11F0[1] * 1.40f, arg0->x11F0[2] * 0.65f, arg0->x11F0[3] };\n'
          '                func_00176930(arg0, arg0->x117C, split_off, 1.0f, 1.0f, 1.0f);\n'
          '            }'))
    more('00176ED8.c',
         ('text', 'extern void func_0017C638(Obj *);',
          'extern void func_0017C638(Obj *);\nextern int port_fx_split_delta(void);'),
         ('text', '    } else if (obj->x127C != 0) {\n        func_001778D0(obj);',
          '    } else if (obj->x127C != 0) {\n'
          '        if (obj->x1310 > 0) {\n'
          '            if (port_fx_split_delta()) { func_0017C638(obj); --obj->x1310; }\n'
          '            else { obj->x1310 = 0; if (*(char **)((char *)obj + 0x117C)) (*(char **)((char *)obj + 0x117C))[4] = 0; }\n'
          '        }\n'
          '        func_001778D0(obj);'))
