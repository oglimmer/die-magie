/* Screen, keyboard, sound and disk. ui.c has a C64 part and a test part (HOST). */
#ifndef UI_H
#define UI_H

#ifdef __CC65__
/* our own letters: a" o" u" ss A" O" U" (see gfx.s) */
#pragma charmap(0xE1, 0xE1)
#pragma charmap(0xE2, 0xE2)
#pragma charmap(0xE3, 0xE3)
#pragma charmap(0xE4, 0xE4)
#pragma charmap(0xE5, 0xE5)
#pragma charmap(0xE6, 0xE6)
#pragma charmap(0xE7, 0xE7)
#endif

#define C_BLACK 0
#define C_WHITE 1
#define C_RED 2
#define C_CYAN 3
#define C_PURPLE 4
#define C_GREEN 5
#define C_BLUE 6
#define C_YELLOW 7
#define C_ORANGE 8
#define C_BROWN 9
#define C_LRED 10
#define C_DGREY 11
#define C_GREY 12
#define C_LGREEN 13
#define C_LBLUE 14
#define C_LGREY 15

#define SFX_STEP 0
#define SFX_DICE 1
#define SFX_HIT 2
#define SFX_HURT 3
#define SFX_MAGIC 4
#define SFX_GOOD 5
#define SFX_DEATH 6

#define KEY_F1 0x85
#define KEY_F3 0x86
#define KEY_F5 0x87
#define KEY_F7 0x88

extern unsigned char ui_col;   /* text colour */
extern unsigned char ui_rev;   /* 1 = reverse letters */
extern unsigned char ui_wrap;  /* 1 = word wrap */

extern unsigned char ui_more;  /* 0 = no "-- key --" stops */
extern unsigned char ui_pics;  /* 1 = pictures on */
extern unsigned char ui_top;   /* row of the status bar */

/* pictures 1-20 are the rooms */
#define PIC_TITLE 21
#define PIC_GOOD 22
#define PIC_DARK 23

void ui_pic(unsigned char n);
void ui_setpics(unsigned char on);
void ui_init(void);
void ui_clear(void);
void ui_putc(char c);
void ui_print(const char *s);
void ui_num(int n);
void ui_flush(void);
/* fixed text at x,y, padded to width w */
void ui_at(unsigned char x, unsigned char y, unsigned char w, const char *s,
           unsigned char col, unsigned char rev);
void ui_input(char *buf, unsigned char max);
char ui_key(void);
void ui_wait(unsigned char frames);
void ui_seed(void);
void ui_sfx(unsigned char n);
void ui_title(void);           /* draws title, plays music, returns on key */
unsigned char ui_titlekey(void);
unsigned char ui_save(void *p, unsigned int len);  /* 1 = ok */
unsigned char ui_load(void *p, unsigned int len);
#endif
