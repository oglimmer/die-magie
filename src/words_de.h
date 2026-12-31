/* German texts and words. tools/german.py changes the umlauts for the C64. */
#ifndef WORDS_H
#define WORDS_H

static const char *const roomname[NROOMS] = {
    "", "Am Waldrand", "Alter Eichenpfad", "Feenring", "Jägerhütte",
    "Zerbrochene Brücke", "Spinnenmulde", "Halle des Drachen", "Wegkreuzung",
    "Dorf Grauwald", "Zum Betrunkenen Greif", "Schwarzer Sumpf",
    "Hexenhaus", "Alter Friedhof", "Schmiede", "Steinkreis",
    "Gruft", "Minentor", "Kristallhöhle", "Dornenturm", "Herz des Turms"
};

static const char *const roomtext[NROOMS] = {
    "",
    "Du stehst dort, wo die Felder enden. Hohe schwarze Bäume ragen vor dir "
    "auf. Kein Vogel singt. Ein altes Holzschild lehnt im Gras. Ein schmaler "
    "Pfad führt nach Norden ins Dunkel.",
    "Mitten auf dem Pfad wächst eine riesige Eiche. Ihre Blätter sind grau, "
    "als wäre alle Farbe aus ihnen gelaufen. Im Westen hängt Rauch. Im Osten "
    "glitzert etwas.",
    "Weiße Pilze bilden einen Kreis. In der Mitte sitzt eine Fee, nicht "
    "größer als deine Hand. Sie weint, und ihre Tränen sind winzige Funken. "
    "Im Osten hängen klebrige Fäden in den Bäumen.",
    "Die Hütte ist kalt. Hier wohnt seit Wochen niemand mehr. Du siehst ein "
    "Bett, eine schwere Truhe und einen Kamin voller Asche.",
    "Eine tiefe Schlucht teilt den Pfad. Weit unten rauscht wildes Wasser. "
    "Die Mitte der Brücke fehlt, aber auf beiden Seiten stehen starke Pfosten.",
    "Netze, dick wie Seile, bedecken diese dunkle Mulde. Knochen knirschen "
    "unter deinen Stiefeln.",
    "Hitze schlägt dir entgegen. Die Halle ist voller Gold, und auf dem Gold "
    "liegt ein alter roter Drache. Ein gelbes Auge ist offen. Es sieht dich an.",
    "Vier Wege treffen sich unter einem schiefen Wegweiser. Eine Krähe sitzt "
    "darauf und beobachtet dich.",
    "Kleine Häuser mit schiefen Dächern stehen um einen trockenen Brunnen. "
    "Die Leute eilen vorbei und sehen nicht auf. Ein Händler verkauft Tränke "
    "von einem Karren.",
    "Warmes Licht, laute Stimmen, schlechte Musik. Der Wirt putzt einen Krug "
    "mit einem schmutzigen Tuch. In der Ecke sitzt ein alter Totengräber, "
    "allein und durstig.",
    "Schwarzes Wasser, tote Bäume, dichter Nebel. In der Ferne tanzen kleine "
    "blaue Lichter und wollen, dass du ihnen folgst.",
    "Das Haus steht auf vier hölzernen Hühnerbeinen. Drinnen riecht es nach "
    "Kräutern und Rauch. Eine Hexe rührt in einem großen Kessel und dreht "
    "sich nicht um.",
    "Schiefe Grabsteine stehen im nassen Gras. In der Mitte führt eine "
    "Steintreppe hinab zu einem Eisentor.",
    "Funken fliegen. Ein breiter Zwerg mit verbranntem Bart schlägt auf rotes "
    "Eisen. An den Wänden hängen Hufeisen, aber keine einzige Waffe.",
    "Neun graue Steine stehen auf einem kahlen Hügel. Der Wind summt zwischen "
    "ihnen. In den größten sind Zeichen gemeißelt. Im Norden siehst du einen "
    "schwarzen Turm. Im Osten führt ein Weg zur alten Mine.",
    "Dein Licht fällt auf Wände voller Knochen. In der Mitte steht ein "
    "Steinsarg. Die Luft ist tot und kalt.",
    "Holzbalken stützen das Tor einer alten Zwergenmine. Rostige Loren liegen "
    "auf der Seite.",
    "Tausende Kristalle werfen dein Licht in allen Farben zurück. Aus dem "
    "Osten kommen warme Luft und ein tiefes, langsames Atmen.",
    "Der Turm hat keine Fenster. Er trinkt das Licht um sich herum. Neben der "
    "Tür siehst du drei Löcher in der Wand: Sonne, Mond und Stern.",
    "Eine runde Halle unter einem Dach aus schwarzem Glas. In der Mitte hängt "
    "ein Käfig aus Glas, und darin brennt ein kleines goldenes Licht. Es ist "
    "Die Magie, und sie lebt."
};

