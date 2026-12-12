/* 3-4 player split-screen vertical track minimap (finding 286).
   Draws a full-screen 2D start-to-finish progress bar along the center vertical seam between
   P1/P3 (left) and P2/P4 (right), with color-coded human markers (P1-P4) and smaller gray dots
   for AI riders. Drawing-only: reads game state (D_004B25A0, D_0043EEC0, D_003B2270, D_002AF2C0)
   without modifying it, and submits one self-contained GIF packet with full-screen SCISSOR_1
   onto the last viewport's 2D display list right before func_00210460. */

#include "hle.h"

#include <math.h>
#include <stdint.h>
#include <string.h>

extern char D_00398C40[];  /* x5BE4: pause state */
extern char D_004B25A0[];  /* x10C: mode, x288: human count */
extern char D_0043EEC0[];  /* x488: race phase (1 countdown, 2-4 racing) */
extern char D_003B2270[];  /* x150 + x127C: P1 HUD on; x4F50: start Z, x4F54: finish Z */
extern char D_002AF2C0[];  /* riders[10] (stride 0x7BD0); x501A8: total active count */
extern char D_00513B00[];  /* 2D display lists */

void *func_001FD430(unsigned int size);
void func_0023D618(int view, int *x, int *y);
void func_0023D650(int view, int *w, int *h);
void func_002105A0(void *lists, void *qword, int r, int g, int b, int a);
void func_00210420(void *lists, unsigned int address);
int port_fx_split_minimap(void);

enum {
    RIDER_STRIDE = 0x7BD0,
    MAX_RIDERS = 10,
    MAX_RECTS = 28,
    /* 1 DMA tag + 1 A+D tag + 2 regs + 2 sprite tags + MAX_RECTS * 4 qwords + spare */
    PACKET_QWORDS = 12 + MAX_RECTS * 4,
};

typedef struct {
    int x0, y0, x1, y1;
    int r, g, b, a;
} MiniRect;

/* Player colors matching func_0017B848's 3-4P overhead arrows:
   P1 blue, P2 red, P3 yellow, P4 green. */
static const unsigned char player_rgb[4][3] = {
    { 55, 110, 235},  /* P1 (top-left): blue */
    {225,  60,  60},  /* P2 (top-right): red */
    {250, 235,  30},  /* P3 (bottom-left): yellow */
    { 30, 200,  65},  /* P4 (bottom-right): green */
};

static uint64_t *minimap_packet;

static float rider_progress(const char *rider, float start_z, float denom)
{
    const char *body = *(const char *const *)(rider + 0x792C);
    if (!body) return 0.0f;
    float z = *(const float *)(body + 0x18);
    float t = (start_z - z) / denom;
    if (t < 0.0f) return 0.0f;
    if (t > 1.0f) return 1.0f;
    return t;
}

/* Write GS XYZ2 directly without func_00210578's port_ws_point(), which maps X around view 0
   (the top-left quadrant in 3-4P) and would skew/stretch a bar straddling the center seam. */
static void emit_xyz2(uint64_t *q, int x, int y)
{
    q[0] = ((uint64_t)(uint32_t)(x << 4)) | (((uint64_t)(uint32_t)(y << 4)) << 32);
    q[1] = 0x0000000000FFFF28ull;
}

static uint64_t *emit_rects(uint64_t *q, const MiniRect *rects, int count, int blended, int eop)
{
    if (count <= 0) return q;
    /* PRIM sprite: 0x46 blended, 0x06 opaque; PRE=1, NREG=4 (RGBAQ, XYZ2, RGBAQ, XYZ2 = 0x5151). */
    uint64_t tag = (blended ? 0x4023400000000000ull : 0x4003400000000000ull)
                 | (eop ? 0x8000ull : 0ull)
                 | (uint64_t)(count & 0x7FFF);
    q[0] = tag;
    q[1] = 0x5151ull;
    q += 2;
    for (int i = 0; i < count; i++) {
        func_002105A0(D_00513B00, q, rects[i].r, rects[i].g, rects[i].b, rects[i].a); q += 2;
        emit_xyz2(q, rects[i].x0, rects[i].y0); q += 2;
        func_002105A0(D_00513B00, q, rects[i].r, rects[i].g, rects[i].b, rects[i].a); q += 2;
        emit_xyz2(q, rects[i].x1, rects[i].y1); q += 2;
    }
    return q;
}

