/* DIE MAGIE - a text adventure for the Commodore 64 */
#include <stdlib.h>
#include <string.h>
#ifdef HOST
#include <stdio.h>
#endif
#include "ui.h"
#include "world.h"

#define CARRIED 255
#define GONE 254
#define DLUX 1
#define DFLAM 2
#define DSANA 4

static struct {
    char magic[4];
    unsigned char room, prev, hero;
    unsigned char hp, maxhp, mp, maxmp, gold, level, score;
    unsigned char might, wit, heart;
    unsigned char spells, light;
    unsigned char foe, foehp;
    unsigned int turns;
    unsigned char loc[NITEMS];
    unsigned char seen[NROOMS];
    /* story flags */
    unsigned char spider, knight, king, troll;      /* 1 = beaten */
    unsigned char bellback, bridge, crossed, chest, web, well, coffin;
    unsigned char cryptopen, stones, thorns, gate, luck, warned;
} G, T;

static unsigned char over;      /* 1 dead, 2 good end, 3 dark end, 4 quit */
static unsigned char busy;      /* 1 = this turn costs time */
static unsigned char verb, noun, noun2, badword;
static char line[40];

/* ---------- small helpers ---------- */
static void say(const char *s) { ui_print(s); ui_putc('\n'); }
static void colsay(unsigned char c, const char *s)
{ ui_col = c; say(s); ui_col = C_LGREY; }
static void talk(const char *s) { colsay(C_CYAN, s); }
static void good(const char *s) { colsay(C_LGREEN, s); }
static void bad(const char *s) { colsay(C_LRED, s); }

static unsigned char d(unsigned char n)
{ return (unsigned char)(((unsigned int)rand() >> 3) % n) + 1; }

static unsigned char have(unsigned char i) { return G.loc[i] == CARRIED; }
static unsigned char here(unsigned char i)
{ return G.loc[i] == CARRIED || G.loc[i] == G.room; }

static char *app(char *p, const char *s) { while (*s) *p++ = *s++; *p = 0; return p; }
static char *appn(char *p, unsigned char n)
{
    if (n > 99) { *p++ = '0' + n / 100; n %= 100; *p++ = '0' + n / 10; }
    else if (n > 9) *p++ = '0' + n / 10;

    *p++ = '0' + n % 10; *p = 0; return p;
}

static void bar(void)
{
    static char b[44];
    static char *p;
    p = app(b, " "); p = app(p, roomname[G.room]);
    ui_at(0, ui_top, 40, b, roomcol[G.room], 1);
    p = app(b, " Life "); p = appn(p, G.hp); p = app(p, "/"); p = appn(p, G.maxhp);
    p = app(p, "  Magie "); p = appn(p, G.mp); p = app(p, "/"); p = appn(p, G.maxmp);
    p = app(p, "  Gold "); p = appn(p, G.gold);
    p = app(p, "  Lv "); p = appn(p, G.level);
    ui_at(0, ui_top + 1, 40, b, G.hp * 3 < G.maxhp ? C_LRED : C_LGREY, 1);
}

/* roll d20: equal or below the value is a success */
static unsigned char roll;
static unsigned char trial(const char *name, unsigned char val)
{
    static unsigned char ok;
    roll = d(20);
    ok = roll == 1 || (roll != 20 && roll <= val);
    ui_sfx(SFX_DICE);
    ui_col = C_YELLOW;
    ui_print("("); ui_print(name); ui_putc(' '); ui_num(val);
    ui_print(", dice "); ui_num(roll);
    ui_print(ok ? ": success)\n" : ": failed)\n");
    ui_col = C_LGREY;
    return ok;
}

static void hurt(unsigned char n)
{
    if (!n) return;
    ui_sfx(SFX_HURT);
    ui_col = C_LRED;
    ui_print("You lose "); ui_num(n); ui_print(" life.\n");
    ui_col = C_LGREY;
    if (n < G.hp) { G.hp -= n; bar(); return; }
    G.hp = 0;
    bar();
    if (G.bellback && !G.luck) {
        G.luck = 1;
        G.foe = 0;
        G.hp = G.maxhp / 2;
        G.room = R_FAIRY;
        G.prev = R_OAK;
        ui_sfx(SFX_MAGIC);
        say("");
        good("All goes dark. Then you hear a small silver bell...");
        talk("\"You helped me, so I help you,\" says the fairy. \"But I can do it only once.\"");
        say("You wake up in the fairy ring.");
        ui_pic(R_FAIRY);
        bar();
        return;
    }
    over = 1;
}

static void heal(unsigned char n)
{
    if (n > G.maxhp - G.hp) n = G.maxhp - G.hp;
    G.hp += n;
    ui_col = C_LGREEN;
    ui_print("You get "); ui_num(n); ui_print(" life back.\n");
    ui_col = C_LGREY;
}

static void points(unsigned char n)
{
    G.score += n;
    ui_sfx(SFX_GOOD);
    ui_col = C_LGREEN;
    ui_print("+"); ui_num(n); ui_print(" fame\n");
    while (G.level < 5 && G.score >= G.level * 20) {
        ++G.level;
        G.maxhp += 4; G.hp += 4;
        G.maxmp += 2; G.mp += 2;
        ++G.might; ++G.heart;
        ui_print("You are now level "); ui_num(G.level);
        ui_print("! You feel stronger.\n");
    }
    ui_col = C_LGREY;
    bar();
}

/* ---------- rooms ---------- */

static void startfight(unsigned char f)
{
    G.foe = f;
    G.foehp = foes[f].hp;
}

static void look(void)
{
    static unsigned char i, n;
    ui_pic(G.room);
    bar();
    say(roomtext[G.room]);
    switch (G.room) {
    case R_FAIRY: if (G.bellback) say("She smiles now. Her bell rings softly."); break;
    case R_HUT: say(G.chest ? "The chest is open and empty." : "The chest is shut."); break;
    case R_BRIDGE: if (G.bridge) say("Your rope hangs across the gap."); break;
    case R_SPIDER: if (G.spider) say("The dead spider lies on its back."); break;
    case R_GRAVE: say(G.cryptopen ? "The iron gate is open." : "The iron gate is locked."); break;
    case R_CRYPT: say(G.coffin ? "The coffin is open." : "The coffin is closed."); break;
    case R_MINE: say(G.troll ? "The way into the mine is free."
                             : "A huge troll sits in front of the gate and lets nobody in."); break;
    case R_TOWER:
        if (!G.thorns) say("Black thorns cover the door.");
        else say(G.gate ? "The door is open. A stair goes up."
                        : "The thorns are burnt. The door is shut."); break;
    }
    ui_col = C_WHITE;
    n = 0;
    for (i = 0; i < NITEMS; ++i) if (G.loc[i] == G.room) {
        ui_print(n ? ", " : "You see: ");
        ui_print(itemname[i]);
        n = 1;
    }
    if (n) say(".");
    ui_col = C_LBLUE;
    n = 0;
    for (i = 0; i < 6; ++i) if (exits[G.room][i]) {
        ui_print(n ? ", " : "Ways: ");
        ui_print(dirname[i]);
        n = 1;
    }
    say(".");
    ui_col = C_LGREY;
    if (G.foe) {
        ui_col = C_LRED;
        ui_print(foes[G.foe].name); say(" wants to kill you!");
        ui_col = C_LGREY;
    }
}

