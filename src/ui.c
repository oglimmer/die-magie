#include <stdlib.h>
#include <string.h>
#include "ui.h"

unsigned char ui_col = C_LGREY;
unsigned char ui_rev = 0;
unsigned char ui_wrap = 1;
unsigned char ui_more = 1;
unsigned char ui_pics = 1;
unsigned char ui_top = 10;
static unsigned char titlekey;

unsigned char ui_titlekey(void) { return titlekey; }

void ui_num(int n)
{
    static char b[8];
    static unsigned char i;
    if (n < 0) { ui_putc('-'); n = -n; }
    i = 7;
    b[7] = 0;
    do { b[--i] = '0' + n % 10; n /= 10; } while (n);
    ui_print(b + i);
}

void ui_print(const char *s) { while (*s) ui_putc(*s++); }

#ifdef HOST
/* ---------- plain terminal version, for tests ---------- */
#include <stdio.h>
void ui_init(void) {}
void ui_clear(void) { printf("\n========\n"); }
void ui_putc(char c) { putchar(c); }
void ui_flush(void) {}
void ui_at(unsigned char x, unsigned char y, unsigned char w, const char *s,
           unsigned char col, unsigned char rev)
{ (void)x; (void)w; (void)col; (void)rev; printf("[bar%d] %s\n", y, s); }
void ui_input(char *buf, unsigned char max)
{
    fflush(stdout);
    if (!fgets(buf, max, stdin)) exit(0);
    buf[strcspn(buf, "\n")] = 0;
}
char ui_key(void) { char b[40]; ui_input(b, 40); return b[0]; }
void ui_wait(unsigned char f) { (void)f; }
void ui_seed(void) { char *s = getenv("SEED"); srand(s ? atoi(s) : 1); }
void ui_sfx(unsigned char n) { (void)n; }
void ui_pic(unsigned char n) { (void)n; }
void ui_setpics(unsigned char on) { ui_pics = on; }
void ui_title(void) { printf("TITLE\n"); titlekey = ui_key(); }
unsigned char ui_save(void *p, unsigned int len)
{ FILE *f = fopen("/dev/null", "wb"); (void)p; (void)len; if (f) fclose(f); return 0; }
unsigned char ui_load(void *p, unsigned int len) { (void)p; (void)len; return 0; }

#else
/* ---------- Commodore 64 ---------- */
#include <c64.h>
#include <cbm.h>
#include <peekpoke.h>

#define SCREEN ((unsigned char *)0xC400)
#define COLOR  ((unsigned char *)0xD800)
#define TOP (ui_top + 2)

extern unsigned char gfx_on, gfx_chars;   /* gfx.s */
void gfx_init(void);
void gfx_copy(void);
static unsigned char curpic;

static unsigned char cx, cy, lines;
static char word[41];
static unsigned char wlen;
static unsigned char wcol[41];
static const unsigned int rowofs[25] = {
    0, 40, 80, 120, 160, 200, 240, 280, 320, 360, 400, 440, 480, 520, 560,
    600, 640, 680, 720, 760, 800, 840, 880, 920, 960
};

static unsigned char sc(unsigned char c)   /* PETSCII -> screen code */
{
    if (c >= 0xC0) return c & 0x7F;
    if (c >= 0x40 && c < 0x60) return c & 0x1F;
    return c;
}

void ui_wait(unsigned char f) { while (f--) waitvsync(); }

static void sid_off(void) { memset((void *)0xD400, 0, 24); SID.amp = 15; }

void ui_init(void)
{
    VIC.bordercolor = C_BLACK;
    VIC.bgcolor0 = C_BLACK;
    POKE(657, 128);           /* no SHIFT + C= switch */
    sid_off();
    ui_clear();
    gfx_init();
}

static void picoff(void)
{
    gfx_on = 0;
    ui_wait(2);
}

/* show picture n. It comes from disk, if it is not there already */
void ui_pic(unsigned char n)
{
    static char name[4] = "p00";
    if (!ui_pics) return;
    if (n != curpic) {
        picoff();
        curpic = 0;
        name[1] = '0' + n / 10;
        name[2] = '0' + n % 10;
        if (cbm_load(name, 8, (void *)0xE000) != 4000) return;
        gfx_copy();
        curpic = n;
    }
    gfx_on = 1;
}

void ui_setpics(unsigned char on)
{
    picoff();
    ui_pics = on;
    curpic = 0;
    ui_top = on ? 10 : 0;
    ui_clear();
}

void ui_clear(void)
{
    memset(SCREEN, 32, 1000);
    memset(COLOR + rowofs[ui_top], C_LGREY, 1000 - rowofs[ui_top]);
    cx = 0; cy = TOP; lines = 0; wlen = 0;
}

char ui_key(void)
{
    static char k;
    ui_flush();
    while (!(k = cbm_k_getin())) ;
    lines = 0;
    return k;
}

void ui_seed(void) { srand(PEEK(0xA2) + (PEEK(0xA1) << 8) + PEEK(0xD012)); }

