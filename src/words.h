/* English texts and words. The German ones are in words_de.h */
#ifndef WORDS_H
#define WORDS_H

static const char *const roomname[NROOMS] = {
    "", "Edge of the Forest", "Old Oak Path", "Fairy Ring", "Hunter's Hut",
    "Broken Bridge", "Spider Hollow", "Dragon's Hall", "Crossroads",
    "Greywood Village", "The Drunken Griffin", "Black Swamp",
    "Witch's Cottage", "Old Graveyard", "Smithy", "Standing Stones",
    "Crypt", "Mine Gate", "Crystal Cave", "Thorn Tower", "Heart of the Tower"
};


static const char *const roomtext[NROOMS] = {
    "",
    "You stand where the fields end. Tall black trees rise before you. "
    "No bird sings. An old wooden sign leans in the grass. A narrow path "
    "leads north into the dark.",
    "A giant oak grows in the middle of the path. Its leaves are grey, as "
    "if all colour ran out of them. Smoke hangs in the west. Something "
    "glitters in the east.",
    "White mushrooms form a perfect ring. In the middle sits a fairy, no "
    "bigger than your hand. She cries, and her tears are tiny sparks. "
    "Sticky threads hang in the trees to the east.",
    "The hut is cold. Nobody has lived here for weeks. There is a bed, a "
    "heavy chest and a fireplace full of ash.",
    "A deep gorge cuts the path. Far below you hear wild water. The middle "
    "of the bridge is gone, but strong posts stand on both sides.",
    "Webs as thick as ropes cover this dark hollow. Bones crunch under your "
    "boots.",
    "Heat hits your face. The hall is full of gold, and on the gold lies "
    "an old red dragon. One yellow eye is open. It looks at you.",
    "Four roads meet under a crooked signpost. A crow sits on top of it and "
    "watches you.",
    "Small houses with crooked roofs stand around a dry well. People hurry "
    "past and do not look up. A pedlar sells potions from a cart.",
    "Warm light, loud voices, bad music. The innkeeper cleans a mug with a "
    "dirty cloth. In the corner sits an old gravedigger, alone and thirsty.",
    "Black water, dead trees, thick mist. Small blue lights dance in the "
    "distance and want you to follow them.",
    "The cottage stands on four wooden chicken legs. Inside it smells of "
    "herbs and smoke. A witch stirs a big cauldron and does not turn around.",
    "Crooked gravestones stand in wet grass. In the middle a stone stair "
    "leads down to an iron gate.",
    "Sparks fly. A broad dwarf with a burnt beard beats on red iron. The "
    "walls are full of horseshoes, but there is not one weapon.",
    "Nine grey stones stand on a bare hill. The wind hums between them. "
    "Letters are cut into the tallest one. In the north you see a black "
    "tower. In the east a road goes to the old mine.",
    "Your light falls on walls full of bones. A stone coffin stands in the "
    "middle. The air is dead and cold.",
    "Wooden beams hold the gate of an old dwarf mine. Rusty carts lie on "
    "their sides.",
    "Thousands of crystals throw your light back in all colours. Warm air "
    "and a deep, slow breathing come from the east.",
    "The tower has no windows. It drinks the light around it. Beside the "
    "door you see three holes in the wall: a sun, a moon and a star.",
    "A round hall under a black glass roof. In the middle hangs a cage of "
    "glass, and in the cage burns a small golden light. It is Die Magie, "
    "and it is alive."
};


static const char *const itemname[NITEMS] = {
    "a rusty axe", "a long rope", "a silver bell", "the star shard",
    "the moon shard", "the sun shard", "a glowcap mushroom", "an iron key",
    "a mug of ale", "a lump of silver ore", "the silver sword",
    "a knight's shield", "a red potion", "some bread", "a diary"
};


static const char *const itemtext[NITEMS] = {
    "Rusty, but heavy. Good enough for wood and for heads.",
    "Twenty steps of good rope. A bridge builder would love it.",
    "It is so small that only a fairy could ring it.",
    "A splinter of cold white light, shaped like a star.",
    "A pale blue splinter, shaped like a half moon.",
    "A hot golden splinter, shaped like the sun.",
    "It glows green. Witches pay well for it. Better do not eat it.",
    "A big key with a small skull on it.",
    "Strong and dark. It smells like a wet dog.",
    "Raw silver. A smith could make something of it.",
    "The blade shines even in the dark. Shadows fear it.",
    "Old, but strong. It carries the sign of a forgotten king.",
    "It smells of cherries and iron. Drink it when you are hurt.",
    "Hard as stone, but it fills the belly.",
    "The hunter's diary. You could read it."
};