static void arrive(unsigned char to)
{
    G.prev = G.room;
    G.room = to;
    G.foe = 0;
    ui_sfx(SFX_STEP);
    ui_col = roomcol[to] == C_DGREY ? C_GREY : roomcol[to];
    ui_print("-- "); ui_print(roomname[to]); say(" --");
    ui_col = C_LGREY;
    if (to == R_SPIDER && !G.spider) startfight(F_SPIDER);
    if (to == R_CRYPT && !G.knight) startfight(F_KNIGHT);
    if (to == R_HEART && !G.king) startfight(F_KING);
    /* a goblin, now and then */
    if ((to == R_OAK || to == R_BRIDGE || to == R_CROSS || to == R_STONES)
        && G.seen[to] && d(100) <= 9) startfight(F_GOBLIN);
    look();
    if (!G.seen[to]) {
        G.seen[to] = 1;
        if (to == R_SPIDER) say("A spider, big as a horse, drops from above!");
        if (to == R_CRYPT) talk("Bones click. A dead knight stands up. \"Nobody... takes... the moon.\"");
        if (to == R_HEART) {
            talk("A tall shadow with a crown steps out of the wall. \"I was a king without magic,\" it says. \"They laughed. Now I have all of it. And I am still empty.\"");
            say("The Hollow King lifts his hand.");
        }
        if (to == R_DRAGON) {
            talk("\"A guest,\" says the dragon. \"Or a meal. TALK to me and we will see.\"");
        }
        if (to == R_CROSS)
            say("You are out of the forest. The air smells of smoke and beer from the east.");
    } else if (G.foe == F_GOBLIN)
        say("A goblin jumps out of the bushes. \"Gold! Give!\"");
}

static void foehits(void);

static void flee(void)
{
    if (!G.foe) { say("There is nothing to run from."); return; }
    if (trial("Wit", G.wit + 3)) {
        say("You run!");
        arrive(G.prev);
        busy = 0;
    } else {
        say("You stumble. The way is blocked!");
        busy = 1;
    }
}

static void go(unsigned char dir)
{
    static unsigned char to;
    if (G.foe) { flee(); return; }
    /* friendly: north into the tower is up */
    if (G.room == R_TOWER && dir == N) dir = U;
    to = exits[G.room][dir];
    if (!to) { say("You cannot go that way."); return; }
    if (G.room == R_BRIDGE && dir == N) {
        if (!G.bridge) {
            say("The gap is too wide to jump. You need something to hold on to.");
            return;
        }
        if (!G.crossed) {
            G.crossed = 1;
            say("You climb along the rope, hand by hand.");
            if (trial("Wit", G.wit)) say("Easy!");
            else {
                say("Your hand slips! You hit the rocks, but you hold on.");
                hurt(G.hp > 2 ? 2 : 0);
            }
        }
    }
    if (G.room == R_SWAMP && (dir == S || dir == W) && !G.light) {
        say("The mist swallows you. You follow the blue lights and fall into cold water. At last you crawl back to where you began.");
        hurt(G.hp > 2 ? 2 : 0);
        say("You need a real light here.");
        return;
    }
    if (G.room == R_GRAVE && dir == D) {
        if (!G.cryptopen) { say("The iron gate is locked."); return; }
        if (!G.light) { say("It is black as ink down there. You need a light."); return; }
    }
    if (G.room == R_MINE && dir == E) {
        if (!G.troll) {
            talk("The troll lifts its club. \"No. Troll thirsty. Troll angry. Go!\"");
            return;
        }
        if (!G.light) { say("After three steps you see nothing. You need a light."); return; }
    }
    if (G.room == R_TOWER && dir == U && !G.gate) {
        say(G.thorns ? "The door is shut. The three holes beside it are empty."
                     : "The thorns move and point at you. No way through.");
        return;
    }
    arrive(to);
}

/* ---------- fight ---------- */
static void foedead(void)
{
    static unsigned char f, g;
    f = G.foe;
    G.foe = 0;
    ui_col = C_LGREEN;
    ui_print(foes[f].name); say(" falls!");
    ui_col = C_LGREY;
    switch (f) {
    case F_SPIDER:
        G.spider = 1;
        G.loc[I_BELL] = R_SPIDER;
        say("Something silver rolls out of its nest: a tiny bell. More things hang in the webs.");
        points(5);
        break;
    case F_KNIGHT:
        G.knight = 1;
        talk("\"Thank you,\" say the bones. \"Now I can sleep. Take it. Use it well.\"");
        points(5);
        break;
    case F_TROLL:
        G.troll = 1;
        say("The ground shakes. The way into the mine is free.");
        points(5);
        break;
    case F_KING:
        G.king = 1;
        say("The crown hits the floor. There is nobody under it. There never was.");
        say("It is silent. Only the light in the cage flickers. Will you FREE it? Or TAKE it?");
        points(10);
        break;
    case F_GOBLIN:
        g = d(4) + 1;
        G.gold += g;
        ui_print("You find "); ui_num(g); ui_print(" gold in its pocket.\n");
        break;
    }
}

static void foehits(void)
{
    static const struct foe *f;
    static unsigned char n;
    f = &foes[G.foe];
    ui_print(f->name); ui_print(" attacks: ");
    if (d(20) > f->skill) { say("it misses."); return; }
    if (d(20) <= G.wit / 2) { say("you jump aside!"); return; }
    say("it hits!");
    n = d(f->dmg) + f->bonus;
    if (have(I_SHIELD) && n > 1) { --n; if (n > 1) --n; }
    hurt(n);
}

static void damage(unsigned char n)
{
    ui_sfx(SFX_HIT);
    if (n >= G.foehp) { foedead(); return; }
    G.foehp -= n;
    ui_col = C_WHITE;
    ui_print("You hit for "); ui_num(n); ui_print(". ");
    ui_print(foes[G.foe].name); ui_print(" has "); ui_num(G.foehp);
    ui_print(" life left.\n");
    ui_col = C_LGREY;
}