static void scroll(void)
{
    static unsigned char r;
    /* row by row, so that source and target never overlap */
    for (r = TOP; r < 24; ++r) {
        memcpy(SCREEN + rowofs[r], SCREEN + rowofs[r + 1], 40);
        memcpy(COLOR + rowofs[r], COLOR + rowofs[r + 1], 40);
    }
    memset(SCREEN + 960, 32, 40);
}

static void newline(void)
{
    cx = 0;
    if (cy < 24) ++cy; else scroll();
    if (++lines >= 24 - TOP && ui_more) {
        ui_at(0, 24, 40, "              -- key --", C_DGREY, 0);
        while (!cbm_k_getin()) ;
        memset(SCREEN + 960, 32, 40);
        lines = 0;
    }
}

static void rawput(unsigned char code, unsigned char col)
{
    static unsigned int o;
    if (cx == 40) newline();
    o = rowofs[cy] + cx;
    SCREEN[o] = code;
    COLOR[o] = col;
    ++cx;
}

void ui_flush(void)
{
    static unsigned char i;
    if (!wlen) return;
    if (cx + wlen > 40) newline();
    for (i = 0; i < wlen; ++i) rawput(word[i], wcol[i]);
    wlen = 0;
}

void ui_putc(char c)
{
    if (c == '\n') { ui_flush(); newline(); return; }
    if (c == ' ' && ui_wrap) {
        ui_flush();
        if (cx && cx < 40) rawput(ui_rev ? 160 : 32, ui_col);
        return;
    }
    word[wlen] = sc(c) | (ui_rev ? 0x80 : 0);
    wcol[wlen] = ui_col;
    if (++wlen == 40 || !ui_wrap) ui_flush();
}

void ui_at(unsigned char x, unsigned char y, unsigned char w, const char *s,
           unsigned char col, unsigned char rev)
{
    static unsigned char *p, *q;
    static unsigned char r;
    p = SCREEN + rowofs[y] + x;
    q = COLOR + rowofs[y] + x;
    r = rev ? 0x80 : 0;
    while (w--) {
        *p++ = (*s ? sc(*s++) : 32) | r;
        *q++ = col;
    }
}

void ui_input(char *buf, unsigned char max)
{
    static unsigned char n, blink;
    static char k;
    static const char *f;
    ui_flush();
    n = 0;
    lines = 0;
    for (;;) {
        blink = 0;
        while (!(k = cbm_k_getin())) {
            waitvsync();
            SCREEN[rowofs[cy] + cx] = (blink & 16) ? 32 : 160;
            COLOR[rowofs[cy] + cx] = ui_col;
            ++blink;
        }
        SCREEN[rowofs[cy] + cx] = 32;
        f = 0;
        if (k == KEY_F1) f = "look";
        if (k == KEY_F3) f = "inventory";
        if (k == KEY_F5) f = "map";
        if (k == KEY_F7) f = "help";
        if (f) {
            while (n) { --n; --cx; SCREEN[rowofs[cy] + cx] = 32; }
            while (*f) { buf[n++] = *f; rawput(sc(*f++), ui_col); }
            break;
        }
        if (k == '\n') break;
        if (k == 0x14) {
            if (n) { --n; --cx; SCREEN[rowofs[cy] + cx] = 32; }
            continue;
        }
        if ((unsigned char)k >= 0xC1 && (unsigned char)k <= 0xDA) k &= 0x7F;
#ifdef DE
        /* like the keys of the German C64: : ; @ are umlauts */
        if (k == ':' || k == ';' || k == '@') {
            if (n < max - 1 && cx < 39) {
                k = k == ';' ? 0xE1 : (k == ':' ? 0xE2 : 0xE3);
                buf[n++] = k;
                rawput(sc(k), ui_col);
            }
            continue;
        }
#endif
        if ((unsigned char)k < 32 || (unsigned char)k > 0x5A) continue;
        if (n < max - 1 && cx < 39) { buf[n++] = k; rawput(sc(k), ui_col); }
    }
    buf[n] = 0;
    newline();
    lines = 0;
}

/* ---------- sound ---------- */
static void tone(unsigned int f, unsigned char wave, unsigned char t)
{
    SID.v3.ad = 0x09;
    SID.v3.sr = 0x00;
    SID.v3.pw = 0x0800;
    SID.v3.freq = f;
    SID.v3.ctrl = wave;
    SID.v3.ctrl = wave | 1;
    ui_wait(t);
    SID.v3.ctrl = wave;
}

void ui_sfx(unsigned char n)
{
    static unsigned char i;
    switch (n) {
    case SFX_STEP: tone(1200, 0x80, 4); tone(900, 0x80, 4); break;
    case SFX_DICE: for (i = 0; i < 4; ++i) tone(9000 + i * 1500, 0x80, 3); break;
    case SFX_HIT: tone(5000, 0x80, 4); tone(2500, 0x40, 5); break;
    case SFX_HURT: tone(2200, 0x20, 5); tone(1500, 0x20, 7); break;
    case SFX_MAGIC: for (i = 0; i < 8; ++i) tone(4000 + i * 1700, 0x10, 3); break;
    case SFX_GOOD: tone(8583, 0x10, 6); tone(10814, 0x10, 6);
                   tone(12860, 0x10, 6); tone(17167, 0x10, 12); break;
    case SFX_DEATH: for (i = 0; i < 7; ++i) tone(4300 - i * 500, 0x20, 9); break;
    }
}