/* accusative: "Du nimmst ..." */
static const char *const itemname[NITEMS] = {
    "eine rostige Axt", "ein langes Seil", "ein Silberglöckchen",
    "den Sternsplitter", "den Mondsplitter", "den Sonnensplitter",
    "einen Leuchtpilz", "einen Eisenschlüssel", "einen Krug Bier",
    "einen Klumpen Silbererz", "das Silberschwert", "einen Ritterschild",
    "einen roten Trank", "etwas Brot", "ein Tagebuch"
};

static const char *const itemtext[NITEMS] = {
    "Rostig, aber schwer. Gut genug für Holz und für Köpfe.",
    "Zwanzig Schritte gutes Seil. Ein Brückenbauer hätte seine Freude daran.",
    "Es ist so klein, dass nur eine Fee es läuten kann.",
    "Ein Splitter aus kaltem weißem Licht, geformt wie ein Stern.",
    "Ein blassblauer Splitter, geformt wie ein Halbmond.",
    "Ein heißer goldener Splitter, geformt wie die Sonne.",
    "Er leuchtet grün. Hexen zahlen gut dafür. Iss ihn lieber nicht.",
    "Ein großer Schlüssel mit einem kleinen Totenkopf.",
    "Stark und dunkel. Es riecht nach nassem Hund.",
    "Rohes Silber. Ein Schmied könnte etwas daraus machen.",
    "Die Klinge leuchtet sogar im Dunkeln. Schatten fürchten sie.",
    "Alt, aber fest. Er trägt das Zeichen eines vergessenen Königs.",
    "Er riecht nach Kirschen und Eisen. Trink ihn, wenn du verletzt bist.",
    "Hart wie Stein, aber es füllt den Bauch.",
    "Das Tagebuch des Jägers. Du könntest es lesen."
};