static void attack(void)
{
    static unsigned char n;
    if (!G.foe) {
        if (G.room == R_TOWER && noun == X_THORNS && !G.thorns) {
            say("The thorns bite back. Try fire."); return;
        }
        if (G.room == R_HEART && (noun == X_CAGE || noun == X_MAGIE)) { verb = V_FREE; return; }
        if (noun == X_TROLL && G.room == R_MINE) {
            if (G.troll) { say("Leave it alone. The way is free."); return; }
            say("You draw your weapon. The troll grins.");
            startfight(F_TROLL);
        } else if (noun == X_DRAGON && G.room == R_DRAGON) {
            talk("\"How cute,\" says the dragon, and it sneezes fire.");
            hurt(6);
            return;
        } else if (noun >= X_FAIRY && noun <= X_WITCH) {
            say("You are a hero, not a murderer."); return;
        } else { say("There is nothing to fight here."); return; }
    }
    busy = 1;
    if (G.foe == F_KING && !have(I_SWORD)) {
        say("Your weapon goes through him like smoke. You need silver or magic!");
        return;
    }
    if (!trial("Might", G.might + 1)) {
        say(roll == 20 ? "You almost hit your own foot!" : "You miss.");
        return;
    }
    if (have(I_SWORD)) n = d(6) + 4;
    else if (have(I_AXE)) n = d(6) + 1;
    else n = d(3);
    if (roll == 1) { good("A master hit!"); n += n; }
    damage(n);
}

/* ---------- magic ---------- */
static void cast(unsigned char s)
{
    static unsigned char cost, bit;
    if (s == X_NONE) {
        if (!G.spells) { say("You do not know any magic words yet."); return; }
        ui_print("Your magic words:");
        if (G.spells & DLUX) ui_print(" LUX (light, 1)");
        if (G.spells & DFLAM) ui_print(" FLAM (fire, 3)");
        if (G.spells & DSANA) ui_print(" SANA (heal, 3)");
        say(".");
        return;
    }
    if (s == X_LUX) { bit = DLUX; cost = 1; }
    else if (s == X_FLAM) { bit = DFLAM; cost = 3; }
    else if (s == X_SANA) { bit = DSANA; cost = 3; }
    else { say("That is not a magic word."); return; }
    if (!(G.spells & bit)) { say("You say it, but nothing happens. Somebody must teach you."); return; }
    if (s == X_LUX && G.light) { say("Your light already follows you."); return; }
    if (s == X_FLAM && !G.foe && !(G.room == R_TOWER && !G.thorns)) {
        if (G.room == R_DRAGON) { talk("\"That is my trick,\" says the dragon."); return; }
        say("Better do not burn things here."); return;
    }
    if (s == X_SANA && G.hp == G.maxhp) { say("You are not hurt."); return; }
    if (G.mp < cost) { say("You have not enough Magie in you. REST a while."); return; }
    G.mp -= cost;
    busy = 1;
    ui_sfx(SFX_MAGIC);
    if (s == X_LUX) {
        G.light = 1;
        good("\"LUX!\" A small ball of light jumps out of your hand. It will follow you.");
    } else if (s == X_SANA) {
        good("\"SANA!\" Warmth runs through you.");
        heal(d(6) + G.heart / 2);
    } else if (G.foe) {
        ui_col = C_ORANGE; say("\"FLAM!\" Fire shoots from your fingers."); ui_col = C_LGREY;
        if (trial("Heart", G.heart + 4)) damage(d(6) + 2 + G.heart / 3);
        else say("The fire flies past and dies.");
    } else {
        G.thorns = 1;
        ui_col = C_ORANGE;
        say("\"FLAM!\" The thorns scream and burn to ash. Behind them you see a door of black iron.");
        ui_col = C_LGREY;
        points(5);
    }
    bar();
}

/* ---------- people ---------- */
static unsigned char who(void)
{
    switch (G.room) {
    case R_FAIRY: return X_FAIRY;
    case R_DRAGON: return X_DRAGON;
    case R_VILLAGE: return X_PEDLAR;
    case R_TAVERN: return X_KEEPER;
    case R_WITCH: return X_WITCH;
    case R_SMITH: return X_SMITH;
    case R_MINE: return G.troll ? X_NONE : X_TROLL;
    }
    return X_NONE;
}

static void dotalk(void)
{
    static unsigned char p;
    if (G.foe) { talk("There is no answer. Only teeth."); return; }
    p = who();
    if (G.room == R_TAVERN && (noun == X_DIGGER || noun2 == X_DIGGER)) p = X_DIGGER;
    else if (noun >= X_FAIRY && noun <= X_GOBLIN && noun != p) { say("You see nobody like that here."); return; }
    switch (p) {
    case X_FAIRY:
        talk(G.bellback ? "\"Find the three shards: sun, moon and star. They open the Thorn Tower, far in the north. Die Magie is locked in there!\""
             : "\"The spider in the east took my silver bell! Without it I cannot do magic. Bring it back, and I will teach you a word of light.\"");
        break;
    case X_PEDLAR:
        talk("\"Potions! Red potions! 4 gold and you live a little longer! And look into the old well. People threw coins into it when there still was magic.\"");
        break;
    case X_KEEPER:
        talk("\"Ale is 3 gold. Heroes SLEEP for free, they die so soon. The old gravedigger there knows the crypt. And they say the troll at the mine drinks like a hole.\"");
        break;
    case X_DIGGER:
        talk(G.loc[I_KEY] ? "\"The moon lies in the crypt. Sir Aldric guards it. He is dead, but he is good at it.\""
             : "\"The key to the crypt? Yes, I have it. But my throat is so dry... Bring me an ale and we can talk.\"");
        break;
    case X_WITCH:
        talk(G.spells & DFLAM ? "\"Fire opens the thorns. Three shards open the door. What opens the king, hm? Silver, my dear. Silver.\""
             : "\"My soup needs a glowcap. It grows in the swamp. GIVE me one, and I give you fire.\"");
        break;
    case X_SMITH:
        talk(have(I_SWORD) || G.loc[I_SWORD] ? "\"Best blade I ever made. Bring it back with a story!\""
             : "\"The Hollow King's men took all my weapons. Iron does not hurt him anyway. Silver does! Bring me silver ore from the crystal cave, and I make you a sword.\"");
        break;
    case X_TROLL:
        talk("\"Troll guard gate. Troll thirsty. No ale, no go.\"");
        break;
    case X_DRAGON:
        if (G.loc[I_SUN]) { talk("\"You have your shard. Go, before I get hungry.\""); break; }
        G.warned = 1;
        talk("\"You want the sun shard. Then solve my riddle:");
        talk("Kings hunt me, but no chain can hold me long. The well gave me for free, the witch sells me by the word. I am dying in a tower, and the world goes grey. SAY my name!\"");
        break;
    default:
        say("You talk to yourself. It helps a little.");
    }
}