/* ---------- title ---------- */
/* Note table, PAL. 0 = rest. Index 1 = A2, one step per half tone. */
static const unsigned int notes[] = {
    0, 1873, 1984, 2102, 2227, 2360, 2500, 2649, 2806, 2973, 3150, 3337, 3535,
    3746, 3968, 4204, 4454, 4719, 5000, 5297, 5612, 5946, 6299, 6674, 7071,
    7491, 7937, 8409, 8909, 9438, 10000, 10594, 11224, 11892, 12599, 13348, 14142
};
static const unsigned char lead[64] = {
    25,0,28,0,32,0,30,28, 27,0,28,0,20,0,0,0,
    21,0,25,0,28,0,27,25, 23,0,20,0,23,0,0,0,
    25,0,28,0,32,0,33,32, 30,0,28,0,27,0,0,0,
    21,0,25,0,28,0,27,23, 25,0,0,0,25,0,0,0
};
static const unsigned char arp[8][4] = {
    {1,8,13,16}, {8,12,15,20}, {9,13,16,21}, {4,8,11,16},
    {1,8,13,16}, {6,9,13,18}, {9,13,16,21}, {1,8,13,16}
};
static const unsigned char logo[2][5][32] = {
  { "XXXX  XXXXX XXXXX", "X   X   X   X", "X   X   X   XXXX",
    "X   X   X   X", "XXXX  XXXXX XXXXX" },
  { "X   X  XXX   XXXX XXXXX XXXXX", "XX XX X   X X       X   X",
    "X X X XXXXX X  XX   X   XXXX", "X   X X   X X   X   X   X",
    "X   X X   X  XXXX XXXXX XXXXX" }
};
static const unsigned char glow[16] = { 6,6,4,4,14,14,3,3,1,3,3,14,14,4,4,6 };

static void drawlogo(unsigned char l, unsigned char x, unsigned char y)
{
    static unsigned char r, c;
    for (r = 0; r < 5; ++r)
        for (c = 0; logo[l][r][c]; ++c)
            if (logo[l][r][c] != ' ') SCREEN[rowofs[y + r] + x + c] = 160;
}

void ui_title(void)
{
    static unsigned char step, tick, i, n, phase;
    static char k;
    ui_setpics(1);
    gfx_chars = 0x14;         /* graphics letters */
    ui_at(3, 24, 34, "loading...", C_DGREY, 0);
    ui_pic(PIC_TITLE);
    drawlogo(0, 11, 11);
    drawlogo(1, 5, 17);
    ui_at(8, 23, 30, "a tale of the last light", C_LGREY, 0);
    ui_at(3, 24, 34, "  n = new game   l = load game", C_YELLOW, 0);
    SID.v1.ad = 0x0A; SID.v1.sr = 0x00; SID.v1.pw = 0x0600;
    SID.v2.ad = 0x09; SID.v2.sr = 0x00;
    SID.amp = 15;
    step = tick = phase = 0;
    for (;;) {
        k = cbm_k_getin();
        if (k == 'n' || k == 'l' || k == '\n' || k == ' ') break;
        waitvsync();
        if (tick == 0) {
            n = lead[step & 63];
            if (n) { SID.v1.freq = notes[n]; SID.v1.ctrl = 0x40; SID.v1.ctrl = 0x41; }
            SID.v2.freq = notes[arp[(step >> 3) & 7][step & 3]];
            SID.v2.ctrl = 0x10; SID.v2.ctrl = 0x11;
            ++step;
        }
        if (++tick == 11) tick = 0;
        if (!(tick & 3)) {
            ++phase;
            for (i = 0; i < 11; ++i)
                memset(COLOR + rowofs[11 + i] + 4, glow[(phase - i) & 15], 32);
        }
    }
    titlekey = k;
    sid_off();
    ui_clear();
    gfx_chars = 0x16;
}

/* ---------- disk ---------- */
static unsigned char disk_ok(void)
{
    static char b[4];
    static int n;
    n = cbm_read(15, b, 2);
    return n == 2 && b[0] == '0' && b[1] == '0';
}

unsigned char ui_save(void *p, unsigned int len)
{
    static unsigned char ok;
    if (cbm_open(15, 8, 15, "s0:magie.sav")) { cbm_close(15); return 0; }
    cbm_close(15);
    if (cbm_save("magie.sav", 8, p, len)) return 0;
    if (cbm_open(15, 8, 15, "")) { cbm_close(15); return 0; }
    ok = disk_ok();
    cbm_close(15);
    return ok;
}

unsigned char ui_load(void *p, unsigned int len)
{
    return cbm_load("magie.sav", 8, p) == len;
}
#endif