static const struct word verbs[] = {
    {"gehe",V_GO},{"geh",V_GO},{"gehen",V_GO},{"laufe",V_GO},{"lauf",V_GO},{"klettere",V_GO},{"kletter",V_GO},{"überquere",V_GO},{"steige",V_GO},{"steig",V_GO},{"go",V_GO},
    {"schau",V_LOOK},{"schaue",V_LOOK},{"sieh",V_LOOK},{"siehe",V_LOOK},{"look",V_LOOK},{"l",V_LOOK},{"umsehen",V_LOOK},
    {"untersuche",V_EXAM},{"unters",V_EXAM},{"x",V_EXAM},{"durchsuche",V_EXAM},{"suche",V_EXAM},{"such",V_EXAM},{"betrachte",V_EXAM},{"ansehen",V_EXAM},
    {"nimm",V_TAKE},{"nehme",V_TAKE},{"nehmen",V_TAKE},{"hole",V_TAKE},{"hol",V_TAKE},{"hebe",V_TAKE},{"heb",V_TAKE},{"stiehl",V_TAKE},{"klaue",V_TAKE},{"pflücke",V_TAKE},{"sammle",V_TAKE},
    {"lege",V_DROP},{"leg",V_DROP},{"ablegen",V_DROP},
    {"inventar",V_INV},{"i",V_INV},{"inv",V_INV},{"tasche",V_INV},
    {"rede",V_TALK},{"red",V_TALK},{"sprich",V_TALK},{"spreche",V_TALK},{"frage",V_TALK},{"frag",V_TALK},{"grüße",V_TALK},{"hallo",V_TALK},
    {"gib",V_GIVE},{"gebe",V_GIVE},{"geben",V_GIVE},{"schenke",V_GIVE},{"zeige",V_GIVE},{"zeig",V_GIVE},{"biete",V_GIVE},{"verkaufe",V_GIVE},
    {"benutze",V_USE},{"benutz",V_USE},{"nutze",V_USE},{"verwende",V_USE},{"stecke",V_USE},{"steck",V_USE},{"setze",V_USE},{"binde",V_USE},{"bind",V_USE},{"knote",V_USE},{"befestige",V_USE},{"wirf",V_USE},{"läute",V_USE},
    {"öffne",V_OPEN},{"mach",V_OPEN},{"mache",V_OPEN},{"schließe",V_OPEN},{"schieb",V_OPEN},{"schiebe",V_OPEN},{"drücke",V_OPEN},{"zieh",V_OPEN},{"ziehe",V_OPEN},
    {"lies",V_READ},{"lese",V_READ},{"lesen",V_READ},
    {"kämpfe",V_ATTACK},{"kämpf",V_ATTACK},{"k",V_ATTACK},{"a",V_ATTACK},{"angriff",V_ATTACK},{"greif",V_ATTACK},{"greife",V_ATTACK},{"attacke",V_ATTACK},{"attackiere",V_ATTACK},{"töte",V_ATTACK},{"schlag",V_ATTACK},{"schlage",V_ATTACK},{"schneide",V_ATTACK},{"bekämpfe",V_ATTACK},
    {"zaubere",V_CAST},{"zauber",V_CAST},{"wirke",V_CAST},{"lux",V_CAST},{"flam",V_CAST},{"sana",V_CAST},{"heile",V_CAST},{"heil",V_CAST},
    {"kaufe",V_BUY},{"kauf",V_BUY},{"bestelle",V_BUY},{"bestell",V_BUY},
    {"iss",V_EAT},{"esse",V_EAT},{"essen",V_EAT},{"trink",V_DRINK},{"trinke",V_DRINK},
    {"raste",V_REST},{"rast",V_REST},{"ruhe",V_REST},{"ruh",V_REST},{"schlafe",V_REST},{"schlaf",V_REST},
    {"flieh",V_FLEE},{"fliehe",V_FLEE},{"flüchte",V_FLEE},{"flucht",V_FLEE},{"renn",V_FLEE},{"renne",V_FLEE},
    {"werte",V_STATS},{"held",V_STATS},{"status",V_STATS},{"punkte",V_STATS},
    {"karte",V_MAP},{"map",V_MAP},{"hilfe",V_HELP},{"hilf",V_HELP},{"help",V_HELP},
    {"speichern",V_SAVE},{"speichere",V_SAVE},{"speicher",V_SAVE},{"save",V_SAVE},{"laden",V_LOAD},{"lade",V_LOAD},{"load",V_LOAD},
    {"ende",V_QUIT},{"quit",V_QUIT},{"aufhören",V_QUIT},
    {"befreie",V_FREE},{"befrei",V_FREE},{"zerbrich",V_FREE},{"zerbreche",V_FREE},{"zerschlage",V_FREE},{"zerschlag",V_FREE},{"zerstöre",V_FREE},
    {"sag",V_SAY},{"sage",V_SAY},{"antworte",V_SAY},{"antwort",V_SAY},{"rufe",V_SAY},{"ruf",V_SAY},
    {"warte",V_WAIT},{"wart",V_WAIT},{"z",V_WAIT},
    {"betritt",V_ENTER},{"betrete",V_ENTER},{"rein",V_ENTER},{"hinein",V_ENTER},
    {"raus",V_OUT},{"hinaus",V_OUT},{"verlasse",V_OUT},{"verlass",V_OUT},{"zurück",V_OUT},
    {"verbrenne",V_BURN},{"verbrenn",V_BURN},{"zünde",V_BURN},{"zünd",V_BURN},
    {"singe",V_SING},{"sing",V_SING},{"tanze",V_SING},{"tanz",V_SING},{"lausche",V_LISTEN},{"horche",V_LISTEN},{"höre",V_LISTEN},{"hör",V_LISTEN},
    {"xyzzy",V_XYZZY},{"bilder",V_PICS},{"bild",V_PICS},
    {0,0}
};