static void saymagie(void)
{
    if (G.room == R_DRAGON && !G.loc[I_SUN]) {
        if (noun == X_MAGIE) {
            talk("The dragon closes its eyes. \"Magie. Yes. I can still smell it. Take the shard, little one, and bring it back to us.\"");
            G.loc[I_SUN] = CARRIED;
            good("You get the sun shard!");
            points(10);
        } else {
            talk("\"Wrong,\" says the dragon, and it coughs a small flame at you.");
            hurt(3);
        }
        return;
    }
    if (noun == X_LUX || noun == X_FLAM || noun == X_SANA) { cast(noun); return; }
    say("You say it out loud. The world does not answer.");
}

static void give(void)
{
    static unsigned char p;
    if (noun >= NITEMS && noun != X_GOLD) {
        if (noun2 < NITEMS) { p = noun; noun = noun2; noun2 = p; }
        else { say("Give what?"); return; }
    }
    if (noun == X_GOLD) { say("They want to trade, not to beg. Try BUY."); return; }
    if (!have(noun)) { say("You do not have that."); return; }
    p = who();
    if (noun2 == X_DIGGER && G.room == R_TAVERN) p = X_DIGGER;
    if (G.room == R_TAVERN && noun == I_ALE && noun2 != X_KEEPER) p = X_DIGGER;
    if (G.foe == F_TROLL) { say("Too late for gifts!"); return; }
    if (p == X_NONE || G.foe) { say("Nobody here wants it."); return; }
    if (p == X_FAIRY && noun == I_BELL) {
        G.loc[I_BELL] = GONE;
        G.bellback = 1;
        G.spells |= DLUX;
        talk("The fairy rings the bell, and for a moment the wood is green again. \"Thank you! Now hear my word: LUX. CAST it when the dark is too deep.\"");
        good("You learn the magic word LUX!");
        points(10);
    } else if (p == X_WITCH && noun == I_CAP) {
        G.loc[I_CAP] = GONE;
        G.spells |= DFLAM;
        talk("\"Mmm. Fresh.\" She drops it into the soup and whispers into your ear. It burns.");
        good("You learn the magic word FLAM!");
        points(10);
    } else if (p == X_DIGGER && noun == I_ALE && !G.loc[I_KEY]) {
        G.loc[I_ALE] = 0;
        G.loc[I_KEY] = CARRIED;
        talk("He drinks it in one go. \"Ahh. Here is the key. And if the dead man stands up: hit him again.\"");
        good("You get the iron key!");
        points(5);
    } else if (p == X_TROLL && noun == I_ALE) {
        G.loc[I_ALE] = 0;
        G.troll = 1;
        talk("\"ALE!\" The troll drinks the ale, eats the mug, falls over and snores.");
        good("The way into the mine is free!");
        points(5);
    } else if (p == X_SMITH && noun == I_ORE) {
        G.loc[I_ORE] = GONE;
        G.loc[I_SWORD] = CARRIED;
        say("The dwarf works for hours. The hammer sings. At last he puts a shining blade into your hands.");
        good("You get the silver sword!");
        points(10);
    } else
        talk("\"No, thank you. Keep it.\"");
}

/* ---------- things ---------- */
static unsigned char visible(unsigned char n)   /* scenery and people */
{
    static const struct seen *s;
    if (n == who() || (G.foe && n == foes[G.foe].noun)) return 1;
    for (s = scenery; s->text; ++s)
        if (s->noun == n && s->room == G.room) return 1;
    return 0;
}

static void examine(void)
{
    static const struct seen *s;
    if (noun == X_NONE) {
        if (badword) say("You see nothing special about that.");
        else look();
        return;
    }
    if (noun < NITEMS && here(noun)) { say(itemtext[noun]); return; }
    if (noun == X_SHARD) { say("Three shards open the tower: sun, moon and star."); return; }
    if (noun >= X_N && noun <= X_D) { say("You have to GO there to see more."); return; }
    if (G.foe && noun == foes[G.foe].noun) {
        ui_print("It has "); ui_num(G.foehp); ui_print(" life left. It looks angry.\n");
        return;
    }
    if (G.room == R_SPIDER && (noun == X_WEB || noun == X_SPIDER) && !G.foe) {
        if (G.web) { say("Only old bones."); return; }
        G.web = 1;
        G.loc[I_STAR] = R_SPIDER;
        G.gold += 3;
        say("You cut through the webs. You find 3 gold. And there, between the bones, something shines like a cold star!");
        good("You found the star shard. TAKE it!");
        bar();
        return;
    }
    if (noun == X_WELL && G.room == R_VILLAGE) {
        if (G.well) { say("Dry and empty."); return; }
        G.well = 1;
        G.gold += 5;
        say("The well is dry, but old wishes lie on the ground. You climb down and take 5 gold. Sorry, wishes.");
        bar();
        return;
    }
    if (noun == X_CHEST && G.room == R_HUT) {
        say(G.chest ? "Empty." : "Heavy oak. The lid is stuck. You could OPEN it by force."); return;
    }
    if (noun == X_BRIDGE && G.room == R_BRIDGE) {
        say(G.bridge ? "The rope holds. You can go north." : "With a long rope, tied to the posts, you could get across."); return;
    }
    if (noun == X_COFFIN && G.room == R_CRYPT) {
        say(G.coffin ? "Empty now." : "A half moon is cut into the lid. You could OPEN it."); return;
    }
    if (noun == X_GATE && G.room == R_GRAVE) {
        say(G.cryptopen ? "It is open. Cold air comes up." : "Locked. A small skull is over the keyhole."); return;
    }
    if (noun == X_GATE && G.room == R_TOWER) {
        if (!G.thorns) say("You cannot reach it. The thorns are in the way.");
        else say(G.gate ? "It is open." : "Three holes: a sun, a moon and a star. Something must go in."); 
        return;
    }
    if (noun == X_FAIRY && G.room == R_FAIRY && G.bellback) { say("Her wings shine like dew."); return; }
    if (noun == X_THORNS && G.thorns) { say("Only ash."); return; }
    if (noun == X_TROLL && G.troll && G.room == R_MINE) { say("It will not stop you any more."); return; }
    for (s = scenery; s->text; ++s)
        if (s->noun == noun && (s->room == G.room || !s->room)) { say(s->text); return; }
    say("You do not see that here.");
}

static void take1(unsigned char i)
{
    G.loc[i] = CARRIED;
    ui_print("You take "); ui_print(itemname[i]); say(".");
    if (i == I_STAR && !(G.web & 2)) { G.web |= 2; points(5); }
}