static const struct word verbs[] = {
    {"go",V_GO},{"walk",V_GO},{"run",V_GO},{"climb",V_GO},{"cross",V_GO},
    {"look",V_LOOK},{"l",V_LOOK},
    {"examine",V_EXAM},{"x",V_EXAM},{"search",V_EXAM},{"inspect",V_EXAM},
    {"take",V_TAKE},{"get",V_TAKE},{"pick",V_TAKE},{"grab",V_TAKE},{"steal",V_TAKE},
    {"drop",V_DROP},
    {"inventory",V_INV},{"i",V_INV},{"inv",V_INV},{"bag",V_INV},
    {"talk",V_TALK},{"ask",V_TALK},{"speak",V_TALK},{"greet",V_TALK},{"hello",V_TALK},
    {"give",V_GIVE},{"offer",V_GIVE},{"show",V_GIVE},{"sell",V_GIVE},
    {"use",V_USE},{"put",V_USE},{"insert",V_USE},{"tie",V_USE},{"throw",V_USE},{"ring",V_USE},
    {"open",V_OPEN},{"unlock",V_OPEN},{"push",V_OPEN},{"pull",V_OPEN},
    {"read",V_READ},
    {"attack",V_ATTACK},{"a",V_ATTACK},{"kill",V_ATTACK},{"fight",V_ATTACK},{"hit",V_ATTACK},{"cut",V_ATTACK},
    {"cast",V_CAST},{"lux",V_CAST},{"flam",V_CAST},{"sana",V_CAST},
    {"heal",V_CAST},
    {"buy",V_BUY},{"order",V_BUY},{"eat",V_EAT},{"drink",V_DRINK},
    {"rest",V_REST},{"sleep",V_REST},{"flee",V_FLEE},{"escape",V_FLEE},
    {"stats",V_STATS},{"hero",V_STATS},{"score",V_STATS},
    {"map",V_MAP},{"help",V_HELP},{"h",V_HELP},
    {"save",V_SAVE},{"load",V_LOAD},{"quit",V_QUIT},
    {"free",V_FREE},{"break",V_FREE},{"smash",V_FREE},{"release",V_FREE},
    {"say",V_SAY},{"answer",V_SAY},{"tell",V_SAY},
    {"wait",V_WAIT},{"z",V_WAIT},
    {"enter",V_ENTER},{"in",V_ENTER},{"leave",V_OUT},{"out",V_OUT},{"exit",V_OUT},{"back",V_OUT},
    {"burn",V_BURN},{"light",V_BURN},
    {"sing",V_SING},{"dance",V_SING},{"listen",V_LISTEN},{"xyzzy",V_XYZZY},{"pictures",V_PICS},{"pics",V_PICS},
    {0,0}
};


static const struct word nouns[] = {
    {"axe",I_AXE},{"rope",I_ROPE},{"bell",I_BELL},{"star",I_STAR},{"moon",I_MOON},
    {"sun",I_SUN},{"glowcap",I_CAP},{"mushroom",I_CAP},{"key",I_KEY},{"ale",I_ALE},
    {"beer",I_ALE},{"mug",I_ALE},{"ore",I_ORE},{"silver",I_ORE},{"sword",I_SWORD},
    {"blade",I_SWORD},{"shield",I_SHIELD},{"potion",I_POTION},{"bread",I_BREAD},
    {"diary",I_DIARY},{"book",I_DIARY},{"shard",X_SHARD},
    {"n",X_N},{"north",X_N},{"e",X_E},{"east",X_E},{"s",X_S},{"south",X_S},
    {"w",X_W},{"west",X_W},{"u",X_U},{"up",X_U},{"d",X_D},{"down",X_D},
    {"fairy",X_FAIRY},{"spider",X_SPIDER},{"dragon",X_DRAGON},
    {"innkeeper",X_KEEPER},{"keeper",X_KEEPER},{"gravedigger",X_DIGGER},{"digger",X_DIGGER},
    {"man",X_DIGGER},{"smith",X_SMITH},{"dwarf",X_SMITH},{"pedlar",X_PEDLAR},
    {"cart",X_PEDLAR},{"witch",X_WITCH},{"troll",X_TROLL},{"knight",X_KNIGHT},
    {"skeleton",X_KNIGHT},{"king",X_KING},{"goblin",X_GOBLIN},
    {"chest",X_CHEST},{"bed",X_BED},{"bridge",X_BRIDGE},{"post",X_BRIDGE},
    {"gorge",X_BRIDGE},{"web",X_WEB},{"bones",X_WEB},{"well",X_WELL},{"stone",X_STONES},
    {"letters",X_STONES},{"coffin",X_COFFIN},{"gate",X_GATE},{"door",X_GATE},
    {"hole",X_GATE},{"tower",X_GATE},{"thorn",X_THORNS},{"magie",X_MAGIE},
    {"magic",X_MAGIE},{"golden",X_MAGIE},{"light",X_MAGIE},{"flame",X_MAGIE},{"cage",X_CAGE},{"glass",X_CAGE},
    {"sign",X_SIGN},{"signpost",X_SIGN},{"crow",X_TREE},{"gold",X_GOLD},{"coin",X_GOLD},
    {"oak",X_TREE},{"tree",X_TREE},{"ring",X_RING},{"grave",X_GRAVES},
    {"gravestone",X_GRAVES},{"forest",X_FOREST},{"water",X_WATER},
    {"crystal",X_CRYSTAL},{"mist",X_MIST},{"lights",X_MIST},{"cauldron",X_CAULDRON},
    {"forge",X_FORGE},{"iron",X_FORGE},{"fire",X_FIRE},{"fireplace",X_FIRE},{"ash",X_FIRE},
    {"me",X_ME},{"myself",X_ME},{"lux",X_LUX},{"flam",X_FLAM},{"sana",X_SANA},{"heal",X_SANA},
    {"all",X_ALL},{"everything",X_ALL},
    {0,0}
};