static const struct word nouns[] = {
    {"axt",I_AXE},{"beil",I_AXE},{"seil",I_ROPE},{"glöckchen",I_BELL},{"glocke",I_BELL},{"silberglöckchen",I_BELL},{"silberglocke",I_BELL},
    {"stern",I_STAR},{"sternsplitter",I_STAR},{"mond",I_MOON},{"mondsplitter",I_MOON},{"sonne",I_SUN},{"sonnensplitter",I_SUN},
    {"leuchtpilz",I_CAP},{"pilz",I_CAP},{"schlüssel",I_KEY},{"eisenschlüssel",I_KEY},{"bier",I_ALE},{"krug",I_ALE},
    {"silbererz",I_ORE},{"erz",I_ORE},{"silber",I_ORE},{"klumpen",I_ORE},{"schwert",I_SWORD},{"silberschwert",I_SWORD},{"klinge",I_SWORD},
    {"schild",I_SHIELD},{"ritterschild",I_SHIELD},{"trank",I_POTION},{"heiltrank",I_POTION},{"tränke",I_POTION},{"brot",I_BREAD},
    {"tagebuch",I_DIARY},{"buch",I_DIARY},{"splitter",X_SHARD},
    {"n",X_N},{"norden",X_N},{"nord",X_N},{"o",X_E},{"osten",X_E},{"ost",X_E},{"e",X_E},{"s",X_S},{"süden",X_S},{"süd",X_S},{"w",X_W},{"westen",X_W},{"west",X_W},
    {"h",X_U},{"hoch",X_U},{"rauf",X_U},{"hinauf",X_U},{"oben",X_U},{"u",X_U},{"r",X_D},{"runter",X_D},{"hinunter",X_D},{"hinab",X_D},{"unten",X_D},{"d",X_D},
    {"fee",X_FAIRY},{"spinne",X_SPIDER},{"riesenspinne",X_SPIDER},{"drache",X_DRAGON},{"wirt",X_KEEPER},{"totengräber",X_DIGGER},{"mann",X_DIGGER},
    {"schmied",X_SMITH},{"zwerg",X_SMITH},{"händler",X_PEDLAR},{"karren",X_PEDLAR},{"hexe",X_WITCH},{"troll",X_TROLL},{"ritter",X_KNIGHT},{"skelett",X_KNIGHT},
    {"könig",X_KING},{"schatten",X_KING},{"goblin",X_GOBLIN},
    {"truhe",X_CHEST},{"kiste",X_CHEST},{"bett",X_BED},{"brücke",X_BRIDGE},{"pfosten",X_BRIDGE},{"schlucht",X_BRIDGE},{"netz",X_WEB},{"netze",X_WEB},{"spinnennetz",X_WEB},{"knochen",X_WEB},
    {"brunnen",X_WELL},{"stein",X_STONES},{"zeichen",X_STONES},{"steinkreis",X_STONES},{"sarg",X_COFFIN},{"steinsarg",X_COFFIN},{"deckel",X_COFFIN},
    {"tor",X_GATE},{"eisentor",X_GATE},{"tür",X_GATE},{"loch",X_GATE},{"löcher",X_GATE},{"turm",X_GATE},{"dornen",X_THORNS},{"dorn",X_THORNS},
    {"magie",X_MAGIE},{"licht",X_MAGIE},{"flamme",X_MAGIE},{"käfig",X_CAGE},{"glas",X_CAGE},
    {"holzschild",X_SIGN},{"wegweiser",X_SIGN},{"krähe",X_TREE},{"gold",X_GOLD},{"münze",X_GOLD},{"eiche",X_TREE},{"baum",X_TREE},{"bäume",X_TREE},
    {"kreis",X_RING},{"feenring",X_RING},{"grab",X_GRAVES},{"gräber",X_GRAVES},{"grabstein",X_GRAVES},{"wald",X_FOREST},{"wasser",X_WATER},{"kristall",X_CRYSTAL},
    {"nebel",X_MIST},{"lichter",X_MIST},{"kessel",X_CAULDRON},{"suppe",X_CAULDRON},{"esse",X_FORGE},{"eisen",X_FORGE},{"feuer",X_FIRE},{"kamin",X_FIRE},{"asche",X_FIRE},
    {"mich",X_ME},{"mir",X_ME},{"lux",X_LUX},{"flam",X_FLAM},{"sana",X_SANA},{"heile",X_SANA},{"heil",X_SANA},{"alles",X_ALL},
    {0,0}
};