static void take(void)
{
    static unsigned char i, n;
    if (G.foe && noun != X_GOLD) { say("Not now! You are in a fight!"); return; }
    if (noun == X_SHARD) for (i = I_STAR; i <= I_SUN; ++i) if (G.loc[i] == G.room) noun = i;
    if (noun == X_ALL) {
        n = 0;
        for (i = 0; i < NITEMS; ++i) if (G.loc[i] == G.room) { take1(i); n = 1; }
        if (!n) say("There is nothing to take.");
        return;
    }
    if (noun < NITEMS) {
        if (have(noun)) { say("You already have it."); return; }
        if (G.loc[noun] == G.room) { take1(noun); return; }
        if (noun == I_KEY && G.room == R_TAVERN) { talk("The gravedigger slaps your hand. \"First an ale!\""); return; }
        if ((noun == I_ALE && G.room == R_TAVERN) || (noun == I_POTION && G.room == R_VILLAGE)) { say("You have to BUY it."); return; }
        say("You do not see that here."); return;
    }
    if (noun == X_GOLD && G.room == R_DRAGON) {
        talk("\"One coin?\" says the dragon. \"Really?\" Then all is fire.");
        hurt(8);
        return;
    }
    if (noun == X_GOLD && G.room == R_VILLAGE) { noun = X_WELL; examine(); return; }
    if ((noun == X_MAGIE || noun == X_CAGE) && G.room == R_HEART) { over = 3; return; }
    if (noun == X_FAIRY && G.room == R_FAIRY) { say("She bites your finger."); return; }
    if (noun == X_NONE) { say(badword ? "You cannot take that." : "Take what?"); return; }
    say(visible(noun) ? "Leave it where it is." : "You do not see that here.");
}

static void drop(void)
{
    if (noun >= NITEMS || !have(noun)) { say("You do not have that."); return; }
    G.loc[noun] = G.room;
    say("You put it down.");
}

static void inventory(void)
{
    static unsigned char i, n;
    ui_print("You carry: ");
    n = 0;
    ui_col = C_WHITE;
    for (i = 0; i < NITEMS; ++i) if (have(i)) {
        if (n) ui_print(", ");
        ui_print(itemname[i]);
        n = 1;
    }
    say(n ? "." : "nothing.");
    ui_col = C_LGREY;
    if (G.spells) cast(X_NONE);
}

static void open(void)
{
    if (noun == X_CHEST && G.room == R_HUT) {
        if (G.chest) { say("It is already open."); return; }
        busy = 1;
        if (trial("Might", G.might + (have(I_AXE) ? 5 : 0))) {
            G.chest = 1;
            G.gold += 6;
            say("Crack! The lid flies open. You find 6 gold.");
            if (!G.loc[I_POTION]) {
                G.loc[I_POTION] = R_HUT;
                say("There is a red potion, too.");
            }
            bar();
        } else say(have(I_AXE) ? "It does not move. Try again!" : "It does not move. Try again, or find a tool.");
        return;
    }
    if (noun == X_COFFIN && G.room == R_CRYPT) {
        if (G.foe) { say("The knight stands in your way!"); return; }
        if (G.coffin) { say("It is already open."); return; }
        G.coffin = 1;
        G.loc[I_MOON] = CARRIED;
        G.loc[I_SHIELD] = CARRIED;
        G.gold += 4;
        say("The stone lid slides away. You take a strong shield, 4 gold and a pale splinter of light.");
        good("You get the moon shard!");
        points(5);
        return;
    }
    if (noun == I_KEY) noun = X_GATE;
    if (noun == X_GATE && G.room == R_GRAVE) {
        if (G.cryptopen) { say("It is already open."); return; }
        if (!have(I_KEY)) { say("It is locked. You need the key. Who works with graves?"); return; }
        G.cryptopen = 1;
        say("The key turns with a scream. The gate is open. The stair goes down.");
        return;
    }
    if (noun == X_GATE && G.room == R_TOWER) {
        if (!G.thorns) { say("The thorns are in the way."); return; }
        if (G.gate) { say("It is open. Go up!"); return; }
        if (!have(I_STAR) || !have(I_MOON) || !have(I_SUN)) {
            ui_print("The holes wait for light. You still need:");
            if (!have(I_STAR)) ui_print(" the star.");
            if (!have(I_MOON)) ui_print(" the moon.");
            if (!have(I_SUN)) ui_print(" the sun.");
            say("");
            return;
        }
        G.gate = 1;
        G.loc[I_STAR] = G.loc[I_MOON] = G.loc[I_SUN] = GONE;
        good("Star, moon and sun jump out of your hands into the wall. The tower shakes. The door opens, and a stair leads up.");
        points(5);
        return;
    }
    if (noun == X_CAGE && G.room == R_HEART) { verb = V_FREE; return; }
    say("You cannot open that.");
}

static void drink(void)
{
    if (noun == I_POTION) {
        if (!here(I_POTION)) { say("You have no potion."); return; }
        G.loc[I_POTION] = 0;
        busy = 1;
        ui_print("Cherries and iron. ");
        heal(14);
    } else if (noun == I_ALE) {
        if (!have(I_ALE)) { say("You have no ale."); return; }
        G.loc[I_ALE] = 0;
        busy = 1;
        ui_print("The room turns a little. ");
        heal(2);
    } else if (noun == X_WATER) say("Better not.");
    else say("You cannot drink that.");
    bar();
}

static void eat(void)
{
    if (noun == I_BREAD && here(I_BREAD)) {
        G.loc[I_BREAD] = GONE;
        busy = 1;
        ui_print("Your teeth survive. ");
        heal(6);
        bar();
    } else if (noun == I_CAP && here(I_CAP)) say("It looks at you. You put it away again.");
    else say("You cannot eat that.");
}

static void readit(void)
{
    if (noun == I_DIARY && here(I_DIARY)) {
        say("\"Day 1: The colours are going away. Day 9: The bridge fell. I tie a rope to the posts tomorrow. Day 12: A shadow with a crown walks at night. It has no face. The witch says only silver hurts it. Day 13: Somebody knocks.\"");
        return;
    }
    if ((noun == X_STONES || noun == X_NONE) && G.room == R_STONES) {
        if (G.stones) { say("SANA. The word that heals."); return; }
        G.stones = 1;
        G.spells |= DSANA;
        say("You follow the old letters with your finger. S. A. N. A. The stone gets warm.");
        good("You learn the magic word SANA! It heals you.");
        points(5);
        return;
    }
    if (noun == X_NONE) { say("Read what?"); return; }
    examine();
}