void port_split_minimap_draw(void *chain, int view_start, int num_views)
{
    if (chain != (void *)D_00513B00 || view_start != 0 || num_views < 3) return;
    if (!port_fx_split_minimap()) return;
    if (*(const int *)(D_00398C40 + 0x5BE4) != 0) return;  /* paused */
    int humans = *(const int *)(D_004B25A0 + 0x288);
    if (humans < 3) return;
    int mode = *(const int *)(D_004B25A0 + 0x10C);
    if (mode == 10 || mode == 15) return;  /* replay/attract or Mosh Pit arena */
    int phase = *(const int *)(D_0043EEC0 + 0x488);
    if (phase != 1 && (unsigned)(phase - 2) >= 3u) return;  /* only during countdown and race */
    int hud_on = *(const int *)(D_003B2270 + 0x150 + 0x127C);
    if (!hud_on) return;

    float start_z = *(const float *)(D_003B2270 + 0x4F50);
    float finish_z = *(const float *)(D_003B2270 + 0x4F54);
    float denom = start_z - finish_z;
    if (fabsf(denom) < 1.0f) return;

    int total = *(const int *)(D_002AF2C0 + 0x501A8);
    if (total <= 0) return;
    if (total > MAX_RIDERS) total = MAX_RIDERS;

    if (!minimap_packet) {
        size_t bytes = (size_t)PACKET_QWORDS * 16u;
        uintptr_t at = ((uintptr_t)func_001FD430((unsigned)(bytes + 15u)) + 15u) & ~(uintptr_t)15u;
        minimap_packet = (uint64_t *)at;
        if (!minimap_packet) return;
    }

    /* Derive the full-screen bounds and vertical center seam from views 0 (top-left),
       1 (top-right) and 2 (bottom-left). */
    int cx0, cy0, vw0, vh0, cx1, cy1, vw1, vh1, cx2, cy2, vw2, vh2;
    func_0023D618(0, &cx0, &cy0); func_0023D650(0, &vw0, &vh0);
    func_0023D618(1, &cx1, &cy1); func_0023D650(1, &vw1, &vh1);
    func_0023D618(2, &cx2, &cy2); func_0023D650(2, &vw2, &vh2);

    int left = cx0 - (vw0 >> 1);
    int right = cx1 + (vw1 >> 1);
    int top = cy0 - (vh0 >> 1);
    int bottom = cy2 + (vh2 >> 1);
    int full_w = right - left;
    int full_h = bottom - top;
    if (full_w <= 0 || full_h <= 0) return;

    int center_x = (left + right) >> 1;
    int bar_top = top + 8;
    int bar_bottom = bottom - 8;
    int bar_h = bar_bottom - bar_top;
    if (bar_h < 16) return;

    MiniRect blended[4];
    int n_blended = 0;
    MiniRect opaque[MAX_RECTS];
    int n_opaque = 0;

    /* Slim vertical bar centered on the divider seam (styled after the 2P vertical bar):
       thin green frame + dark interior so it stays clear of P1/P3 boost meters. */
    blended[n_blended++] = (MiniRect){center_x - 3, bar_top - 2, center_x + 3, bar_bottom + 2, 30, 150, 50, 115};
    blended[n_blended++] = (MiniRect){center_x - 2, bar_top - 1, center_x + 2, bar_bottom + 1, 10, 12, 14, 110};

    /* Start cap (top) and finish cap (bottom). */
    opaque[n_opaque++] = (MiniRect){center_x - 3, bar_top - 1, center_x + 3, bar_top + 1, 220, 220, 220, 128};
    opaque[n_opaque++] = (MiniRect){center_x - 3, bar_bottom - 1, center_x + 3, bar_bottom + 1, 255, 220, 80, 128};

    /* Smaller gray squares for AI riders (drawn behind human markers). */
    for (int i = humans; i < total && n_opaque < MAX_RECTS - 8; i++) {
        const char *rider = D_002AF2C0 + (size_t)i * RIDER_STRIDE;
        if (*(const int *)(rider + 0x7A5C) == 0) continue;
        float t = rider_progress(rider, start_z, denom);
        int my = bar_top + (int)(t * (float)(bar_h - 1) + 0.5f);
        opaque[n_opaque++] = (MiniRect){center_x - 2, my - 1, center_x + 2, my + 2, 175, 175, 175, 128};
    }

    /* Color-coded human markers (P4 down to P1 so P1 renders on top on ties). */
    int hcount = humans > 4 ? 4 : humans;
    for (int i = hcount - 1; i >= 0 && n_opaque + 2 <= MAX_RECTS; i--) {
        const char *rider = D_002AF2C0 + (size_t)i * RIDER_STRIDE;
        if (*(const int *)(rider + 0x7A5C) == 0) continue;
        float t = rider_progress(rider, start_z, denom);
        int my = bar_top + (int)(t * (float)(bar_h - 1) + 0.5f);
        /* 1 px dark outline + single solid colored square/bar. */
        opaque[n_opaque++] = (MiniRect){center_x - 4, my - 3, center_x + 4, my + 3, 10, 10, 10, 128};
        opaque[n_opaque++] = (MiniRect){center_x - 3, my - 2, center_x + 3, my + 2,
                                        player_rgb[i][0], player_rgb[i][1], player_rgb[i][2], 128};
    }

    uint64_t *start = minimap_packet;
    memset(start, 0, (size_t)PACKET_QWORDS * 16u);
    uint64_t *q = start + 2;

    /* A+D tag (NREG=1, FLG=PACKED, EOP=0, NLOOP=2): full-screen SCISSOR_1 (0x40) + ALPHA_1 (0x42). */
    uint64_t scissor = ((uint64_t)(full_w - 1) << 16) | ((uint64_t)(full_h - 1) << 48);
    q[0] = 0x1000000000000002ull; q[1] = 0xEull; q += 2;
    q[0] = scissor;               q[1] = 0x40ull; q += 2;
    q[0] = 0x5000000044ull;       q[1] = 0x42ull; q += 2;

    q = emit_rects(q, blended, n_blended, 1, n_opaque == 0);
    q = emit_rects(q, opaque, n_opaque, 0, 1);

    /* RET DMA tag (0x60000000 | qwc) returning to D_00513B00's post-viewport CALL list. */
    uint32_t qwc = (uint32_t)((q - start) / 2 - 1);
    start[0] = (uint64_t)(qwc | 0x60000000u);
    start[1] = 0;

    /* Append onto D_00513B00's post-viewport list (func_00210420, after func_0017B7A8's black
       4P split-screen crosshair) so the center divider line does not split the markers in two. */
    func_00210420(D_00513B00, (unsigned int)(uintptr_t)start);
}
