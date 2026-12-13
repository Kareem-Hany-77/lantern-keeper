#include "sprite.h"

// Crawler 15x11, bat 13x8, ghost 13x15, oil drop 7x11 pixels (drawn at 2x)
// One character = one pixel ("." transparent). Colours are in sprite.cpp.

static const char *const CRAWLER_A_ROWS[11] = {
	"...k...k...k...",
	"..kkk.kkk.kkk..",
	".kkkkkkkkkkkkk.",
	"kkkkkkkkkkkkkkk",
	"kkkkkkkkkkkkkkk",
	"kkkkkkkkkkkkkkk",
	"kkkkkkkkkkkkkkk",
	".kkkkkkkkkkkkk.",
	".kk..kk..kk..k.",
	".k...k...k...k.",
	"kk..kk..kk..kk.",
};
const Sprite SPR_CRAWLER_A = { 15, 11, CRAWLER_A_ROWS };

static const char *const CRAWLER_B_ROWS[11] = {
	"...k...k...k...",
	"..kkk.kkk.kkk..",
	".kkkkkkkkkkkkk.",
	"kkkkkkkkkkkkkkk",
	"kkkkkkkkkkkkkkk",
	"kkkkkkkkkkkkkkk",
	"kkkkkkkkkkkkkkk",
	".kkkkkkkkkkkkk.",
	"..kk..kk..kk..k",
	"..k...k...k...k",
	".kk..kk..kk..kk",
};
const Sprite SPR_CRAWLER_B = { 15, 11, CRAWLER_B_ROWS };

static const char *const BAT_UP_ROWS[8] = {
	"v...........v",
	"vv....k....vv",
	"vvvv.kkk.vvvv",
	".vvvvkkkvvvv.",
	"..vvvkkkvvv..",
	"....kkkkk....",
	".....k.k.....",
	".............",
};
const Sprite SPR_BAT_UP = { 13, 8, BAT_UP_ROWS };

static const char *const BAT_DOWN_ROWS[8] = {
	".............",
	".....k.k.....",
	"....kkkkk....",
	"..vvvkkkvvv..",
	".vvvvkkkvvvv.",
	"vvvvv.k.vvvvv",
	"vv.........vv",
	"v...........v",
};
const Sprite SPR_BAT_DOWN = { 13, 8, BAT_DOWN_ROWS };

static const char *const GHOST_A_ROWS[15] = {
	"....GGGGGG...",
	"..GGGGGGGGG..",
	".QGGGGGGGGGG.",
	".QGGGGGGGGGG.",
	"QQGGGGGGGGGGG",
	"QQGkkGGGkkGGG",
	"QQGkkGGGkkGGG",
	"QQGkkGGGkkGGG",
	"QQGGGGGGGGGGQ",
	"QQGGGkkkGGGGG",
	"QQQQQQkQQQQQQ",
	"QQQQQQQQQQQQQ",
	"QQ.QQQ.QQQ.QQ",
	"Q...QQ..QQ..Q",
	".............",
};
const Sprite SPR_GHOST_A = { 13, 15, GHOST_A_ROWS };

static const char *const GHOST_B_ROWS[15] = {
	"....GGGGGG...",
	"..GGGGGGGGG..",
	".QGGGGGGGGGG.",
	".QGGGGGGGGGG.",
	"QQGGGGGGGGGGG",
	"QQGkkGGGkkGGG",
	"QQGkkGGGkkGGG",
	"QQGkkGGGkkGGG",
	"QQGGGGGGGGGGQ",
	"QQGGGkkkGGGGG",
	"QQQQQQkQQQQQQ",
	"QQQQQQQQQQQQQ",
	"Q.QQQ.QQQ.QQ.",
	"Q..QQ..QQ..QQ",
	".............",
};
const Sprite SPR_GHOST_B = { 13, 15, GHOST_B_ROWS };

static const char *const OIL_DROP_ROWS[11] = {
	"...o...",
	"...o...",
	"..ooo..",
	"..ooo..",
	".oOooo.",
	".oOooo.",
	"oOooood",
	"oOooood",
	"ooooodd",
	".ooodd.",
	"..ddd..",
};
const Sprite SPR_OIL_DROP = { 7, 11, OIL_DROP_ROWS };