static void use(void)
{
    if (noun >= NITEMS && noun2 < NITEMS) noun = noun2;
    if (noun == X_SHARD || (noun >= I_STAR && noun <= I_SUN)) {
        if (G.room == R_TOWER) { noun = X_GATE; open(); }
        else say("The shards are cold here. They belong to the Thorn Tower.");
        return;
    }
    if (noun >= NITEMS) {
        if (noun == X_CHEST || noun == X_GATE || noun == X_COFFIN) { open(); return; }
        say("How? Try another word."); return;
    }
    if (!have(noun)) { say("You do not have that."); return; }
    switch (noun) {
    case I_ROPE:
        if (G.room == R_BRIDGE) {
            G.bridge = 1;
            G.loc[I_ROPE] = GONE;
            say("You throw the rope over the far post and tie it well. Now you can cross to the north.");
            points(5);
        } else say("There is nothing to tie it to.");
        break;
    case I_KEY: 
        if (G.room == R_GRAVE) { noun = X_GATE; open(); } else say("It fits nothing here.");
        break;
    case I_POTION: case I_ALE:
        if (noun == I_ALE && (G.room == R_MINE || G.room == R_TAVERN)) give();
        else drink();
        break;
    case I_BREAD: eat(); break;
    case I_DIARY: readit(); break;
    case I_AXE: case I_SWORD:
        if (G.room == R_HUT && !G.chest) { noun = X_CHEST; open(); }
        else { noun = noun2 < X_NONE && noun2 >= NITEMS ? noun2 : X_NONE; attack(); }
        break;
    case I_BELL: say("Ping! Far away, a fairy lifts her head."); break;
    case I_CAP: case I_ORE: give(); break;
    default: say("You hold it proudly. That is all.");
    }
}

static void buy(void)
{
    if (G.room == R_TAVERN && (noun == I_ALE || noun == X_NONE)) {
        if (G.loc[I_ALE]) { say(have(I_ALE) ? "One ale at a time." : "You left your ale somewhere. Go and find it."); return; }
        G.loc[I_ALE] = CARRIED;
        if (G.gold < 3)
            talk("\"No money? Then wash the mugs.\" You wash for an hour and get your ale.");
        else { G.gold -= 3; say("You pay 3 gold and get a mug of dark ale."); }
    } else if (G.room == R_VILLAGE && (noun == I_POTION || noun == X_NONE || noun == X_PEDLAR)) {
        if (G.loc[I_POTION]) { talk("\"One potion per hero! You still have one somewhere.\""); return; }
        if (G.gold < 4) { talk("\"4 gold, my friend. I have children. Or cats.\""); return; }
        G.gold -= 4;
        G.loc[I_POTION] = CARRIED;
        say("You pay 4 gold and get a red potion.");
    } else say("Nobody sells that here.");
    bar();
}

static void rest(void)
{
    static unsigned char n;
    if (G.foe) { say("Now? Really?"); return; }
    if (G.room == R_TAVERN) {
        G.hp = G.maxhp;
        G.mp = G.maxmp;
        good("You sleep in a real bed. In your dream a small light calls your name. You wake up fresh.");
        bar();
        return;
    }
    if (G.room == R_DRAGON || G.room == R_CRYPT || G.room == R_HEART || (G.room == R_MINE && !G.troll)) {
        say("You cannot sleep in a place like this."); return;
    }
    say("You sit down and close your eyes for a while.");
    n = G.mp + 3 + d(3);
    G.mp = n > G.maxmp ? G.maxmp : n;
    heal(2 + d(3));
    bar();
    if (G.room != R_HUT && G.room != R_FAIRY && G.room != R_VILLAGE &&
        G.room != R_WITCH && G.room != R_SMITH && d(100) <= 15) {
        startfight(F_GOBLIN);
        bad("Something pulls at your boots. A goblin!");
    }
}

/* ---------- info ---------- */

static void stats(void)
{
    ui_col = C_WHITE;
    ui_print(heroname[G.hero]); ui_print(", level "); ui_num(G.level); ui_putc('\n');
    ui_col = C_LGREY;
    ui_print("Might "); ui_num(G.might);
    ui_print("  Wit "); ui_num(G.wit);
    ui_print("  Heart "); ui_num(G.heart); ui_putc('\n');
    ui_print("Fame "); ui_num(G.score); ui_print(" of 100, turns "); ui_num(G.turns);
    ui_putc('\n');
}

static const unsigned char grid[7][6] = {
    {0,0,R_HEART,0,0,0},
    {0,0,R_TOWER,0,0,0},
    {0,0,R_STONES,R_MINE,R_CAVE,R_DRAGON},
    {R_WITCH,R_SWAMP,R_CROSS,R_VILLAGE,R_SMITH,0},
    {R_CRYPT,R_GRAVE,R_BRIDGE,R_TAVERN,0,0},
    {0,R_HUT,R_OAK,R_FAIRY,R_SPIDER,0},
    {0,0,R_EDGE,0,0,0}
};

#ifdef HOST
#define LINE_V '!'
#define LINE_H '-'
#else
#define LINE_V 0xDD
#define LINE_H 0xC0
#endif

static void map(void)
{
    static unsigned char r, c, a, b;
    ui_clear();
    bar();
    ui_wrap = 0;
    ui_more = 0;
    for (r = 0; r < 7; ++r) {
        ui_print("  ");
        for (c = 0; c < 6; ++c) {
            a = grid[r][c];
            if (!a || !G.seen[a]) ui_print("    ");
            else {
                ui_rev = a == G.room;
                ui_col = ui_rev ? C_WHITE : (roomcol[a] == C_DGREY ? C_GREY : roomcol[a]);
                ui_print(shortname[a]);
                ui_rev = 0;
            }
            b = c < 5 ? grid[r][c + 1] : 0;
            ui_col = C_GREY;
            b = a && b && G.seen[a] && G.seen[b] &&
                (exits[a][E] == b || exits[a][U] == b) ? LINE_H : ' ';
            ui_putc(b);
            ui_putc(b);
        }
        if (r == 6) break;
        ui_putc('\n');
        ui_print("  ");
        for (c = 0; c < 6; ++c) {
            a = grid[r][c];
            b = grid[r + 1][c];
            ui_putc(' ');
            ui_putc(a && b && G.seen[a] && G.seen[b] &&
                    (exits[a][S] == b || exits[a][D] == b) ? LINE_V : ' ');
            ui_print("    ");
        }
        ui_putc('\n');
    }
    ui_wrap = 1;
    ui_more = 1;
#ifndef HOST
    if (ui_top) {              /* small window: wait, or the map scrolls away */
        ui_at(28, 24, 12, "-- key --", C_DGREY, 0);
        ui_key();
        ui_at(28, 24, 12, "", C_DGREY, 0);
    }
#endif
    ui_putc('\n');
    ui_col = C_LGREY;
}