/* what EXAMINE says. Room 0 = everywhere */
static const struct seen scenery[] = {
    {R_EDGE,X_SIGN,"FOREST OF GREYWOOD. Below, in fresh paint: The light is dying. Turn back or help."},
    {0,X_FOREST,"The trees stand close, as if they want to hear you."},
    {R_OAK,X_TREE,"Somebody cut a heart into the bark. Under it: The hunter keeps his rope in the hut."},
    {R_FAIRY,X_FAIRY,"Her wings are grey. She looks to the east and shivers."},
    {R_FAIRY,X_RING,"The mushrooms are cold. This was once a place full of magic."},
    {R_HUT,X_BED,"Dust. The hunter will not come home."},
    {R_HUT,X_FIRE,"Cold ash. Nothing more."},
    {R_BRIDGE,X_WATER,"White water between sharp rocks. Do not jump."},
    {R_DRAGON,X_DRAGON,"Old, huge and bored. It looks clever. It looks hungry, too."},
    {R_DRAGON,X_GOLD,"More gold than ten kings own. The dragon knows every coin."},
    {R_CROSS,X_SIGN,"North: STONES AND TOWER. East: GREYWOOD. West: SWAMP, GO AWAY. South: FOREST."},
    {R_CROSS,X_TREE,"The crow says: Ale! Ale! Everybody wants ale!"},
    {R_VILLAGE,X_PEDLAR,"A sign on the cart says: RED POTION, 4 GOLD."},
    {R_TAVERN,X_KEEPER,"A big man with small eyes. A board says: ALE 3 GOLD. BED FREE FOR HEROES."},
    {R_TAVERN,X_DIGGER,"His hands are full of earth. A big iron key hangs on his belt."},
    {R_SWAMP,X_MIST,"The mist hides the ways south and west. Only a strong light could cut it."},
    {R_SWAMP,X_WATER,"Something looks back at you. You step away."},
    {R_WITCH,X_WITCH,"She is very old or very young. It changes when you blink."},
    {R_WITCH,X_CAULDRON,"Green soup. It lacks something that glows."},
    {R_GRAVE,X_GRAVES,"One stone says: HERE LIES SIR ALDRIC, GUARD OF THE MOON. HE STILL WORKS."},
    {R_SMITH,X_SMITH,"Arms like trees. He looks at your weapon and laughs."},
    {R_SMITH,X_FORGE,"The fire is hot enough to melt silver."},
    {R_STONES,X_STONES,"The letters are very old. You could READ them."},
    {R_MINE,X_TROLL,"Three times your size. It has a big club and a dry, sad mouth."},
    {R_CAVE,X_CRYSTAL,"In each crystal you see yourself, but older."},
    {R_TOWER,X_THORNS,"Black thorns, long as knives. An axe would break on them. Fire would not."},
    {R_HEART,X_CAGE,"Thin glass. One good hit would BREAK it. Or you could TAKE the light."},
    {R_HEART,X_MAGIE,"It looks like a flame and like a child. You could FREE it. Or TAKE it."},
    {R_MINE,X_GATE,"Strong old beams. Above them, in dwarf letters: MIND YOUR HEAD."},
    {R_CRYPT,X_WEB,"Hundreds of bones, sorted by size. Somebody had much time."},
    {R_STONES,X_GATE,"The tower is black and has no windows. You feel cold when you look at it."},
    {R_VILLAGE,X_WATER,"There is no water in the well. Maybe there is something else."},
    {R_TAVERN,X_BED,"The beds are upstairs. You can SLEEP here."},
    {0,X_ME,"A hero, more or less. Type STATS to know more."},
    {0,X_MAGIE,"You feel only a weak spark of it in the air."},
    {0,0,0}
};


static const char *const shortname[NROOMS] = {
    "    ","Edge","Oak ","Ring","Hut ","Brdg","Web ","Drgn","Road","Vill",
    "Inn ","Swmp","Wtch","Grav","Smth","Ston","Cryp","Mine","Cave","Towr","Hart"
};


static const char *const fill[] = {
    "the","a","an","to","at","with","on","in","into","of","from","my","old","red",
    "for","and","under","some","around","about", 0
};


static const char *const dirname[6] = { "north", "east", "south", "west", "up", "down" };


static const char *const heroname[3] = { "Warrior", "Ranger", "Mage" };


#define N_SPIDER "The giant spider"
#define N_TROLL "The troll"
#define N_KNIGHT "The dead knight"
#define N_KING "The Hollow King"
#define N_GOBLIN "The goblin"

#define KEY_YES 'y'
#endif
