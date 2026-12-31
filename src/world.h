/* All rooms, things and texts of the world. */
#ifndef WORLD_H
#define WORLD_H

enum { N, E, S, W, U, D };

enum { R_NONE, R_EDGE, R_OAK, R_FAIRY, R_HUT, R_BRIDGE, R_SPIDER, R_DRAGON,
       R_CROSS, R_VILLAGE, R_TAVERN, R_SWAMP, R_WITCH, R_GRAVE, R_SMITH,
       R_STONES, R_CRYPT, R_MINE, R_CAVE, R_TOWER, R_HEART, NROOMS };

/* things: also used as noun numbers */
enum { I_AXE, I_ROPE, I_BELL, I_STAR, I_MOON, I_SUN, I_CAP, I_KEY, I_ALE,
       I_ORE, I_SWORD, I_SHIELD, I_POTION, I_BREAD, I_DIARY, NITEMS };

/* other nouns */
enum { X_SHARD = NITEMS, X_N, X_E, X_S, X_W, X_U, X_D,
       X_FAIRY, X_SPIDER, X_DRAGON, X_KEEPER, X_DIGGER, X_SMITH, X_PEDLAR,
       X_WITCH, X_TROLL, X_KNIGHT, X_KING, X_GOBLIN,
       X_CHEST, X_BED, X_BRIDGE, X_WEB, X_WELL, X_STONES, X_COFFIN, X_GATE,
       X_THORNS, X_MAGIE, X_CAGE, X_SIGN, X_GOLD, X_TREE, X_RING, X_GRAVES,
       X_FOREST, X_WATER, X_CRYSTAL, X_MIST, X_CAULDRON, X_FORGE, X_FIRE,
       X_STATUE, X_ME, X_LUX, X_FLAM, X_SANA, X_ALL, X_NONE };

enum { V_NONE, V_GO, V_LOOK, V_EXAM, V_TAKE, V_DROP, V_INV, V_TALK, V_GIVE,
       V_USE, V_OPEN, V_READ, V_ATTACK, V_CAST, V_BUY, V_EAT, V_DRINK, V_REST,
       V_FLEE, V_STATS, V_MAP, V_HELP, V_SAVE, V_LOAD, V_QUIT, V_FREE, V_SAY,
       V_WAIT, V_ENTER, V_OUT, V_BURN, V_SING, V_LISTEN, V_XYZZY, V_PICS };

/* dir N E S W U D */
static const unsigned char exits[NROOMS][6] = {
    {0,0,0,0,0,0},
    {R_OAK,0,0,0,0,0},
    {R_BRIDGE,R_FAIRY,R_EDGE,R_HUT,0,0},
    {0,R_SPIDER,0,R_OAK,0,0},
    {0,R_OAK,0,0,0,0},
    {R_CROSS,0,R_OAK,0,0,0},
    {0,0,0,R_FAIRY,0,0},
    {0,0,0,R_CAVE,0,0},
    {R_STONES,R_VILLAGE,R_BRIDGE,R_SWAMP,0,0},
    {0,R_SMITH,R_TAVERN,R_CROSS,0,0},
    {R_VILLAGE,0,0,0,0,0},
    {0,R_CROSS,R_GRAVE,R_WITCH,0,0},
    {0,R_SWAMP,0,0,0,0},
    {R_SWAMP,0,0,0,0,R_CRYPT},
    {0,0,0,R_VILLAGE,0,0},
    {R_TOWER,R_MINE,R_CROSS,0,0,0},
    {0,0,0,0,R_GRAVE,0},
    {0,R_CAVE,0,R_STONES,0,0},
    {0,R_DRAGON,0,R_MINE,0,0},
    {0,0,R_STONES,0,R_HEART,0},
    {0,0,0,0,0,R_TOWER}
};


static const unsigned char roomcol[NROOMS] = {
    0, C_GREEN, C_GREEN, C_LGREEN, C_BROWN, C_LBLUE, C_DGREY, C_RED, C_ORANGE,
    C_YELLOW, C_ORANGE, C_GREY, C_PURPLE, C_GREY, C_LRED, C_LGREY, C_GREY,
    C_BROWN, C_CYAN, C_PURPLE, C_WHITE
};




/* start place of each thing. 0 = not in the world yet */
static const unsigned char itemstart[NITEMS] = {
    R_HUT, R_HUT, 0, 0, 0, 0, R_SWAMP, 0, 0, R_CAVE, 0, 0, 0, R_HUT, R_HUT
};

struct word { const char *w; unsigned char id; };



struct seen { unsigned char room, noun; const char *text; };


#define NFOES 6
enum { F_NONE, F_SPIDER, F_TROLL, F_KNIGHT, F_KING, F_GOBLIN };
#include "words.h"

struct foe { const char *name; unsigned char hp, skill, dmg, bonus, noun; };
static const struct foe foes[NFOES] = {
    {"",0,0,0,0,0},
    {N_SPIDER,15,11,5,0,X_SPIDER},
    {N_TROLL,30,14,9,2,X_TROLL},
    {N_KNIGHT,24,14,8,2,X_KNIGHT},
    {N_KING,50,16,10,3,X_KING},
    {N_GOBLIN,7,9,3,0,X_GOBLIN}
};
#endif