static void help(void)
{
    ui_col = C_WHITE;
    say("Type short commands. Examples:");
    ui_col = C_LGREY;
    say("NORTH or N, E, S, W, UP, DOWN");
    say("LOOK, EXAMINE WELL, TAKE AXE, DROP AXE");
    say("TALK TO WITCH, GIVE ALE TO TROLL");
    say("OPEN CHEST, USE ROPE, READ DIARY");
    say("BUY ALE, DRINK POTION, EAT BREAD");
    say("ATTACK or A, FLEE, REST, SLEEP");
    say("CAST LUX, SAY something");
    say("INVENTORY or I, STATS, MAP");
    say("SAVE, LOAD, QUIT, PICTURES (on/off)");
    ui_col = C_YELLOW;
    say("F1 look, F3 bag, F5 map, F7 help");
    say("Dice: a d20 must be equal to or below your Might, Wit or Heart.");
    ui_col = C_LGREY;
}

static unsigned char load(void)
{
    if (ui_load(&T, sizeof T) && !memcmp(T.magic, "DM1", 4)) {
        memcpy(&G, &T, sizeof G);
        return 1;
    }
    return 0;
}

/* ---------- parser ---------- */
#ifdef DE
/* Schluessel, Schlussel and the real umlaut all become "schlusel".
   tools/german.py does the same with the word list. */
static void plain(char *s)
{
    static char *o;
    static unsigned char c;
    for (o = s; (c = *s) != 0; ++s) {
        if (c == 0xE1) c = 'a';
        else if (c == 0xE2) c = 'o';
        else if (c == 0xE3) c = 'u';
        else if (c == 0xE4) c = 's';
        else if ((c == 'a' || c == 'o' || c == 'u') && s[1] == 'e') ++s;
        else if (c == 's' && s[1] == 's') ++s;
        *o++ = c;
    }
    *o = 0;
}
#endif

static unsigned char match(const struct word *w, const char *s)
{
    static const struct word *p;
    static unsigned char n;
#ifdef DE
    static unsigned char k;
#endif
    for (p = w; p->w; ++p) if (!strcmp(p->w, s)) return p->id;
    n = strlen(s);
#ifdef DE
    for (p = w; p->w; ++p) {               /* steinen -> stein */
        k = strlen(p->w);
        if (k >= 4 && n > k && n <= k + 2 && !strncmp(p->w, s, k)) return p->id;
    }
#endif
    if (n > 3 && s[n - 1] == 's') {        /* stones -> stone */
        for (p = w; p->w; ++p)
            if (strlen(p->w) == n - 1 && !strncmp(p->w, s, n - 1)) return p->id;
    }
    if (n >= 4)                            /* inve -> inventory */
        for (p = w; p->w; ++p) if (!strncmp(p->w, s, n)) return p->id;
    return 255;
}


static void parse(void)
{
    static char *p, *q;
    static unsigned char first, m, i;
    static unsigned char stop, guess;
    verb = V_NONE; noun = noun2 = X_NONE; badword = 0;
    first = 1;
    guess = 0;
#ifdef DE
    plain(line);
#endif
    p = line;
    for (;;) {
        while (*p == ' ') ++p;
        if (!*p) break;
        q = p;
        while (*q && *q != ' ') ++q;
        stop = !*q;
        *q = 0;
        if (first) {
            first = 0;
            m = match(verbs, p);
            if (m != 255) {
                verb = m;
                if (verb == V_CAST) {          /* LUX alone is enough */
                    m = match(nouns, p);
                    if (m >= X_LUX && m <= X_SANA) noun = m;
                }
            } else {
                m = match(nouns, p);
                if (m >= X_N && m <= X_D) { verb = V_GO; noun = m; }
                else if (m == X_MAGIE) { verb = V_SAY; noun = m; }
                else if (m != 255) noun = m;
                guess = 1;
            }
        } else {
            for (i = 0; fill[i]; ++i) if (!strcmp(fill[i], p)) break;
            if (!fill[i]) {
                m = match(nouns, p);
                if (m == 255 && guess && (i = match(verbs, p)) != 255) {
                    verb = i;                  /* verb at the end: AXE TAKE */
                    guess = 0;
                }
                else if (m == 255) badword = 1;
                else if (m >= X_N && m <= X_D && verb != V_GO && verb != V_LOOK) ;
                else if (m == noun) ;
                else if (noun == X_NONE) noun = m;
                else if (noun2 == X_NONE) noun2 = m;
            }
        }
        if (stop) break;
        p = q + 1;
    }
    /* same word for two things */
    if (noun == I_ORE && noun2 == I_BELL) noun = I_BELL;
    if (noun == I_ORE && noun2 == I_SWORD) noun = I_SWORD;
    if (noun == X_FORGE && noun2 != X_NONE) { noun = noun2; noun2 = X_NONE; }
    if (noun == I_STAR || noun == I_MOON || noun == I_SUN) if (noun2 == X_SHARD) noun2 = X_NONE;
    if (noun == I_CAP && G.room == R_FAIRY && !have(I_CAP)) noun = X_RING;
    if (noun == X_THORNS && noun2 == X_GATE) noun2 = X_NONE;
#ifdef DE
    if (noun == I_SHIELD && G.room == R_EDGE && !here(I_SHIELD)) noun = X_SIGN;
#endif
}

static void freeit(void)
{
    if (G.room == R_HEART && (noun == X_NONE || noun == X_CAGE || noun == X_MAGIE)) {
        if (G.foe) { say("The Hollow King stands before the cage!"); return; }
        over = 2;
        return;
    }
    if (noun == X_CHEST) { open(); return; }
    say("That does not work here.");
}

static void enter(void)
{
    static const unsigned char into[NROOMS] = {
        9, N, W, 9, 9, 9, 9, 9, E, S, 9, W, 9, D, 9, 9, 9, E, 9, U, 9 };
    if (G.room == R_VILLAGE && (noun == X_SMITH || noun == X_FORGE)) { go(E); return; }
    if (into[G.room] == 9) say("Go in where? Tell me a direction.");
    else go(into[G.room]);
}

static void leave(void)
{
    static unsigned char i, n, x;
    for (i = n = 0; i < 6; ++i) if (exits[G.room][i]) { ++n; x = i; }
    if (n == 1) go(x);
    else say("Which way? Tell me a direction.");
}