/* what EXAMINE says. Room 0 = everywhere */
static const struct seen scenery[] = {
    {R_EDGE,X_SIGN,"WALD VON GRAUWALD. Darunter, in frischer Farbe: Das Licht stirbt. Kehr um oder hilf."},
    {0,X_FOREST,"Die Bäume stehen dicht, als wollten sie dich belauschen."},
    {R_OAK,X_TREE,"Jemand hat ein Herz in die Rinde geschnitzt. Darunter: Der Jäger hat sein Seil in der Hütte."},
    {R_FAIRY,X_FAIRY,"Ihre Flügel sind grau. Sie blickt nach Osten und zittert."},
    {R_FAIRY,X_RING,"Die Pilze sind kalt. Dieser Ort war einmal voller Magie."},
    {R_HUT,X_BED,"Staub. Der Jäger kommt nicht mehr heim."},
    {R_HUT,X_FIRE,"Kalte Asche. Mehr nicht."},
    {R_BRIDGE,X_WATER,"Weißes Wasser zwischen spitzen Felsen. Spring nicht."},
    {R_DRAGON,X_DRAGON,"Alt, riesig und gelangweilt. Er sieht klug aus. Und hungrig."},
    {R_DRAGON,X_GOLD,"Mehr Gold, als zehn Könige haben. Der Drache kennt jede Münze."},
    {R_CROSS,X_SIGN,"Norden: STEINE UND TURM. Osten: GRAUWALD. Westen: SUMPF, BLEIB WEG. Süden: WALD."},
    {R_CROSS,X_TREE,"Die Krähe sagt: Bier! Bier! Alle wollen Bier!"},
    {R_VILLAGE,X_PEDLAR,"Auf dem Karren steht: ROTER TRANK, 4 GOLD."},
    {R_TAVERN,X_KEEPER,"Ein großer Mann mit kleinen Augen. Auf der Tafel steht: BIER 3 GOLD. BETT FÜR HELDEN FREI."},
    {R_TAVERN,X_DIGGER,"Seine Hände sind voller Erde. Am Gürtel hängt ein großer Eisenschlüssel."},
    {R_SWAMP,X_MIST,"Der Nebel verbirgt die Wege nach Süden und Westen. Nur ein starkes Licht kommt hindurch."},
    {R_SWAMP,X_WATER,"Etwas schaut zurück. Du trittst einen Schritt weg."},
    {R_WITCH,X_WITCH,"Sie ist sehr alt oder sehr jung. Es ändert sich, wenn du blinzelst."},
    {R_WITCH,X_CAULDRON,"Grüne Suppe. Es fehlt etwas, das leuchtet."},
    {R_GRAVE,X_GRAVES,"Auf einem Stein steht: HIER LIEGT SIR ALDRIC, WÄCHTER DES MONDES. ER ARBEITET NOCH."},
    {R_SMITH,X_SMITH,"Arme wie Bäume. Er sieht deine Waffe und lacht."},
    {R_SMITH,X_FORGE,"Das Feuer ist heiß genug, um Silber zu schmelzen."},
    {R_STONES,X_STONES,"Die Zeichen sind sehr alt. Du könntest sie LESEN."},
    {R_MINE,X_TROLL,"Dreimal so groß wie du. Er hat eine dicke Keule und einen trockenen, traurigen Mund."},
    {R_CAVE,X_CRYSTAL,"In jedem Kristall siehst du dich selbst, nur älter."},
    {R_TOWER,X_THORNS,"Schwarze Dornen, lang wie Messer. Eine Axt würde daran zerbrechen. Feuer nicht."},
    {R_HEART,X_CAGE,"Dünnes Glas. Ein guter Schlag würde es ZERBRECHEN. Oder du könntest das Licht NEHMEN."},
    {R_HEART,X_MAGIE,"Sie sieht aus wie eine Flamme und wie ein Kind. Du könntest sie BEFREIEN. Oder NEHMEN."},
    {R_MINE,X_GATE,"Starke alte Balken. Darüber steht in Zwergenschrift: KOPF EINZIEHEN."},
    {R_CRYPT,X_WEB,"Hunderte Knochen, nach Größe sortiert. Da hatte jemand viel Zeit."},
    {R_STONES,X_GATE,"Der Turm ist schwarz und hat keine Fenster. Dir wird kalt, wenn du ihn ansiehst."},
    {R_VILLAGE,X_WATER,"Im Brunnen ist kein Wasser. Vielleicht ist da etwas anderes."},
    {R_TAVERN,X_BED,"Die Betten sind oben. Hier kannst du SCHLAFEN."},
    {0,X_ME,"Ein Held, mehr oder weniger. WERTE zeigt dir mehr."},
    {0,X_MAGIE,"Du spürst nur einen schwachen Funken davon in der Luft."},
    {0,0,0}
};

/* always 4 letters */
static const char *const shortname[NROOMS] = {
    "    ","Rand","Eich","Ring","Jagd","Brck","Netz","Drch","Kreu","Dorf",
    "Wirt","Smpf","Hexe","Grab","Smid","Stei","Grft","Mine","Krst","Turm","Herz"
};

static const char *const fill[] = {
    "der","die","das","den","dem","des","ein","eine","einen","einem","einer",
    "zu","zum","zur","nach","mit","an","am","auf","ab","aus","in","im","ins","um","von","vom","für",
    "und","dir","dich","etwas","alte","alten","rote","roten","weg","hin","fest", 0
};

static const char *const dirname[6] = { "Norden", "Osten", "Süden", "Westen", "hoch", "runter" };

static const char *const heroname[3] = { "Krieger", "Waldläufer", "Magier" };

#define N_SPIDER "Die Riesenspinne"
#define N_TROLL "Der Troll"
#define N_KNIGHT "Der tote Ritter"
#define N_KING "Der Hohle König"
#define N_GOBLIN "Der Goblin"

#define KEY_YES 'j'
#endif