static void act(void)
{
    busy = 0;
    switch (verb) {
    case V_GO:
        if (noun >= X_N && noun <= X_D) go(noun - X_N);
        else if (noun == X_BRIDGE && G.room == R_BRIDGE) go(N);
        else if (noun == X_NONE && !badword) say("Go where? Try NORTH, EAST, SOUTH or WEST.");
        else enter();
        break;
    case V_LOOK: if (noun == X_NONE && !badword) look(); else examine(); break;
    case V_EXAM: examine(); break;
    case V_TAKE: take(); break;
    case V_DROP: drop(); break;
    case V_INV: inventory(); break;
    case V_TALK: dotalk(); break;
    case V_GIVE: give(); break;
    case V_USE: use(); break;
    case V_OPEN: open(); if (verb == V_FREE) freeit(); break;
    case V_READ: readit(); break;
    case V_ATTACK: attack(); if (verb == V_FREE) freeit(); break;
    case V_CAST: cast(noun); break;
    case V_BURN: cast(G.light || G.foe || noun == X_THORNS ? X_FLAM : X_LUX); break;
    case V_BUY: buy(); break;
    case V_EAT: eat(); break;
    case V_DRINK: drink(); break;
    case V_REST: rest(); break;
    case V_FLEE: flee(); break;
    case V_STATS: stats(); break;
    case V_MAP: map(); break;
    case V_HELP: help(); break;
    case V_SAVE:
        if (G.foe) { say("Not in a fight!"); break; }
        say("Saving to disk...");
        ui_flush();
        if (ui_save(&G, sizeof G)) good("Saved."); else bad("The disk does not work.");
        break;
    case V_LOAD:
        say("Loading...");
        ui_flush();
        if (load()) { good("Loaded."); look(); } else bad("No saved game found.");
        break;
    case V_QUIT:
        say("Really quit? (Y/N)");
        if (ui_key() == KEY_YES) over = 4;
        break;
    case V_FREE: freeit(); break;
    case V_PICS:
        ui_setpics(!ui_pics);
        ui_pic(G.room);
        bar();
        say(ui_pics ? "Pictures are on." : "Pictures are off.");
        break;
    case V_SAY: saymagie(); break;
    case V_WAIT: say("Time goes by."); busy = 1; break;
    case V_ENTER: enter(); break;
    case V_OUT: leave(); break;
    case V_SING: say("You do it with passion. Somewhere a dog howls."); break;
    case V_LISTEN: say(G.room == R_CAVE ? "Something very big breathes in the east." : "The world is too quiet."); break;
    case V_XYZZY: say("A hollow voice says: Wrong game."); break;
    default: say("I do not understand that. Type HELP.");
    }
    if (over) return;
    if (busy && G.foe) foehits();
    ++G.turns;
    if (!G.foe && G.turns % 4 == 0 && G.mp < G.maxmp) ++G.mp;
    bar();
}

/* ---------- start and end ---------- */
static void newgame(void)
{
    static const unsigned char tab[3][5] = {   /* might wit heart life magie */
        {14, 9, 9, 26, 5}, {11, 13, 11, 22, 8}, {9, 11, 14, 19, 13} };
    static char k;
    memset(&G, 0, sizeof G);
    memcpy(G.magic, "DM1", 4);
    memcpy(G.loc, itemstart, NITEMS);
    colsay(C_YELLOW, "Who are you?");
    say("");
    say("1  WARRIOR  strong arm, slow head");
    say("2  RANGER   quick and clever");
    say("3  MAGE     weak arm, strong magic");
    say("");
    ui_print("Press 1, 2 or 3.\n");
    do k = ui_key(); while (k < '1' || k > '3');
    ui_seed();
    G.hero = k - '1';
    G.might = tab[G.hero][0];
    G.wit = tab[G.hero][1];
    G.heart = tab[G.hero][2];
    G.hp = G.maxhp = tab[G.hero][3];
    G.mp = G.maxmp = tab[G.hero][4];
    G.level = 1;
    G.room = G.prev = R_EDGE;
    G.seen[R_EDGE] = 1;
    ui_clear();
    say("Once, magic was in all things: in water, in bread, in songs. The people called it Die Magie, and it was alive.");
    say("");
    say("Then the wells went dry. The colours went grey. Children forgot how to laugh.");
    say("");
    say("Something took Die Magie away. The old people point to the north, to the forest. Nobody dares to go.");
    say("");
    say("Nobody but you.");
    say("");
    colsay(C_YELLOW, "(Type HELP to see the commands.)");
    colsay(C_DGREY, "-- key --");
    ui_key();
    ui_clear();
}

static void theend(void)
{
    say("");
    if (over == 1) {
        ui_sfx(SFX_DEATH);
        bad("You fall. The world goes grey, then dark.");
        say("Your story ends here. But stories can be told again.");
    } else if (over == 2) {
        ui_sfx(SFX_MAGIC);
        ui_clear();
        ui_pic(PIC_GOOD);
        good("You hit the glass. It breaks like thin ice.");
        say("");
        say("The light jumps out, runs once around your head, laughs, and shoots through the roof. The black glass falls like rain.");
        say("");
        say("Below you the forest turns green. The well fills with water. A fairy rings a bell, a dragon opens both eyes, a troll dreams of ale.");
        say("");
        say("Die Magie is free. It belongs to nobody. So it belongs to everybody.");
        say("");
        colsay(C_YELLOW, "YOU HAVE WON. THE GOOD END.");
    } else if (over == 3) {
        ui_sfx(SFX_DEATH);
        ui_clear();
        ui_pic(PIC_DARK);
        bad("You open your hands and take the light into yourself.");
        say("");
        say("It is warm. It is endless. You can do everything now.");
        say("");
        say("Outside, the last colour leaves the world. The crown on the floor fits you well.");
        say("");
        say("Many years later a young hero climbs the stair with a silver sword. You try to remember your name.");
        say("");
        colsay(C_PURPLE, "THE DARK END. YOU ARE THE HOLLOW KING.");
    }
    if (over != 4) { say(""); stats(); }
    say("");
    colsay(C_YELLOW, "Press RETURN.");
    while (ui_key() != '\n') {
#ifdef HOST
        break;
#endif
    }
}

int main(void)
{
    ui_init();
    for (;;) {
        ui_seed();
        ui_title();
        over = 0;
        ui_seed();
        if (ui_titlekey() == 'l') {
            say("Loading...");
            ui_flush();
            if (!load()) {
                bad("No saved game found. A new story begins.");
                say("");
                newgame();
            }
        } else newgame();
        look();
        while (!over) {
            ui_col = C_WHITE;
#ifdef HOST
            printf("\n[st] %d %d %d %d %d %d %d %d %d %d\n", G.room, G.hp, G.maxhp,
                   G.mp, G.maxmp, G.gold, G.spells, G.foe, G.score, G.loc[I_POTION]);
#endif
            ui_print("\n> ");
            ui_input(line, 36);
            ui_col = C_LGREY;
            parse();
            if (line[0]) act();
        }
        theend();
    }
    return 0;
}
