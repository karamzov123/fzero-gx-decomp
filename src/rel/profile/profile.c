/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail has no fused multiply-add anywhere in this file. */
#include "rel/profile/profile_modes.h"
#include "types.h"
#include "version.h"
#include "font.h"
#include "rel/profile/profile_state.h"
#include "rel/profile/profile_modes.h"
#include "rel/profile/data/lbl_16_bss_B0B8.h"
#include "rel/profile/data/lbl_16_bss_860C0.h"

/* one 0x64-byte record per player panel, set up by fn_1_8CED0 */
typedef struct {
    u8 pad_0[0x64];
} ProfileSlot;

struct Unk8B3A0 {
    u8 pad_0[0x9E];
    u8 unk_9E;
};

extern struct Unk8B3A0 lbl_1_bss_8B3A0;
extern u32 lbl_801A66B4;
extern int lbl_801A6410;
extern s16 lbl_1_bss_96A;
extern void (*lbl_1_bss_7167C)(void);
extern void (*lbl_1_bss_71680)(void);
extern void (*lbl_1_bss_71684)(void);

extern void fn_1_12B4(void);
extern void fn_1_12FC(void);
extern void fn_1_1300(void);
extern void fn_16_B24(void);
extern void fn_16_CAC(void);
extern void fn_16_DC8(void);
extern void fn_16_1038(void);
extern void fn_16_14D4(void);
extern void fn_16_18CC(void);
extern void fn_16_1D18(void);
extern void fn_16_1F1C(void);
extern void fn_16_2054(void);
extern void fn_16_2328(void);
extern void fn_16_23A8(void);
extern void fn_16_24A4(void);
extern void fn_16_9EC(void);
extern void fn_16_910(void);
extern void *fn_16_B10(void);
extern void fn_16_A34(void);
extern void fn_80008BEC(void *, int, u32);
extern void fn_1_4BB0(void);
extern void fn_8006CE1C(f32);
#include "rel/main_rel/heap.h"
#include "rel/main_rel/task_manager.h"
/* Startup still registers DrawOrdSys, also called directly without a context. */
extern s32 fn_1_3F8C(const char *, void (*)(), void *, u32);
extern u32 fn_1_7BA08(u16, u16, u16);
extern void fn_1_7BA48(u8 *buf);
extern void fn_1_A0680(void);
extern void fn_1_47F74(s32);
extern void fn_1_411A4(u32);
extern u16 fn_1_A5D88(void);
extern void fn_1_8CED0(void *, u16, u16);
extern void fn_1_8D0A4(void *);
extern void fn_1_545B8(void);
extern void fn_1_7BAF8(u8 *buf);

/* wording of a string literal in the USA and the Japanese release */
#if VERSION == VERSION_JPN
#define TEXT(usa, jpn) jpn
#else
#define TEXT(usa, jpn) usa
#endif
/* the sex and age line of a biography; the Japanese release has no such line */
#define BIO_HEAD(text) TEXT(text, "")

/* wording of a string literal in the PAL release only */
#if VERSION == VERSION_PAL
#define PAL_TEXT(other, pal) pal
#else
#define PAL_TEXT(other, pal) other
#endif

/* One biography per pilot, one row per language (English, German, French, Spanish, Italian, Japanese); only the PAL
 * release has the middle four. */
static char bio00[6][2048] = {
BIO_HEAD("Sex:Male Age:37\n")
    "Four years ago, Mighty Gazelle was the pilot who took the worst damage in the h"
    "uge accident that led to the temporary suspension of the F-ZERO Grand Prix races. He just barely"
    " escaped death and was resurrected as a cyborg primarily made up of mechanical body parts. Livin"
    "g only for F-ZERO, he ignores the complaints of those who oppose his race participation-no prote"
    "st would make him skip a race. Because he is a cyborg, he has been able to polish his racing ski"
    "lls without fear of death. Through analysis of his past races, he has fine-tuned all of his refl"
    "ex-related components. ",
#if VERSION == VERSION_PAL
"Mighty Gazelle wurde in dem Unfall beim F-ZERO Grand Prix vor vier Jahren, der zur vor\374bergehenden Abscha"
    "ffung der Rennserie f\374hrte, am schwersten verletzt. Er entrann nur knapp dem Tode und wurde als Cyborg, d"
    "er gr\366\337tenteils aus mechanischen K\366rperteilen besteht, wiedergeboren. Da er sein Leben komplett dem"
    " F-ZERO Grand Prix verschrieben hat, ignoriert er die Warnungen derer, die gegen seine Teilnahme an der Renn"
    "serie sind. Er w\374rde nicht einmal im Traum daran denken, ein Rennen zu verpassen. Seine Lebensform als Cy"
    "borg erm\366glicht es ihm, seine F\344higkeiten als Rennfahrer weiter zu verbessern, ohne einen Gedanken an "
    "den Tod zu verschwenden. Aufgrund einer genauen Analyse seiner letzten Rennen, konnte er seine Reflexe noch "
    "weiter verbessern.",
"Il y a quatre ans de \347a, Mighty Gazelle fut le pilote ayant subi le plus de dommages dans le terrible acc"
    "ident qui a abouti \340 la suppression temporaire des courses de Grand Prix F-ZERO. Il n'a \351chapp\351 que"
    " de tr\350s peu \340 la mort et a \351t\351 ressuscit\351 sous la forme d'un cyborg compos\351 principalemen"
    "t d'organes m\351caniques. Il ne vit que pour la course et m\351prise les critiques de ceux qui osent s'oppo"
    "ser \340 sa participation au Grand Prix; aucune protestation n'arrivera jamais \340 le faire tourner le dos "
    "aux circuits. Gr\342ce \340 son corps artificiel, il a pu parfaire ses talents de pilote en se riant de la p"
    "eur de mourir. Les analyses de ses derni\350res courses montrent que son corps de cyborg lui donne des r\351"
    "flexes et une vitesse de tout premier ordre.",
"Hace cuatro a\361os, Mighty Gazelle fue el piloto que sali\363 peor parado en el terrible accidente que prov"
    "oc\363 la suspensi\363n temporal del Grand Prix de F-ZERO, donde estuvo a punto de perder la vida. Fue resuc"
    "itado como cyborg, reconstruido a base de piezas mec\341nicas. Vive \372nica y exclusivamente para F-ZERO e "
    "ignora las quejas de aquellos que se oponen a su participaci\363n en el Grand Prix. De hecho, nada ni nadie "
    "podr\355a evitar que participase en la competici\363n. Debido a su naturaleza de cyborg, ha sido capaz de pu"
    "lir su t\351cnica de la manera m\341s arriesgada, sin preocuparse de la muerte. Mediante el an\341lisis de s"
    "us carreras anteriores, puede afinar al m\341ximo los mecanismos que controlan sus reflejos.",
"Quattro anni fa, Mighty Gazelle fu il pilota che riport\362 i danni pi\371 gravi nel tremendo incidente che "
    "caus\362 la temporanea sospensione delle gare del Gran Premio F-ZERO. Scampato per un soffio alla morte, "
    "\350 tornato al mondo come cyborg con il corpo composto per lo pi\371 da parti meccaniche. Ossessionato da F"
    "-ZERO, ignora le lamentele di chi si oppone alla sua partecipazione alle corse - nessuna protesta gli potreb"
    "be impedire di prendervi parte. Non avendo pi\371 timore della morte, a causa della sua condizione di cyborg"
    ", \350 stato in grado di esaltare la sua tecnica di gara. Grazie ad un'analisi delle prestazioni precedenti,"
    " ha migliorato i suoi componenti legati ai riflessi.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:37\215\316\n\202S\224N\221O\202\311\201uF-ZERO\203O\203\211"
    "\203\223\203v\203\212\201v\212J\215\303\202\360\210\352\216\236\222\206\216~\202\311\222\307\202"
    "\242\215\236\202\361\202\276\221\345\216\226\214\314\202\305\210\352\224\324\224\355\212Q\202"
    "\360\216\363\202\257\202\275\203p\203C\203\215\203b\203g\202\305\202\240\202\351\201B\212\357"
    "\220\325\223I\202\311\226\275\202\360\216\346\202\350\227\257\202\337\201A\223\367\221\314\202"
    "\314\202\331\202\306\202\361\202\307\202\360\213@\212B\211\273\202\265\202\304\201A\203T\203C"
    "\203{\201[\203O\202\306\202\265\202\304\221h\202\301\202\275\201B\201uF-ZERO\201v\202\305\221"
    "\226\202\350\221\261\202\257\202\351\202\261\202\306\202\252\220\266\202\253\215b\224\343\202"
    "\305\202\240\202\351\224\336\202\315\201A\216\374\210\315\202\314\224\275\221\316\202\360\211"
    "\237\202\265\220\330\202\301\202\304\201A\221O\211\361\202\311\210\370\202\253\221\261\202\253"
    "\201A\215\241\211\361\202\340\203G\203\223\203g\203\212\201[\202\265\202\275\201B\203T\203C\203{"
    "\201[\203O\202\311\202\310\202\301\202\275\202\261\202\306\202\305\201A\216\200\202\360\202\340"
    "\213\260\202\352\202\312\221\226\202\350\202\311\226\201\202\253\202\252\202\251\202\251\202\301"
    "\202\304\202\242\202\351\201B\202\334\202\275\221O\211\361\202\314\203\214\201[\203X\223W\212J"
    "\202\314\224\275\217\310\223_\202\360\223\245\202\334\202\246\202\304\201A\224\275\216\313\220_"
    "\214o\202\311\212\326\230A\202\267\202\351\203\206\203j\203b\203g\202\360\221S\202\304\203O\203"
    "\214\201[\203h\203A\203b\203v\202\265\202\304\202\242\202\351\201B"
};
static char bio01[6][2048] = {
BIO_HEAD("Sex:Female Age:25\n")
    "Jody Summer is a combat-machine pilot affiliated with the Galactic Space Fede"
    "ration. Her ability is highly regarded, and she is recognized as a hero by both her peers and su"
    "periors. For these reasons she was chosen as the spokesperson for the Federation. She wasn't abl"
    "e to win the last Grand Prix championship but was praised for her bravery and subsequently chose"
    "n to be Miss Galactic Space Federation. She still doesn't have a great deal of experience as an "
    "F-ZERO pilot, but she has an incredible ability to control speed-that skill alone makes her the "
    "target of a great many rivals. ",
#if VERSION == VERSION_PAL
"Jody Summer ist eine Kampfpilotin der Galaktischen Weltraumf\366deration. Ihre F\344higkeiten stehen au\337e"
    "r Frage und sie wird sowohl von Gleichgestellten als auch Vorgesetzten als Heldin geachtet. Daher wurde sie "
    "auch zur Sprecherin der F\366deration gew\344hlt. Zwar konnte sie die letzte F-ZERO Rennserie nicht gewinnen"
    ", aber sie bestach durch ihren Wagemut und wird st\344ndig zur Miss der Galaktischen F\366deration gew\344hl"
    "t. Sie ist noch nicht sehr erfahren als F-ZERO Rennpilotin, aber ihre F\344higkeit, Gleiter bei H\366chstges"
    "chwindigkeiten zu kontrollieren, ist herausragend und alleine das beschert ihre eine Menge Rivalen.",
"Jody Summer est un pilote de machine de combat affili\351 \340 la F\351d\351ration Galactique. Son talent es"
    "t reconnu et elle est consid\351r\351e comme une h\351ro\357ne aussi bien par ses pairs que par ses sup\351r"
    "ieurs. Pour ces raisons, elle a \351t\351 choisie pour \352tre le porte-parole de la F\351d\351racion. Elle "
    "n'a pas pu gagner le dernier championnat mais les nombreux \351loges qu'elle a re\347us pour sa bravoure vie"
    "nnent s'ajouter au prestige de son titre de Miss F\351d\351ration Galactique. Elle manque encore un peu d'ex"
    "p\351rience en tant que pilote F-ZERO, mais sa seule grande ma\356trise de la vitesse fait d'elle une advers"
    "aire redout\351e par les plus grands pilotes.",
"Jody Summer es una piloto de combate de la Federaci\363n Espacial Gal\341ctica. Se tiene en gran estima sus "
    "habilidades y tanto sus compa\361eros de rango como sus superiores la consideran una hero\355na. Por este mo"
    "tivo, fue elegida como representante de la Federaci\363n en la competici\363n. No consigui\363 ganar el \372"
    "ltimo Grand Prix, pero demostr\363 una enorme valent\355a, lo que la llev\363 a alzarse con la corona de Mis"
    "s Federaci\363n Espacial Gal\341ctica. A\372n no posee gran experiencia como piloto de carreras, pero posee "
    "una asombrosa capacidad para correr a altas velocidades. Esta cualidad la convierte en la principal rival de"
    " un gran n\372mero de competidores.",
"Jody Summer \350 una pilota di mezzi da combattimento in servizio presso la Federazione Galattica. La sua ab"
    "ilit\340 \350 riconosciuta, e lei stessa \350 considerata un'eroina sia dai compagni che dai superiori. Per "
    "questo motivo \350 stata eletta portavoce della Federazione. Non fu in grado di vincere l'ultimo campionato "
    "F-ZERO, ma fu comunque premiata per il coraggio e successivamente nominata Miss Federazione Galattica. Come "
    "pilota di F-ZERO non ha ancora molta esperienza, ma ha un'enorme capacit\340 di controllo anche alla massima"
    " velocit\340. Quest'abilit\340 da sola, basta a renderla un avversario temuto da moltissimi piloti.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\217\227 \224N\227\356:25\215\316\n\213\342\211\315\211F\222\210\230A\226M\214R"
    "\202\311\217\212\221\256\202\267\202\351\217\227\220\253\220\355\223\254\213@\203p\203C\203\215"
    "\203b\203g\201B\216\300\220\355\202\305\202\314\224\\\227\315\202\360\225]\211\277\202\263\202"
    "\352\201A\213\342\211\315\211F\222\210\230A\226M\202\314\221\343\225\\\221I\216\350\202\306\202"
    "\265\202\304\221I\202\316\202\352\202\275\201B\221O\211\361\202\314\203O\203\211\203\223\203v"
    "\203\212\202\305\202\315\227D\217\237\202\360\223\246\202\265\202\275\202\252\201A\202\273\202"
    "\314\214\222\223\254\202\324\202\350\202\252\216]\202\246\202\347\202\352\202\304\201A\203~\203X"
    "\213\342\211\315\211F\222\210\230A\226M\202\311\221I\202\316\202\352\202\275\201B\201uF-ZERO\201"
    "v\203p\203C\203\215\203b\203g\202\306\202\265\202\304\202\314\216\300\220\321\202\315\220\363"
    "\202\242\202\252\201A\203X\203s\201[\203h\202\360\203R\203\223\203g\203\215\201[\203\213\202\267"
    "\202\351\203Z\203\223\203X\202\315\224\262\214Q\202\305\201A\202\273\202\314\216\300\227\315\202"
    "\311\202\315\210\352\226\332\222u\202\255\203\211\203C\203o\203\213\202\340\221\275\202\242\201B"
};
static char bio02[6][2048] = {
BIO_HEAD("Sex:Male Age:42\n")
    "His real name is Robert Stewart. A long time ago, he was a charismatic surgeon "
    "with legendary surgical skills. However, the death of his father, professor Kevin Stewart, provi"
    "ded him with the opportunity to become a pilot. A regular racer with already over ten years of e"
    "xperience, he is still considered a top-class pilot. As a racer, he" PAL_TEXT("\201f", "'") "s known for his refined "
    "technical prowess and friendly demeanor. In the big accident four years ago, Dr. Stewart put his"
    " skills as a paramedic to use and treated many of the injured. Miraculously, due to his heroic e"
    "fforts, no fatalities occurred. ",
#if VERSION == VERSION_PAL
"Sein vollst\344ndiger Name lautet Robert Stewart. Vor langer Zeit praktizierte er als hervorragender Chirurg"
    " mit geradezu legend\344ren chirurgischen F\344higkeiten. Der Tod seines Vaters, Professor Kevin Stewart, er"
    "\366ffnete ihm jedoch die M\366glichkeit, Rennpilot zu werden. Er nimmt seit mehr als 10 Jahren regelm\344"
    "\337ig an den Rennen teil und gilt nach wie vor als erstklassiger Pilot. Ihm haftet der Ruf eines technisch "
    "versierten Rennpiloten an, der sich auch durch seine freundliche Art auszeichnet. Bei dem Unfall vor vier Ja"
    "hren hat Dr. Stewart viele Verletzte behandelt. Es ist ihm und seinem heldenhaften Einsatz zu verdanken, das"
    "s es keine Toten zu beklagen gab.",
"Son v\351ritable nom est Robert Stewart. Il y a bien longtemps, c'\351tait un chirurgien charismatique aux t"
    "alents l\351gendaires. Pourtant, la mort de son p\350re, le professeur Kevin Stewart, lui donna l'opportunit"
    "\351 de devenir pilote. C'est un habitu\351 des courses qui avec ses dix ann\351es d'exp\351rience est toujo"
    "urs consid\351r\351 comme un pilote de premi\350re cat\351gorie. Comme coureur, il est connu pour ses proues"
    "ses techniques et pour son comportement fair-play. Dans le terrible accident survenu il y a quatre ans, Dr. "
    "Stewart utilisa ses connaissances param\351dicales pour soigner de nombreux bless\351s graves. Miraculeuseme"
    "nt, et sans doute gr\342ce \340 ses efforts h\351ro\357ques, il n'y eut aucune victime ce jour-l\340. ",
"Su nombre real es Robert Stewart. En el pasado ejerci\363 como m\351dico, conocido por su gran carisma y leg"
    "endaria capacidad quir\372rgica. Sin embargo, tras la muerte de su padre, el profesor Kevin Stewart, se reco"
    "nvirti\363 en piloto. Es un participante habitual de las carreras; con casi 10 a\361os de experiencia a sus "
    "espaldas, est\341 considerado como uno de los mejores. Como corredor, se le reconocen sus amplios conocimien"
    "tos t\351cnicos y sus modales impecables. En el terrible accidente que tuvo lugar hace cuatro a\361os, el Dr"
    ". Stewart utiliz\363 sus conocimientos de medicina para salvar a los heridos. Gracias a sus denodados esfuer"
    "zos, no hubo que lamentar la p\351rdida de ninguna vida.",
"Il suo vero nome \350 Robert Stewart. Molto tempo fa, era un famoso chirurgo dall'abilit\340 leggendaria. Al"
    "la morte di suo padre per\362, il professor Kevin Stewart, ha deciso di diventare un pilota. Corridore esper"
    "to con oltre dieci anni di esperienza, viene ancora considerato uno dei migliori. Come pilota \350 famoso pe"
    "r la sua tecnica e per le sue maniere gentili. Nel tragico incidente di quattro anni fa, il Dr. Stewart sfru"
    "tt\362 le sue conoscenze mediche per curare molti dei feriti. Miracolosamente, grazie ai suoi eroici sforzi,"
    " non ci furono decessi.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:42\215\316\n\220\314\202\315\201A\202\273\202\314\220_\213"
    "\306\202\306\202\340\214\276\202\246\202\351\216\350\217p\203e\203N\203j\203b\203N\202\305\203J"
    "\203\212\203X\203}\223I\221\266\215\335\202\314\212O\211\310\210\343\202\276\202\301\202\275\201"
    "B\202\265\202\251\202\265\201A\211\310\212w\216\322\202\305\202\240\202\351\225\203\203P\203r"
    "\203\223 \203X\203`\203\205\203\217\201[\203g\224\216\216m\202\314\216\200\202\360\214_\213@\202"
    "\311\201uF-ZERO\201v\203p\203C\203\215\203b\203g\202\314\223\271\202\311\220i\202\336\201B\202"
    "\267\202\305\202\31110\224N\210\310\217\343\212\210\226\364\202\265\202\304\202\242\202\351\217"
    "\355\230A\202\306\202\310\202\301\202\275\202\252\201A\214\273\215\335\202\340\203g\203b\203v"
    "\203N\203\211\203X\202\314\221I\216\350\202\306\202\265\202\304\212\210\226\364\202\265\202\304"
    "\202\242\202\351\201B\202\242\202\324\202\265\213\342\202\314\203e\203N\203j\203b\203N\201A\222"
    "\312\215D\202\335\202\314\203p\203C\203\215\203b\203g\202\306\202\265\202\304\220l\213C\202\360"
    "\217W\202\337\202\304\202\242\202\351\201B\202\334\202\275\201A\202S\224N\221O\202\314\221\345"
    "\216\226\214\314\202\305\202\315\225q\230r\202\310\213\331\213}\210\343\202\306\202\265\202\304"
    "\221\345\220\250\202\314\225\211\217\235\216\322\202\314\216\241\227\303\202\311\202\240\202\275"
    "\202\350\201A\224\336\202\314\202\250\202\251\202\260\202\305\212\357\220\325\223I\202\311\202"
    "\340\216\200\216\322\202\315\217o\202\310\202\251\202\301\202\275\202\306\214\276\202\355\202"
    "\352\202\304\202\242\202\351\201B"
};
static char bio03[6][2048] = {
BIO_HEAD("Sex:Male Age:19\n")
    "This " PAL_TEXT("\201g", "\"") "wild child" PAL_TEXT("\201h", "\"") " was born and raised amid the natural beauty of Giant,"
    " a planet with expansive tracts of green land. He has preternatural animal instincts and a resil"
    "ient, well-toned physique, both of which factored into his recruitment by the F-ZERO Pilot Selec"
    "tion Committee. He left his home and underwent a great deal of training in order to make his F-Z"
    "ERO Grand Prix debut last year. He didn't win, unfortunately, and knowing he still had much to l"
    "earn, he set out on " TEXT("a ", "") "spiritual journey. As a result, his physical strength has increased twofol"
    "d. However, he is also a bit overconfident now and is considered somewhat of " TEXT("a ", "") "big mouth. ",
#if VERSION == VERSION_PAL
"Nach seiner Geburt wuchs er auf Giant, einem Planeten, der sich durch seine wundersch\366ne Natur und unendl"
    "ichen gr\374nen Weiten auszeichnet, auf. Er besitzt die au\337ergew\366hnlichen Instinkte des Tierreichs und"
    " einen robusten, homogenen K\366rper. Diese beiden Faktoren waren ausschlaggebend bei seiner Wahl durch das "
    "F-ZERO Pilotenauswahlgremium zu seinen Gunsten. Er verlie\337 seinen Heimatplaneten und absolvierte ein enor"
    "mes Trainingspensum, um im letzten Jahr beim F-ZERO Grand Prix deb\374tieren zu k\366nnen. Leider hat er nic"
    "ht gewonnen, und da ihm bewusst war, dass er noch viel lernen muss, hat er sich auf eine spirituelle Reise b"
    "egeben. Dadurch hat sich seine mentale St\344rke verdoppelt, aber er neigt jetzt auch ein wenig zur Selbst"
    "\374bersch\344tzung und gilt als Gro\337maul.",
"Cet \201genfant sauvage\201h est n\351 et a grandi entour\351 par la beaut\351 naturelle de Giant, une plan"
    "\350te recouverte de nombreuses \351tendues verdoyantes. Il a un instinct animal hors du commun et est physi"
    "quement tr\350s r\351sistant. Ces deux caract\351ristiques ont sans doute \351t\351 prises en compte par le "
    "Comit\351 de S\351lection des pilotes F-ZERO lors de son recrutement. Il laissa sa vie derri\350re lui et s'"
    "entra\356na sans rel\342che afin de faire ses d\351buts l'ann\351e derni\350re dans le Grand Prix F-ZERO. Il"
    " n'a malheureusement pas encore gagn\351, et sachant qu'il a encore de nombreuses choses \340 apprendre, il "
    "s'est lanc\351 dans une introspection spirituelle. Comme r\351sultat de son entra\356nement, sa force physiq"
    "ue a doubl\351, mais il est \351galement devenu un peu trop confiant et est maintenant consid\351r\351 comme"
    " quelqu'un qui parle plus qu'il n'agit.",
"Este \"ni\361o salvaje\" naci\363 y se cri\363 entre la belleza natural de Giant, un planeta con enormes ext"
    "ensiones de vegetaci\363n. Baba goza de fuertes instintos animales, as\355 como de un f\355sico musculoso y "
    "resistente. Ambos factores fueron decisivos a la hora de ser reclutado por el Comit\351 de Selecci\363n de P"
    "ilotos de F-ZERO. Abandon\363 su hogar y se someti\363 a un arduo entrenamiento para debutar en el pasado Gr"
    "and Prix de F-ZERO. Desafortunadamente no lo gan\363 y, consciente de sus limitaciones, se embarc\363 en un "
    "viaje espiritual de aprendizaje gracias al cual duplic\363 su fuerza f\355sica. Sin embargo, tiene cierta te"
    "ndencia a confiarse demasiado y se le considera un poco bocazas.",
"Questo \"ragazzo prodigio\" \350 nato e cresciuto fra le bellezze naturali di Giant, un pianeta dalle grandi"
    " distese di foresta vergine. \310 dotato di istinti sovraumani e di un corpo elastico e ben bilanciato. Ques"
    "te caratteristiche gli hanno permesso di venire scelto dalla Commissione Selezione Piloti F-ZERO. Prima del "
    "debutto al Gran Premio dell'anno scorso, lasci\362 il suo pianeta d'origine e si sottopose ad un allenamento"
    " durissimo. Sfortunatamente, non riusc\354 a vincere, e comprendendo di avere ancora molto da imparare, s'im"
    "barc\362 per un viaggio di apprendimento spirituale. Il risultato \350 che la sua forza fisica \350 raddoppi"
    "ata. Adesso per\362, \350 un po' troppo sicuro di s\351 e viene da molti considerato uno spaccone.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:19\215\316\n\227\316\202\314\221\345\222n\202\360\216\235"
    "\202\302\230f\220\257\201u\203W\203\203\203C\203A\203\223\201v\202\314\221\345\216\251\221R\202"
    "\314\222\206\202\305\220\266\202\334\202\352\210\347\202\301\202\275\226\354\220\266\216\231\201"
    "B\220l\225\300\202\335\202\315\202\270\202\352\202\275\226\354\220\266\202\314\203J\203\223\202"
    "\306\217_\223\356\202\310\223\367\221\314\202\360\216\235\202\301\202\304\202\242\202\351\201B"
    "\220\266\226\275\221\314\202\314\202\242\202\351\230f\220\257\202\360\217\204\215\270\202\265"
    "\202\304\202\242\202\351\201uF-ZERO\201v\203p\203C\203\215\203b\203g\221I\215l\210\317\210\365"
    "\202\311\202\273\202\314\216\221\216\277\202\360\224F\202\337\202\347\202\352\203X\203J\203E\203"
    "g\202\263\202\352\202\275\201B\214\314\213\275\202\360\227\243\202\352\202\304\220\224\201X\202"
    "\314\203g\203\214\201[\203j\203\223\203O\202\360\202\302\202\335\201A\221O\211\361\202\314\201uF"
    "-ZERO X \203O\203\211\203\223\203v\203\212\201v\202\305\203f\203r\203\205\201[\202\360\217\374"
    "\202\301\202\275\202\252\201A\216\251\225\252\202\315\202\334\202\276\202\334\202\276\226\242"
    "\217n\202\276\202\306\222m\202\350\201A\217C\215s\202\314\227\267\202\326\202\306\227\267\227"
    "\247\202\302\201B\202\273\202\314\217C\215s\202\314\220\254\211\312\202\305\220g\221\314\224\\"
    "\227\315\202\252\215X\202\311\203p\203\217\201[\203A\203b\203v\202\265\202\275\202\252\217\255"
    "\202\265\216\251\220M\211\337\217\350\202\306\202\310\202\350\201A\203r\203b\203O\203}\203E\203X"
    "\202\324\202\350\202\340\203p\203\217\201[\203A\203b\203v\202\265\202\275\201B"
};
static char bio04[6][2048] = {
BIO_HEAD("Sex:Male Age:45\n")
    "In outward appearance, Goroh is a bounty hunter just like Falcon, but in actual"
    "ity, he is the boss of an intergalactic group of bandits with a terrible reputation. This group "
    "of cutthroats is said to use the Red Canyon for a hideout. Exactly what Goroh has plundered and "
    "extorted over the years is unknown." TEXT(" ", "") "As a bounty hunter, he travels from planet to planet evaluat"
    "ing the value of possible spoils. He actually dreams of performing notorious deeds as a bounty h"
    "unter, but Falcon always seems to beat him to the punch in the newest and most profitable projec"
    "ts-Goroh is very bitter about this. He enters every Grand Prix without fail and is known as a ri"
    "val of Falcon who will never stop trying to defeat him. ",
#if VERSION == VERSION_PAL
"Nach au\337en gibt sich Goroh als ein Kopfgeldj\344ger \344hnlich Falcon, aber in Wirklichkeit ist er der An"
    "f\374hrer einer intergalaktischen Bande von Banditen, die einen \374blen Ruf hat. Diese Halsabschneiderbande"
    " versteckt sich im Red Canyon. Was und wie viel Goroh im Laufe der Jahre erbeutet hat, wei\337 niemand. Als "
    "Kopfgeldj\344ger reist Goroh von Planet zu Planet, wo er st\344ndig nach m\366glicher Beute Ausschau h\344lt"
    ". Er tr\344umt davon, als Kopfgeldj\344ger ruhm- und glanzvolle Taten zu vollbringen, aber Falcon kommt ihm "
    "stets zuvor, wenn es darum geht, einen Auftrag zu erledigen. Dadurch ist Goroh sehr verbittert. Er nimmt an "
    "jedem Grand Prix teil und gilt als st\344ndiger Widersacher Falcons, der erst ruht, wenn er diesen besiegt h"
    "at.",
"En apparence, Goroh est un chasseur de primes, tout comme Falcon. Mais il est aussi le chef d'un groupe de b"
    "andits intergalactique poss\351dant une tr\350s mauvaise r\351putation. On dit que ce groupe de coupeurs de "
    "gorges utilise le Red Canyon comme repaire. Personne ne sait r\351ellement tout ce que Goroh a pu extorquer "
    "et amasser au fil des ann\351es. Comme chasseur de primes, il voyage de plan\350te en plan\350te et en profi"
    "te pour \351valuer les possibles butins de ses m\351faits. En fait, il r\352ve que ses faits de chasseur de "
    "primes soient reconnus de tous. Mais \340 son grand d\351sespoir, Falcon arrive toujours \340 \352tre plus r"
    "apide que lui et \340 tirer les b\351n\351fices et la gloire. Il participe sans faute \340 chaque Grand Prix"
    " et est connu comme le rival de Falcon qui n'arr\352tera jamais d'essayer de le battre.",
"Goroh se hace pasar por un cazarrecompensas, como Falcon, pero en realidad es el cabecilla de un grupo de ba"
    "ndidos intergal\341cticos de temible reputaci\363n. Se dice que esta banda de malhechores tiene su base secr"
    "eta en Red Canyon. Nadie conoce con exactitud todo lo que Goroh ha saqueado y robado a lo largo del tiempo. "
    "En su papel de cazarrecompensas, viaja de un planeta a otro para evaluar las posibles ganancias de futuras f"
    "echor\355as. En realidad, sue\361a con realizar grandes y lucrativas haza\361as como cazarrecompensas, pero "
    "Falcon siempre parece adelant\341rsele. Lleno de rencor y amargura, participa en cada Grand Prix para resarc"
    "irse. Se le conoce por ser un competidor ac\351rrimo e implacable de Falcon.",
"Apparentemente, Goroh \350 un cacciatore di taglie proprio come Falcon, ma in realt\340, \350 a capo di una "
    "famigerata organizzazione galattica di banditi. Si dice che questo gruppo di tagliagole usi il Red Canyon co"
    "me nascondiglio. A quanto ammonti esattamente il bottino che Goroh ha arraffato nel corso degli anni, nessun"
    "o lo sa. Come cacciatore di taglie, viaggia di pianeta in pianeta valutando i possibili colpi da mettere a s"
    "egno. Il suo sogno \350 compiere gesta clamorose durante la sua attivit\340 di cacciatore di taglie, ma per "
    "qualche motivo, sembra che Falcon arrivi sempre per primo ad accaparrarsi i lavori pi\371 interessanti e red"
    "ditizi - Goroh \350 molto risentito a causa di ci\362. Si iscrive ad ogni Gran Premio ed \350 uno degli avve"
    "rsari di Falcon che non smetter\340 mai di provare a batterlo.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:45\215\316\n\225\\\214\374\202\253\202\315\203L\203\203\203"
    "v\203e\203\223 \203t\203@\203\213\203R\203\223\202\306\223\257\202\266\203o\203E\203\223\203e"
    "\203B\201[\203n\203\223\203^\201[\201i\217\334\213\340\211\322\202\254\201j\202\276\202\252\201A"
    "\202\273\202\314\220\263\221\314\202\315\203\214\203b\203h\203L\203\203\203j\203I\203\223\202"
    "\360\203A\203W\203g\202\306\202\267\202\351\210\253\226\274\215\202\202\242\211F\222\210\223\220"
    "\221\257\222c\202\314\203{\203X\201B\202\261\202\352\202\334\202\305\213\255\222D\202\265\202"
    "\275\213\340\225i\202\315\220\224\222m\202\352\202\310\202\242\201B\203o\203E\203\223\203e\203B"
    "\201[\203n\203\223\203^\201[\202\306\202\265\202\304\230f\220\257\212\324\202\360\227\267\202"
    "\265\202\304\201A\215\202\212z\202\273\202\244\202\310\212l\225\250\202\360\214\251\222\350\202"
    "\337\202\304\202\242\202\351\201B\217\334\213\340\211\322\202\254\202\305\202\340\216\350\225"
    "\277\202\360\227\247\202\304\202\346\202\244\202\306\216v\202\301\202\304\202\242\202\351\202"
    "\314\202\276\202\252\201A\215\305\214\343\202\314\202\250\202\242\202\265\202\242\202\306\202"
    "\261\202\353\202\360\202\242\202\302\202\340\203L\203\203\203v\203e\203\223 \203t\203@\203\213"
    "\203R\203\223\202\311\202\263\202\347\202\355\202\352\202\304\211\367\202\265\202\252\202\301"
    "\202\304\202\242\202\351\201B\202\242\202\302\202\251\203L\203\203\203v\203e\203\223 \203t\203@"
    "\203\213\203R\203\223\202\360\223|\202\265\202\304\202\342\202\351\202\306\202\242\202\244\203"
    "\211\203C\203o\203\213\210\323\216\257\202\251\202\347\201A\226\210\211\361\203O\203\211\203\223"
    "\203v\203\212\202\311\203G\203\223\203g\203\212\201[\202\265\202\304\202\242\202\351\217\355\230"
    "A\202\305\202\240\202\351\201B"
};
static char bio05[6][2048] = {
BIO_HEAD("Sex:Male Age:124\n")
    "Pico was a member of a special unit of the Poripoto army and carried out a num"
    "ber of dangerous missions. He is very aggressive, yet cool-headed enough to do what needs to be "
    "done to the bitter end. Individuals who mess with him often don't live to do anything else. Afte"
    "r retirement, Pico opened a small shop near the military base, but he still operates as a notori"
    "ous assassin. The accident four years ago is said to have been caused by his dangerous driving, "
    "and for this reason he is disliked by many of the F-ZERO fans. This doesn't stop him from runnin"
    "g the circuit as recklessly as always. ",
#if VERSION == VERSION_PAL
"Pico geh\366rte einer Spezialeinheit des Poripoto Milit\344rs an und hat viele gef\344hrliche Auftr\344ge er"
    "ledigt. Er ist sehr aggressiv und doch kaltschn\344uzig genug, eine Sache routiniert zum Ende zu bringen. Le"
    "bewesen, die sich mit ihm anlegen, haben in der Regel keine Zukunft. Nach seinem R\374ckzug aus der Armee, h"
    "at Pico ein kleines Gesch\344ft neben der Milit\344rkaserne er\366ffnet, aber er operiert auch noch als ber"
    "\374chtigter Attent\344ter. Man sagt, dass er den Unfall vor vier Jahren durch seinen r\374cksichtslosen Fah"
    "rstil verursacht hat. Daher wird er von vielen F-ZERO Fans verabscheut, aber dies h\344lt ihn nicht davon ab"
    ", genau so r\374cksichtslos wie fr\374her zu fahren.",
"Pico est un ancien membre d'une unit\351 sp\351ciale de l'arm\351e de Poripoto ayant \340 son palmar\350s de"
    " nombreuses missions tr\350s p\351rilleuses. Il est tr\350s agressif mais poss\350de suffisamment de sang-fr"
    "oid pour toujours mener ses missions jusqu'au bout. Les quelques personnes qui ont os\351 lui tenir t\352te "
    "n'ont g\351n\351ralement pas v\351cu assez longtemps pour pouvoir s'en vanter. Lorsqu'il quitta son unit\351"
    ", Pico ouvrit une petite boutique pr\350s de la base militaire, mais il para\356t qu'il op\350re toujours co"
    "mme tueur \340 gages. On dit que l'accident survenu il y a quatre ans est d\373 \340 sa conduite dangereuse,"
    " et pour cette raison, il est d\351test\351 par de nombreux fans de F-ZERO. Cela ne l'emp\352che bien \351vi"
    "demment pas de participer aux courses toujours aussi inconsciemment.  ",
"Pico formaba parte de una unidad especial del ej\351rcito poripoto, en la que llev\363 a cabo numerosas misi"
    "ones que entra\361aban un gran peligro. Es extremadamente agresivo, pero lo suficientemente racional como pa"
    "ra controlar sus impulsos y cumplir con su deber hasta el final. Despu\351s de retirarse, Pico abri\363 una "
    "peque\361a tienda cerca de la base militar, aunque a\372n se mantiene en activo como asesino a sueldo. Se di"
    "ce que su peligrosa forma de conducir caus\363 el terrible accidente que se produjo hace cuatro a\361os y po"
    "r este motivo cuenta con muchos detractores entre los seguidores de F-ZERO. No obstante, Pico contin\372a co"
    "nduciendo tan temerariamente como siempre.",
"Pico \350 stato un membro di un corpo speciale dell'esercito di Poripoto ed ha eseguito moltissime missioni "
    "ad alto rischio. \310 molto aggressivo, eppure sufficientemente freddo da portare a termine qualsiasi missio"
    "ne, costi quello che costi. Quelli che lo ostacolano, spesso non vivono abbastanza per fare altro. Dopo il s"
    "uo ritiro, Pico ha aperto un piccolo negozio vicino alla base militare, ma \350 noto che operi ancora come a"
    "ssassino. Si vocifera che la colpa del grande incidente di quattro anni fa sia sua e della sua guida sperico"
    "lata. Per questo motivo non \350 molto amato dai tifosi di F-ZERO. Ovviamente le critiche non gli impediscon"
    "o di continuare a correre come un folle.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:\216\251\217\314124\215\316\n\203|\203\212\203|\203g\214R"
    "\202\314\223\301\216\352\225\224\221\340\202\311\217\212\221\256\202\265\202\304\202\242\202\275"
    "\214\263\214R\220l\202\305\201A\220\224\201X\202\314\203~\203b\203V\203\207\203\223\202\360\220"
    "\213\215s\202\265\202\304\202\253\202\275\201B\224\361\217\355\202\311\215U\214\202\223I\202\310"
    "\220\253\212i\202\314\216\235\202\277\216\345\202\276\202\252\201A\202\273\202\352\202\360\227}"
    "\220\247\202\267\202\351\227\342\220\303\202\263\202\340\224\365\202\246\202\304\202\242\202\351"
    "\201B\201i\202\302\202\334\202\350\201A\203L\203\214\202\263\202\271\202\275\202\347\216\350\202"
    "\311\225\211\202\246\202\310\202\242\202\306\202\242\202\244\202\261\202\306\201B\201j\221\336"
    "\226\360\214\343\202\314\214\273\215\335\202\315\203|\203\212\203|\203g\214R\212\356\222n\213"
    "\337\202\255\202\311\217\254\202\263\202\310\223X\202\360\217o\202\265\202\304\223\255\202\242"
    "\202\304\202\242\202\351\202\252\201A\227\240\202\314\220\242\212E\202\305\202\315\227L\224\\"
    "\202\310\203q\203b\203g\203}\203\223\201i\216E\202\265\211\256\201j\202\306\202\242\202\244\211"
    "\\\202\340\202\240\202\351\201B\224\361\217\355\202\311\215D\220\355\223I\202\310\220\253\212i"
    "\202\315\201A\203\214\201[\203X\202\305\202\340\214\260\222\230\202\311\225\\\202\355\202\352"
    "\202\304\202\242\202\351\201B\202S\224N\221O\202\314\221\345\216\226\214\314\202\340\224\336\202"
    "\314\212\353\214\257\202\310\203h\203\211\203C\203r\203\223\203O\202\252\214\263\201X\202\314"
    "\214\264\210\366\202\305\202\315\202\310\202\242\202\251\202\306\214\276\202\355\202\352\202\304"
    "\202\250\202\350\201A\201uF-ZERO\201v\203t\203@\203\223\221S\210\365\202\251\202\347\214\231\202"
    "\355\202\352\202\304\202\242\202\351\201B\202\276\202\252\224\336\202\315\202\273\202\361\202"
    "\310\202\261\202\306\202\311\210\352\220\330\215\\\202\355\202\270\201A\202\320\202\275\202\267"
    "\202\347\215U\214\202\223I\202\310\221\226\202\350\202\360\213\311\202\337\202\351\202\275\202"
    "\337\201A\203\214\201[\203X\202\311\216Q\220\355\202\265\221\261\202\257\202\351\201B"
};
static char bio06[6][2048] = {
BIO_HEAD("Sex:Male Age:37\n")
    "Captain Falcon was the winner of the previous F-ZERO Grand Prix, an achievement"
    " that boosted his already high popularity even higher. Beyond racing, he is quite well-known as "
    "an extremely capable bounty hunter-just how many criminals he's brought in is unknown, but the n"
    "umber is said to be astronomic. Aside from the fact that he hails from Port Town, his past is a "
    "complete mystery. His mind and body are honed from the many battles he has survived, and there i"
    "s no challenge he can't overcome. ",
#if VERSION == VERSION_PAL
"Captain Falcon hat den letzten F-ZERO Grand Prix gewonnen. Dieser Erfolg hat seine bereits vorhandene Popula"
    "rit\344t noch gesteigert. Aber er ist \374ber den Rennsport hinaus auch als hochbegabter Kopfgeldj\344ger se"
    "hr bekannt. Die genaue Anzahl der von ihm verhafteten Verbrecher ist nicht bekannt, aber sie soll extrem hoc"
    "h sein. Au\337er der Tatsache, dass er von Port Town stammt, liegt seine Vergangenheit v\366llig im Dunkeln."
    " Sein Verstand und sein K\366rper sind von den unz\344hligen K\344mpfen derart trainiert, dass er jede Herau"
    "sforderung meistern kann.",
"Captain Falcon est le champion du dernier Grand Prix F-ZERO, un r\351sultat qui rendit sa cote de popularit"
    "\351 encore plus importante. En dehors des pistes, il est connu comme \351tant un chasseur de primes talentu"
    "eux et personne ne peut vraiment dire combien de criminels il a mis derri\350re les barreaux, mais ce nombre"
    " doit certainement \352tre astronomique. Bien qu'on sache qu'il vient de Port Town, le reste de son pass\351"
    " est un v\351ritable myst\350re. Son corps et son esprit sont aff\373t\351s par les nombreuses batailles aux"
    "quelles il a surv\351cu et il n'y a pas de d\351fi qu'il ne pourrait relever.",
"Captain Falcon fue el ganador del anterior Grand Prix de F-ZERO, un magn\355fico logro que dispar\363 sus ya"
    " grandes niveles de popularidad. Adem\341s de por su faceta de piloto, se le conoce por ser un cazarrecompen"
    "sas muy capaz; se ha perdido la cuenta del n\372mero de criminales que ha atrapado, pero se dice que se trat"
    "a de una cifra astron\363mica. No se sabe nada de su pasado, salvo que proviene de Port Town. Su mente y su "
    "cuerpo est\341n curtidos por las batallas que ha ganado y no hay reto que se le resista.",
"Captain Falcon ha vinto il precedente GP F-ZERO. Un'impresa, questa, che ha spinto ancora pi\371 in alto la "
    "sua gi\340 grande popolarit\340. Oltre a gareggiare, \350 famoso per essere un cacciatore di taglie estremam"
    "ente capace - s'ignora quanti criminali abbia consegnato alla giustizia, ma pare che la cifra sia astronomic"
    "a. Ad eccezione del suo luogo d'origine - Port Town, il suo passato \350 avvolto nel mistero. La sua mente e"
    "d il suo corpo sono temprati dalle molte battaglie a cui \350 sopravvissuto, e non c'\350 sfida che non ries"
    "ca a superare.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:37\215\316\n\221O\211\361\202\314\201uF-ZERO X \203O\203"
    "\211\203\223\203v\203\212\201v\202\305\203`\203\203\203\223\203s\203I\203\223\202\311\202\310"
    "\202\350\201A\202\263\202\347\202\311\220l\213C\202\252\217\343\217\270\202\265\202\275\201B\202"
    "\334\202\275\203X\203S\230r\202\314\203o\203E\203\223\203e\203B\201[\203n\203\223\203^\201[\201i"
    "\217\334\213\340\211\322\202\254\201j\202\306\202\265\202\304\202\340\227L\226\274\202\305\201A"
    "\225\337\202\334\202\246\202\275\210\253\220l\202\307\202\340\202\315\220\224\222m\202\352\202"
    "\310\202\242\201B\203|\201[\203g\203^\203E\203\223\217o\220g\202\306\202\242\202\244\202\261\202"
    "\306\210\310\212O\202\314\211\337\213\216\202\315\223\344\202\311\225\357\202\334\202\352\202"
    "\304\202\242\202\351\201B\223\372\201X\202\314\220\355\202\242\202\314\222\206\202\305\222b\202"
    "\246\202\312\202\251\202\352\202\275\223\367\221\314\202\306\220\270\220_\202\315\201A\202\307"
    "\202\361\202\310\215\242\223\357\202\360\202\340\217\346\202\350\211z\202\246\202\351\201B"
};
static char bio07[6][2048] = {
BIO_HEAD("Sex:Male Age:88\n")
    "Octoman is a representative of Takora, a planet currently at odds with the Milk"
    "y Way Space Federation. The confrontation between the Federation and Takora grows more long and "
    "drawn out by the day. The Takoraians are surrounded by enemies and are in a very unstable econom"
    "ic state. Due to this, Octoman wants to win the Grand Prix so that he can pay the education cost"
    "s of his children. He plans to contribute the rest of his earnings to the government of Takora t"
    "o give it hope for the future. ",
#if VERSION == VERSION_PAL
"Octoman ist ein Abgesandter des Planeten Takora, der momentan mit der Raumf\366deration der Milchstra\337e "
    "\374ber Kreuz liegt. Der Konflikt zwischen Takora und der Raumf\366deration der Milchstra\337e zieht sich be"
    "reits \374ber einen l\344ngeren Zeitraum hin und scheint endlos zu sein. Die Takoraner sind von Feinden umzi"
    "ngelt und ihre Wirtschaft steht auf wackeligen Beinen. Darum m\366chte Octoman den Grand Prix gewinnen, um m"
    "it dem Preisgeld das Schulsystem f\374r die Kinder auf Takora auszubauen. Den verbleibenden Betrag m\366chte"
    " er seiner Regierung \374berreichen, um dem Planeten eine Zukunft zu geben.",
"Octoman est un repr\351sentant de Takora, une plan\350te actuellement en conflit avec la F\351d\351ration de"
    " la Voie Lact\351e. La confrontation entre Takora et la F\351d\351ration remonte \340 longtemps et a atteint"
    " son paroxysme. Les Takoraians sont entour\351s d'ennemis et sont dans une situation \351conomique instable."
    " Pour cette raison, Octoman veut gagner le Grand Prix pour pouvoir subvenir aux besoins de ses enfants. Il p"
    "r\351voit de confier le reste de ses b\351n\351fices au gouvernement de Takora pour lui redonner confiance d"
    "ans le futur.",
"Octoman representa a Takora, un planeta que actualmente est\341 en conflicto con la Federaci\363n Espacial d"
    "e la V\355a L\341ctea. D\355a a d\355a prosigue el enfrentamiento y aumenta la tensi\363n entre Takora y la "
    "Federaci\363n. Los takorianos est\341n rodeados de enemigos y se encuentran en una precaria situaci\363n fin"
    "anciera. De ah\355 que Octoman quiera ganar el Grand Prix, ya que s\363lo as\355 podr\355a costear la educac"
    "i\363n de sus hijos. El resto del dinero lo entregar\355a al gobierno de Takora para aliviar en algo su dif"
    "\355cil situaci\363n.",
"Octoman \350 un rappresentante di Takora, un pianeta al momento in difficolt\340 con la Federazione Spaziale"
    " della Via Lattea. Il confronto fra la Federazione e Takora si fa ogni giorno pi\371 duro. I takoriani sono "
    "circondati da nemici e si trovano in una situazione economica incerta. Per questo Octoman intende vincere il"
    " Gran Premio, per offrire un'istruzione migliore ai suoi bambini. Vuole donare il resto del montepremi al go"
    "verno di Takora per regalare al suo pianeta la speranza di un futuro migliore.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:\225s\226\276\n\213\342\211\315\211F\222\210\230A\226M\202"
    "\306\221\316\227\247\202\265\202\304\202\242\202\351\230f\220\257\201u\203^\203R\203\211\201v"
    "\202\314\201u\203^\203R\203\211\220\257\220l\201v\221\343\225\\\201B\214\273\215\335\201A\230f"
    "\220\257\201u\203^\203R\203\211\201v\202\315\213\342\211\315\211F\222\210\230A\226M\202\306\202"
    "\314\215R\221\210\202\252\222\267\212\372\211\273\202\265\202\304\201A\216l\226\312\221^\211\314"
    "\202\314\217\363\221\324\202\311\202\240\202\350\201A\214o\215\317\223I\212\353\213@\202\311\222"
    "\307\202\242\215\236\202\334\202\352\202\304\202\242\202\351\201B\202\273\202\261\202\305\216"
    "\251\225\252\202\252\203O\203\211\203\223\203v\203\212\227D\217\237\202\360\202\265\202\304\201A"
    "\211\306\214v\202\360\210\263\224\227\202\265\202\304\202\242\202\351\216q\213\237\202\275\202"
    "\277\202\314\227{\210\347\224\357\202\306\201A\230f\220\257\201u\203^\203R\203\211\201v\202\314"
    "\226\276\202\351\202\242\226\242\227\210\202\314\202\275\202\337\220\255\225{\202\326\202\314"
    "\212\361\225t\213\340\202\360\211\322\202\254\217o\202\273\202\244\202\306\215l\202\246\202\304"
    "\202\242\202\351\201B\212\361\225t\213\340\202\305\201A\230f\220\257\201u\203^\203R\203\211\201v"
    "\202\311\201uF-ZERO\201v\203T\201[\203L\203b\203g\217\352\202\360\214\232\220\335\202\265\202"
    "\304\202\340\202\347\202\242\201A\212\317\214\365\213q\202\360\217W\202\337\201A\214o\215\317"
    "\225\234\213\273\202\263\202\271\202\346\202\244\202\306\214v\211\346\202\265\202\304\202\242"
    "\202\351\202\314\202\276\201B"
};
static char bio08[6][2048] = {
BIO_HEAD("Sex:Male Age:Unknown\n")
    "Mr. EAD is an android created by the mysterious development group EAD. His"
    " objective in this Grand Prix is to complete the final testing phase for his IQ and AI programmi"
    "ng. After his run on the last F-ZERO Grand Prix, he endured many trials-combat training, spy act"
    "ivities, college exams, and many others. If all of his capabilities function as calculated, ther"
    "e should be nothing that can keep him from winning the Grand Prix. His victory will signify the "
    "birth of a flawless android. ",
#if VERSION == VERSION_PAL
"Mr. EAD ist ein Androide, der von der geheimnisvollen Entwicklungsschmiede EAD entworfen wurde. Sein Ziel be"
    "i diesem Grand Prix ist die letzte Testphase, in der sein IQ und seine KI programmiertechnisch maximiert wer"
    "den, erfolgreich abzuschlie\337en. Nach seiner Teilnahme am letzten F-ZERO Grand Prix, nahm er viele Tests a"
    "uf sich, darunter Kampftraining, Spionageaktivit\344ten, Universit\344tspr\374fungen und viele mehr. Funktio"
    "nieren alle seine F\344higkeiten wie geplant, steht seinem Gewinn des Grand Prixs nichts im Wege. Sein Sieg "
    "w\344re die Geburt der unfehlbaren Androiden.",
"Mr. EAD est un andro\357de con\347u par le myst\351rieux groupe de d\351veloppement \351ponyme. Il participe"
    " au Grand Prix dans le cadre de la mise au point de son programme d'intelligence artificielle. En plus des c"
    "ourses, il subit de nombreux tests, tels des entra\356nements au combat, des activit\351s d'espionnage et de"
    " renseignement, des cours universitaires et bien d'autres choses encore. Si toutes ses capacit\351s fonction"
    "nent comme pr\351vu, rien ne pourra l'emp\352cher de gagner le Grand Prix. Sa victoire marquera alors la nai"
    "ssance du parfait andro\357de.",
"Mr. EAD es un androide creado por el misterioso grupo de desarrolladores conocido como EAD. Su objetivo en e"
    "ste Grand Prix es el de completar la \372ltima fase de pruebas de su CI e IA. Tras su \372ltima participaci"
    "\363n en el Grand Prix de F-ZERO, el androide ha superado muchas pruebas: entrenamiento de combate, activida"
    "des de espionaje y ex\341menes universitarios, entre otras. Si hace gala de la capacidad esperada, nada podr"
    "\355a evitar que ganase el Grand Prix. Su victoria marcar\355a el nacimiento del androide perfecto.",
"Mr. EAD \350 un androide creato dal misterioso gruppo di produzione EAD. Il suo obiettivo \350 vincere il pr"
    "ossimo GP per completare la fase finale delle prove di programmazione dei suoi\nQ.I. e I.A. Dopo l'ultimo Gr"
    "an Premio F-ZERO, si \350 sottoposto a molte prove - lotte di allenamento, attivit\340 spionistiche, esami s"
    "colastici e tanto altro ancora. Se tutto andr\340 secondo i calcoli, non dovrebbe esserci niente in grado di"
    " porsi fra lui e la vittoria del Gran Premio. Un suo successo significherebbe la presenza fra noi di un andr"
    "oide perfetto.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\225s\226\276 \224N\227\356:\225s\226\276\n\223\344\202\314\221g\220D\201uEAD"
    "\201v\202\311\202\346\202\301\202\304\212J\224\255\202\263\202\352\202\275\203A\203\223\203h\203"
    "\215\203C\203h\201B\215\241\211\361\202\314\203O\203\211\203\223\203v\203\212\216Q\220\355\202"
    "\314\226\332\223I\202\315\201A\224\336\202\314\224\\\227\315\203e\203X\203g\202\306\220l\215H"
    "\222m\224\\\202\314\203v\203\215\203O\203\211\203\200\202\360\215\305\217I\203`\203F\203b\203N"
    "\202\267\202\351\202\275\202\337\202\305\202\240\202\351\201B\221O\211\361\202\314\201uF-ZERO X "
    "\203O\203\211\203\223\203v\203\212\201v\210\310\214\343\202\340\201A\216\300\220\355\214P\227"
    "\373\201A\203X\203p\203C\212\210\223\256\201A\221\345\212w\216\363\214\261\202\310\202\307\227l"
    "\201X\202\310\216\216\227\373\202\311\222\247\202\334\202\271\202\304\202\253\202\275\201B\202"
    "\273\202\265\202\304\201A\202\273\202\314\227\315\202\252\223\226\217\211\202\314\227\\\222\350"
    "\222\312\202\350\224\255\212\366\202\263\202\352\202\352\202\316\201A\203\211\203C\203o\203\213"
    "\202\315\202\242\202\310\202\242\202\315\202\270\202\305\202\240\202\350\201A\203O\203\211\203"
    "\223\203v\203\212\202\305\227D\217\237\202\267\202\351\202\261\202\306\202\315\212\256\221S\226"
    "\263\214\207\202\310\203A\203\223\203h\203\215\203C\203h\202\252\222a\220\266\202\267\202\351"
    "\202\261\202\306\202\360\210\323\226\241\202\267\202\351\202\314\202\276\201B"
};
static char bio09[6][2048] = {
BIO_HEAD("Sex:Male Age:32\n")
    "McCloud is the leader of the flight squad Galaxy Dog" TEXT("", "s") ". He had his combat plane c"
    "onverted into an F-ZERO machine in order to compete in the Grand Prix. During peacetime there is"
    " very little work available, so McCloud has entered his second race in an attempt to take home t"
    "he big prize money. He is motivated to become the new champion by thoughts of his wife and young"
    " son, both of whom need his support. ",
#if VERSION == VERSION_PAL
"McCloud ist der Anf\374hrer der Flugeinheit Galaxy Dog. Er lie\337 seinen Kampfgleiter in einen F-ZERO Renng"
    "leiter umbauen, um am Grand Prix teilnehmen zu k\366nnen. Da er in Zeiten des Friedens eher unterbesch\344ft"
    "igt ist, nimmt er bereits zum zweiten Mal an den Rennen teil, um das Preisgeld einzustreichen. Seine Motivat"
    "ion der neue Champion zu werden, sch\366pft er aus den Gedanken an seine Frau und seinen Sohn, die beide sei"
    "ner Unterst\374tzung bed\374rfen.",
"McCloud est le leader de l'escouade a\351rienne Galaxy Dog. Son vaisseau de combat a \351t\351 modifi\351 po"
    "ur pouvoir participer au Grand Prix F-ZERO. Il a d\351cid\351 de consacrer tout le temps libre dont il dispo"
    "se en temps de paix pour participer \340 plus de courses F-ZERO et empocher ainsi les r\351compenses octroy"
    "\351es aux vainqueurs. Il ne fait pas \347a seulement pour subvenir aux besoins financiers de sa famille, ma"
    "is plut\364t pour devenir le seul et unique champion dans le c\276ur de sa femme et de son jeune fils.",
"McCloud es el l\355der del escuadr\363n a\351reo Galaxy Dog. Ha convertido su avi\363n de combate en una nav"
    "e F-ZERO para competir en el Grand Prix. En tiempos de paz hay poco trabajo para un mercenario, as\355 que M"
    "cCloud participa por segunda vez en la competici\363n con la esperanza de llevarse a casa el gran premio en "
    "met\341lico. Su b\372squeda de la gloria est\341 motivada principalmente porque su mujer y su hijo dependen "
    "de \351l.",
"McCloud \350 il comandante della squadra spaziale Galaxy Dog. Ha ottenuto che il suo aereo da combattimento "
    "fosse convertito in una vettura F-ZERO per poter competere nei GP. In tempo di pace il lavoro scarseggia, co"
    "s\354 McCloud si \350 iscritto al suo secondo campionato nel tentativo di fare cassa. Nella corsa alla vitto"
    "ria, lo sostiene il pensiero  di sua moglie e dei suoi figli, che hanno bisogno del suo aiuto.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:32\215\316\n\202\342\202\306\202\355\202\352\227V\214\202"
    "\221\340\201u\203M\203\203\203\211\203N\203V\201[\203h\203b\203O\201v\202\314\203\212\201[\203_"
    "\201[\201B\220\355\223\254\213@\202\360\201uF-ZERO\201v\203}\203V\203\223\202\311\211\374\221"
    "\242\202\265\202\304\216Q\220\355\202\265\202\304\202\242\202\351\201B\215\305\213\337\202\315"
    "\225\275\230a\202\311\202\310\202\301\202\304\202\337\202\301\202\253\202\350\216d\216\226\202"
    "\252\214\270\202\301\202\275\202\275\202\337\201A\201uF-ZERO\201v\203\214\201[\203X\202\314\215"
    "\202\212z\202\310\217\334\213\340\226\332\223\226\202\304\202\305\201A\215\241\211\361\202\340"
    "\221O\211\361\202\311\210\370\202\253\221\261\202\253\201A\203G\203\223\203g\203\212\201[\202"
    "\265\202\304\202\242\202\351\201B\211\234\202\263\202\361\202\306\227c\202\242\221\247\216q\202"
    "\252\202\250\202\350\201A\211\306\221\260\202\360\227{\202\244\202\275\202\337\202\311\202\340"
    "\201A\201u\215\241\211\361\202\261\202\273\202\315\201I\201v\202\306\203O\203\211\203\223\203v"
    "\203\212\227D\217\237\202\360\221_\202\301\202\304\202\242\202\351\201B"
};
static char bio10[6][2048] = {
BIO_HEAD("Sex:Male Age:7\n")
    "One of Billy's ancestors was a trained rocket pilot and the first monkey in spac"
    "e. Whether by genetic predisposition or not, Billy's ability as a pilot is truly exceptional, an"
    "d he's the first monkey to enter the F-ZERO Grand Prix. He was raised in a special lab where he "
    "was educated in human literacy and communication skills. The lab concurrently developed an F-ZER"
    "O racer suitable for a monkey and bestowed upon him the honor of piloting it in the Grand Prix. ",
#if VERSION == VERSION_PAL
"Einer von Billys Vorfahren war ein ausgebildeter Astronaut und der erste Affe im Weltraum. Ob durch seine Ge"
    "ne vorgegeben oder nicht, Billy ist ein hervorragender Pilot und er ist der erste Affe, der am F-ZERO Grand "
    "Prix teilnimmt. Er wuchs in einem speziellen Labor auf, wo er sowohl in menschlichem Lesen und Schreiben unt"
    "errichtet wurde als auch das Kommunizieren lernte. Gleichzeitig entwickelte dieses Labor den auf Affen zuges"
    "chnittenen F-ZERO Gleiter und \374bertrug Billy die Ehre, ihn im Grand Prix zu fliegen.",
"Un des anc\352tres de Billy est le premier singe \340 avoir voyag\351 dans l'espace. Que ce soit ou non par "
    "pr\351disposition g\351n\351tique, les capacit\351s de Billy \340 piloter sont vraiment exceptionnelles et f"
    "ont de lui le premier singe \340 participer au Grand Prix F-ZERO. Il fut \351lev\351 dans un laboratoire sp"
    "\351cial o\371 il suivit des cours de communication et de litt\351rature humaine. Simultan\351ment, le labor"
    "atoire pr\351parait un vaisseau de course adapt\351 \340 un primate et lui fit l'honneur de le choisir comme"
    " pilote de Grand Prix.",
"Uno de los antepasados de Billy fue entrenado como piloto de cohetes, siendo el primer mono lanzado al espac"
    "io. Ya sea por predisposici\363n gen\351tica o por alg\372n otro motivo, Billy posee una habilidad excepcion"
    "al como piloto, lo que le ha convertido en el primer simio que ha competido en el Grand Prix de F-ZERO. Fue "
    "criado en un laboratorio especial donde se le ense\361\363 a leer, escribir y comunicarse. De forma paralela"
    ", el laboratorio desarroll\363 una nave F-ZERO especialmente adaptada para \351l y le concedi\363 el honor d"
    "e pilotarla en el Grand Prix.",
"Uno degli antenati di Billy \350 stato un provetto pilota di razzi, nonch\351 la prima scimmia nello spazio."
    " Che sia per predisposizione o meno, l'abilit\340 di Billy come pilota \350 indiscutibile, ed \350 la prima "
    "scimmia ad iscriversi ad un GP F-ZERO. \310 stato allevato in uno speciale laboratorio dove ha appreso le ba"
    "si della comunicazione e del linguaggio umano. Contemporaneamente, il laboratorio ha costruito una vettura F"
    "-ZERO adatta ad una scimmia e gli ha conferito l'onore di pilotarla in un Gran Premio.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\227Y \224N\227\356:7\215\316\n\220\266\225\250\212w\217\343\202\352\202\301"
    "\202\253\202\306\202\265\202\275\203T\203\213\211\310\202\311\221\256\202\267\202\351\201B\224"
    "\336\202\314\221c\220\346\202\360\202\263\202\251\202\314\202\332\202\351\202\306\201A\203\215"
    "\203P\203b\203g\203p\203C\203\215\203b\203g\202\306\202\265\202\304\202\314\214P\227\373\202\360"
    "\216\363\202\257\202\304\217\211\202\337\202\304\211F\222\210\202\311\224\362\202\321\217o\202"
    "\265\202\275\203T\203\213\202\311\202\275\202\307\202\350\222\205\202\255\201B\202\273\202\314"
    "\221c\220\346\202\314\224\\\227\315\202\252\216\363\202\257\214p\202\252\202\352\202\304\202\242"
    "\202\351\202\314\202\251\201A\227D\202\352\202\275\221\200\217c\224\\\227\315\202\360\216\235"
    "\202\301\202\304\202\242\202\351\201B\201uF-MAX\203O\203\211\203\223\203v\203\212\201v\202\334"
    "\202\305\202\263\202\251\202\314\202\332\202\301\202\304\202\340\203T\203\213\202\314\216Q\220"
    "\355\202\315\216j\217\343\217\211\202\314\211\365\213\223\202\310\202\314\202\305\202\240\202"
    "\351\201B\220\266\202\334\202\352\202\275\202\306\202\253\202\251\202\347\201A\203}\203b\203h"
    "\203q\203q\211\310\212w\214\244\213\206\217\212\202\305\227l\201X\202\310\214P\227\373\202\360"
    "\216\363\202\257\202\304\202\253\202\275\224\336\202\315\201A\220l\212\324\202\314\214\276\227t"
    "\202\252\230b\202\271\202\351\202\346\202\244\202\311\202\310\202\350\201A\212\256\340\370\202"
    "\310\203R\203~\203\205\203j\203P\201[\203V\203\207\203\223\202\252\216\346\202\352\202\351\202"
    "\334\202\305\202\311\220\254\222\267\202\265\202\275\201B\202\273\202\265\202\304\201A\203}\203b"
    "\203h\203q\203q\211\310\212w\214\244\213\206\217\212\202\252\212J\224\255\202\265\202\275\203T"
    "\203\213\202\305\202\340\217\346\202\352\202\351\201uF-ZERO\201v\203}\203V\203\223\221\346\202P"
    "\215\206\202\314\220\352\221\256\203p\203C\203\215\203b\203g\202\306\202\265\202\304\201A\203"
    "\214\201[\203X\202\311\216Q\220\355\202\265\202\304\202\242\202\351\201B"
};
static char bio11[6][2048] = {
BIO_HEAD("Sex:Female Age:30\n")
    "Kate is the megastar singer who was chosen to sing at the opening ceremonies "
    "of the past several F-ZERO Grand Prix races. Her fans are wild about her powerful dance moves an"
    "d soulful vocals. Completely allured by the extreme speed of the race, Kate chose to pursue F-ZE"
    "RO racing rather than continue furthering her musical career. Taking full advantage of her sense"
    " of rhythm and athleticism, she plans to run a rambunctious race. ",
#if VERSION == VERSION_PAL
"Kate ist als S\344ngerin ein Megastar und trat bei den Er\366ffnungszeremonien der letzten F-ZERO Grand Prix"
    "s auf. Ihre Fans flippen bei ihrem dynamischen Tanzstil und ihrer Soulstimme v\366llig aus. Da sie der Gesch"
    "windigkeit des F-ZERO Grand Prix verfallen ist, hat sie sich entschieden, ihre musikalische Karriere an den "
    "Nagel zu h\344ngen und sich einen Renngleiter zuzulegen. Unter Ausnutzung ihres Rhythmusgef\374hls und ihrer"
    " athletischen F\344higkeiten liebt sie es, ein wildes Rennen zu f\374hren.",
"Kate est la chanteuse archic\351l\350bre qui avait \351t\351 choisie dans le pass\351 pour les c\351r\351mon"
    "ies d'ouverture de plusieurs courses de Grand Prix F-ZERO. Tous ses fans connaissent sa chor\351graphie et l"
    "es paroles de ses chansons par c\276ur. Tr\350s attir\351e par la vitesse extr\352me des courses, Kate a cho"
    "isi de se consacrer au Grand Prix plut\364t que de continuer sa carri\350re de chanteuse. En tirant avantage"
    " de son physique d'athl\350te et de son sens du rythme, elle compte bien donner du fil \340 retordre \340 se"
    "s adversaires.",
"Kate es la estrella de la canci\363n que fue elegida para actuar en la ceremonia de inauguraci\363n de los a"
    "nteriores Grand Prix de F-ZERO. Sus seguidores admiran particularmente sus poderosos pasos de baile y su voz"
    " cargada de sentimiento. Kate, completamente seducida por la velocidad de esta competici\363n, ha decidido p"
    "robar suerte en el Grand Prix de F-ZERO en lugar de continuar con su carrera musical. Aprovechando al m\341x"
    "imo su buena forma f\355sica y su sentido del ritmo, planea dar el do de pecho como piloto.",
"Kate \350 la megastar scelta per cantare alle precedenti cerimonie d'apertura dei Gran Premi F-ZERO. I fan v"
    "anno pazzi per la sua voce profonda e per il suo coinvolgente modo di ballare. Rapita completamente dalla ve"
    "locit\340 estrema delle corse, Kate ha scelto di proseguire a gareggiare in F-ZERO abbandonando la sua carri"
    "era musicale. Approfittando dell'innato senso del ritmo e della sua perfetta forma fisica, dar\340 sicuramen"
    "te spettacolo nelle prossime gare.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\217\227 \224N\227\356:30\215\316\n\211\337\213\216\220\224\211\361\201A\201uF-"
    "ZERO\201v\212J\211\357\216\256\202\305\203I\201[\203v\203j\203\223\203O\203\\\203\223\203O\202"
    "\360\211\314\202\301\202\275\202\261\202\306\202\340\202\240\202\351\222\264\220l\213C\211\314"
    "\216\350\201B\214\203\202\265\202\242\203_\203\223\203X\202\306\224\227\227\315\202\240\202\351"
    "\211\314\220\272\202\305\201A\221\275\202\255\202\314\220l\201X\202\360\226\243\227\271\202\265"
    "\202\304\202\242\202\351\201B\201uF-ZERO\201v\202\360\212\317\220\355\202\265\221\261\202\257"
    "\201A\202\273\202\314\213\311\214\300\202\314\203X\203s\201[\203h\202\311\212\256\221S\202\311"
    "\226\243\202\271\202\347\202\352\202\304\202\265\202\334\202\301\202\275\224\336\217\227\202\315"
    "\211\314\202\244\202\261\202\306\202\346\202\350\202\340\201A\201uF-ZERO\201v\203p\203C\203\215"
    "\203b\203g\202\306\202\265\202\304\221\226\202\351\202\261\202\306\202\360\221I\202\361\202\276"
    "\201B\202\273\202\314\227\336\202\334\202\352\202\310\203\212\203Y\203\200\212\264\202\306\211^"
    "\223\256\220_\214o\202\360\220\266\202\251\202\265\202\304\201A\211\337\215\223\202\310\203\214"
    "\201[\203X\202\311\222\247\202\336\201B"
};
static char bio12[6][2048] = {
BIO_HEAD("Sex:Male Age:Unknown\n")
    "Zoda is in a long dispute with the hero of justice, Super Arrow. He has al"
    "so been marked by Captain Falcon, and once was almost captured for his bounty. Zoda's crazed ten"
    "dencies come from a special device that pumps adrenaline and dopamine into his body. He enters t"
    "he Grand Prix races to raise funding for his sinister plots, and during this latest race, he pla"
    "ns to take out anyone who dares interfere with his master plan. ",
#if VERSION == VERSION_PAL
"Zoda befindet sich seit langem mit dem Helden der Gerechtigkeit, Super Arrow, im Streit. Auch Captain Falcon"
    " hat ihn auf seine schwarze Liste gesetzt und ihn sich einmal fast wegen des Kopfgeldes geschnappt. Zodas wa"
    "hnsinnige Anf\344lle werden von einem speziellen Ger\344t, das Adrenalin und Dopamine in seinen K\366rper pu"
    "mpt, ausgel\366st. Er nimmt am Grand Prix teil, um an Geld f\374r seine d\374steren Pl\344ne zu gelangen. F"
    "\374r sein j\374ngstes Rennen plant er, jeden auszuschalten, der sich seinem Meisterplan in den Weg stellt.",
"Zoda est sans cesse en conflit avec Super Arrow, le h\351ros de la justice. Il a \351galement eu affaire "
    "\340 Captain Falcon et a d\351j\340 failli \352tre arr\352t\351 pour la prime promise contre sa capture. Son"
    " comportement psychotique est d\373 \340 l'appareil sp\351cial lui injectant directement dans le corps des d"
    "oses de dopamine et d'adr\351naline. Il participe aux courses dans le but de collecter suffisamment d'argent"
    " pour r\351aliser son plan machiav\351lique et compte bien se d\351barrasser d\351finitivement de quiconque "
    "se mettra en travers de sa route.",
"Hace tiempo que Zoda y el gran defensor de la justicia, Super Arrow, son enemigos. Tambi\351n figura en la l"
    "ista de Captain Falcon, quien casi lo captur\363 una vez para hacerse con la suculenta recompensa ofrecida p"
    "or su cabeza. Los arrebatos psic\363ticos de Zoda est\341n provocados por un mecanismo especial que bombea a"
    "drenalina y dopamina en su organismo. Toma parte en el Grand Prix para conseguir fondos con los que financia"
    "r sus siniestros planes y, durante \351sta, su \372ltima carrera, piensa llevarse por delante a todos aquell"
    "os que puedan interferir con su genial plan.",
"Zoda si scontra da tempo con l'eroe della giustizia, Super Arrow. Anche Captain Falcon l'ha preso di mira, e"
    "d una volta l'ha quasi catturato. La folle esaltazione di Zoda deriva da uno speciale meccanismo che pompa a"
    "drenalina e dopamina nel suo corpo. Partecipa alle corse del Gran Premio per finanziare i suoi oscuri piani,"
    " e in queste gare \350 deciso ad eliminare chiunque gli si metta fra i piedi.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:\225s\226\276\n\222n\213\205\220\252\225\236\202\360\202"
    "\340\202\255\202\353\202\336\210\253\202\314\211\366\220l\201B\220\263\213`\202\314\226\241\225"
    "\373\203X\201[\203p\201[ \203A\203\215\201[\202\306\215R\221\210\202\360\214J\202\350\215L\202"
    "\260\202\304\202\242\202\351\201B\202\334\202\275\217\334\213\340\216\361\202\311\202\310\202"
    "\301\202\304\202\242\202\351\202\314\202\305\201A\203L\203\203\203v\203e\203\223 \203t\203@\203"
    "\213\203R\203\223\202\311\202\340\226\332\202\360\202\302\202\257\202\347\202\352\201A\212\353"
    "\202\244\202\255\225\337\202\334\202\350\202\273\202\244\202\311\202\310\202\301\202\275\211\337"
    "\213\216\202\340\202\240\202\351\201B\203A\203h\203\214\203i\203\212\203\223\202\342\203h\201["
    "\203p\203~\203\223\202\310\202\307\202\314\223\340\225\252\224\345\225\250\216\277\202\360\210"
    "\323\202\314\202\334\202\334\202\311\221\235\225\235\202\305\202\253\202\351\221\225\222u\202"
    "\360\202\302\202\257\202\304\201A\203N\203\214\203C\203W\201[\203p\203\217\201[\202\360\224\255"
    "\212\366\202\267\202\351\201B\201uF-ZERO\201v\202\311\202\315\201A\222n\213\205\220\252\225\236"
    "\214v\211\346\202\314\216\221\213\340\217W\202\337\202\314\202\275\202\337\216Q\220\355\202\265"
    "\202\304\202\242\202\351\201B\202\302\202\242\202\305\202\311\216\251\225\252\202\314\222n\213"
    "\205\220\252\225\236\202\360\226W\212Q\202\267\202\351\216\327\226\202\216\322\202\275\202\277"
    "\202\360\203T\201[\203L\203b\203g\217\343\202\305\216\226\214\314\202\347\202\271\202\304\226"
    "\225\216E\202\265\202\346\202\244\202\306\215l\202\246\202\304\202\242\202\351\201B"
};
static char bio13[6][2048] = {
BIO_HEAD("Sex:Male Age:19\n")
    "Jack is a former pop-group member who set the entertainment industry on fire by"
    " pursuing his dream to become an F-ZERO pilot, and he now wins the hearts of many female fans on"
    " the F-ZERO scene. Any merchandise bearing Jack's face is an instant sellout. While most people "
    "speak only of his good looks and popularity, his racing skills are also worthy of comment. ",
#if VERSION == VERSION_PAL
"Jack war Mitglied in einer Popgruppe und versetzte die Unterhaltungsbranche in Verz\374ckung, als er bekannt"
    " gab, dass er sich seinen Traum, ein F-ZERO Pilot zu werden, erf\374llt. Seitdem erobert er die Herzen der w"
    "eiblichen F-ZERO Fans. Jeder Merchandise-Artikel mit Jacks Konterfei ist im Nu ausverkauft. W\344hrend die m"
    "eisten nur von seinem guten Aussehen und seiner Popularit\344t sprechen, sind seine F\344higkeiten als Rennf"
    "ahrer durchaus erw\344hnenswert.",
"Jack est un ancien membre d'un groupe de pop qui surprit toute l'industrie du disque lorsqu'il d\351cida de "
    "devenir pilote de course F-ZERO. Il a depuis conquis le c\276ur de nombreuses fans de F-ZERO \340 travers le"
    " monde. N'importe quel article frapp\351 de son visage est vou\351 \340 tomber rapidement en rupture de stoc"
    "k. Les gens pr\351f\350rent souvent s'attarder sur sa popularit\351 et sur son physique, alors que ses talen"
    "ts de pilote ne sont pourtant plus \340 d\351montrer.",
"Jack es un antiguo miembro de un grupo de pop que dej\363 plantada a la industria discogr\341fica para cumpl"
    "ir su sue\361o de convertirse en un piloto de F-ZERO. Ahora enamora a todas las seguidoras de F-ZERO y cualq"
    "uier producto que luzca la cara de Jack se vende en un tiempo r\351cord. Aunque mucha gente s\363lo habla de"
    " su gran atractivo y su popularidad, se trata igualmente de un buen piloto.",
"Jack \350 un ex membro di un gruppo pop. Ha sconvolto l'industria discografica inseguendo il sogno di divent"
    "are un pilota di F-ZERO - ora conquista i cuori di molte delle sue fan dal palcoscenico di F-ZERO. Qualunque"
    " oggetto che mostri la sua figura diventa immediatamente un successo. Nonostante molti parlino solo del suo "
    "bell'aspetto o della sua popolarit\340, \350 giusto citare anche le sue abilit\340 di guida di tutto rispett"
    "o.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:19\215\316\n\214\263\220l\213C\203A\203C\203h\203\213\203O"
    "\203\213\201[\203v\202\314\203\201\203\223\203o\201[\202\276\202\301\202\275\202\252\201A\221"
    "\345\202\314\201uF-ZERO\201v\203t\203@\203\223\202\276\202\301\202\275\202\275\202\337\201A\214|"
    "\224\\\212E\202\360\202\267\202\256\202\311\210\370\221\336\202\265\202\304\201A\201uF-ZERO\201v"
    "\203p\203C\203\215\203b\203g\202\314\223\271\202\360\226\332\216w\202\265\202\275\201B\202\273"
    "\202\265\202\304\214\273\215\335\201A\217\227\220\253\203t\203@\203\223\202\311\224M\213\266\223"
    "I\202\311\216x\216\235\202\263\202\352\202\304\202\242\202\351\201uF-ZERO\201v\212E\202\314\203A"
    "\203C\203h\203\213\202\306\202\310\202\301\202\304\202\242\202\351\201B\212e\211\357\217\352\202"
    "\305\224\204\202\347\202\352\202\351\224\336\202\314\212\347\216\312\220^\223\374\202\350\203O"
    "\203b\203Y\202\315\224\204\202\350\220\330\202\352\221\261\217o\202\305\201A\223\374\216\350\202"
    "\315\224\361\217\355\202\311\215\242\223\357\202\347\202\265\202\242\201B\202\273\202\314\202"
    "\275\202\337\230b\221\350\202\315\201A\202\273\202\314\203A\203C\203h\203\213\223I\220l\213C\202"
    "\276\202\257\202\311\217W\222\206\202\265\202\252\202\277\202\276\202\252\201A\201uF-ZERO\201v"
    "\203p\203C\203\215\203b\203g\202\306\202\265\202\304\202\314\216\300\227\315\202\311\202\315\212"
    "m\202\251\202\310\202\340\202\314\202\252\202\240\202\350\201A\227D\217\237\214\363\225\342\202"
    "\311\213\223\202\260\202\347\202\352\202\351\202\306\202\253\202\340\202\240\202\351\201B"
};
static char bio14[6][2048] = {
BIO_HEAD("Sex:Male Age:9\n")
    "Utilizing advanced bio" TEXT("", "-") "technologies, Bio Rex was created from a fossilized dinosa"
    "ur egg. Genetic design allowed for the development of higher brain functions equivalent to that "
    "of a human, but as a carnivorous predator, he is still as aggressive as Pico. He first entered t"
    "he Grand Prix to prove his superiority over humans, but this time around he has entered to satis"
    "fy his ravenous appetite for mammoth ribs. ",
#if VERSION == VERSION_PAL
"Durch den Einsatz von neuesten Bio-Technologien ist es gelungen, Bio Rex aus einem versteinerten Dinosaurier"
    "ei zum Leben zu erwecken. Das genetische Design lie\337 h\366her entwickelte Gehirnfunktionen zu, die denen "
    "eines Menschen entsprechen. Da Bio Rex aber dennoch ein fleischfressendes Raubtier ist, liegt sein Aggressio"
    "nslevel auf derselben Stufe wie Picos. Zun\344chst nahm er am Grand Prix teil, um seine Vormachtstellung geg"
    "en\374ber dem Menschen zu manifestieren, aber mittlerweile nimmt er teil, um seinen gewaltigen Hunger auf Ma"
    "mmutrippchen zu stillen. ",
"Bio Rex a \351t\351 cr\351\351 depuis un \276uf de dinosaure fossilis\351 gr\342ce \340 des biotechnologies "
    "tr\350s avanc\351es. Des am\351liorations g\351n\351tiques lui ont donn\351 des fonctions c\351r\351brales "
    "\351quivalentes \340 celles d'un \352tre humain. Mais ses origines de pr\351dateur lui conf\350rent un compo"
    "rtement aussi agressif que celui de Pico. Il prit tout d'abord part au Grand Prix pour prouver sa sup\351rio"
    "rit\351 sur la race humaine, mais d\351sormais, il semble que ce soit surtout pour combler son f\351roce app"
    "\351tit de c\364tes de mammouth.",
"Bio Rex fue creado a partir de un huevo de dinosaurio fosilizado utilizando las m\341s avanzadas t\351cnicas"
    " de experimentaci\363n biol\363gica. Gracias a los milagros de la ingenier\355a gen\351tica, ha desarrollado"
    " su capacidad cerebral hasta equipararla a la de los humanos, aunque, debido a su naturaleza de predador car"
    "n\355voro, es tan agresivo como Pico. La primera vez que tom\363 parte en el Grand Prix quer\355a demostrar "
    "su superioridad sobre los humanos, pero ahora s\363lo lo hace para saciar su inagotable apetito por las cost"
    "illas de mam\355fero.",
"Bio Rex \350 stato creato da un uovo di dinosauro fossilizzato, sfruttando biotecnologie all'avanguardia. L'"
    "ingegneria genetica ha permesso lo sviluppo di un cervello superiore dalle funzioni pari a quelle umane. Tut"
    "tavia, essendo un predatore carnivoro, la sua aggressivit\340 \350 ancora molto alta, almeno pari a quella d"
    "i Pico. La prima volta che ha partecipato ad un GP voleva dimostrare la sua superiorit\340 rispetto agli uma"
    "ni; questa volta per\362, si \350 iscritto per soddisfare il suo vorace desiderio di costolette di mammut.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\225s\226\276 \224N\227\356:9\215\316\n\203o\203C\203I\203e\203N\203m\203\215"
    "\203W\201[\202\311\202\346\202\301\202\304\227\221\202\314\211\273\220\316\202\251\202\347\221h"
    "\202\301\202\275\213\260\227\263\201B\202\275\202\276\202\265\214\244\213\206\216\322\202\252"
    "\213\260\227\263\202\252\226\305\202\321\202\270\202\311\220i\211\273\202\265\221\261\202\257"
    "\202\275\217\352\215\207\202\360\221z\222\350\202\265\202\304\201A\215\304\220\266\202\267\202"
    "\351\215\333\202\311DNA\221\200\215\354\202\360\211\301\202\246\202\351\202\261\202\306\202\311"
    "\202\346\202\350\201A\220l\212\324\225\300\202\335\202\314\223\252\224]\202\360\216\235\202\302"
    "\202\311\216\212\202\301\202\275\201B\202\273\202\265\202\304\223\367\220H\213\260\227\263\202"
    "\252\216\235\202\301\202\304\202\242\202\351\226{\224\\\202\310\202\314\202\251\201A\203s\203R"
    "\202\311\225C\223G\202\267\202\351\202\331\202\307\224\361\217\355\202\311\215U\214\202\223I\202"
    "\310\220\253\212i\202\305\202\240\202\351\201B\221O\211\361\202\315\216\251\202\347\202\360\220"
    "\266\202\335\217o\202\265\202\275\220l\212\324\202\311\222\247\220\355\202\267\202\351\202\275"
    "\202\337\202\276\202\301\202\275\202\252\201A\215\241\211\361\202\315\221\345\215D\225\250\202"
    "\305\202\240\202\351\223\367\202\360\216v\202\244\221\266\225\252\220H\202\327\202\351\202\306"
    "\202\242\202\244\227~\226]\202\360\226\236\202\275\202\267\202\275\202\337\202\311\201A\201uF-ZE"
    "RO GX \203O\203\211\203\223\203v\203\212\201v\202\311\216Q\220\355\202\265\202\275\201B\227D\217"
    "\237\202\265\202\275\202\347\201A\202\273\202\314\217\334\213\340\202\305\211F\222\210\202\314"
    "\202\240\202\347\202\344\202\351\223\367\202\360\224\203\202\242\220\350\202\337\202\351\202\302"
    "\202\340\202\350\202\347\202\265\202\242\201B\202\334\202\275\220\342\226\305\202\265\202\275"
    "\203}\203\223\203\202\203X\202\360\225\234\212\210\202\263\202\271\202\351\214\244\213\206\202"
    "\360\215s\202\301\202\304\201A\215\234\225t\202\253\202\314\203}\203\223\203\202\203X\223\367"
    "\202\360\220H\202\327\202\351\226\262\202\340\216\235\202\301\202\304\202\242\202\351\202\346"
    "\202\244\202\276\201B"
};
static char bio15[6][2048] = {
BIO_HEAD("Sex:Male Age:241\n")
    "The Skull was once the greatest driver in the F-MAX Grand Prix, a competition "
    "that predates the coming of F-ZERO by some 200 years. Thanks to the inexplicable powers of scien"
    "ce and black magic, he has returned to this world to compete once again. With his remarkable tec"
    "hnique and decision-making powers, he now has a chance to extend his legacy into a new generatio"
    "n. ",
#if VERSION == VERSION_PAL
"The Skull galt einst als der beste Fahrer im F-MAX Grand Prix, einer Rennserie, die als Vorl\344ufer des F-Z"
    "ERO Grand Prixs vor circa 200 Jahren stattfand. Dank der unerkl\344rlichen M\344chte von Forschung und schwa"
    "rzer Magie, kehrte er auf diese Welt zur\374ck, um noch einmal an den Rennen teilzunehmen. Aufgrund seiner a"
    "u\337ergew\366hnlichen Technik und seiner Entschlossenheit, hat er nun erneut die Chance, sein Erbe auf die "
    "neue Generation auszudehnen.",
"The Skull \351tait autrefois le meilleur pilote de Grand Prix F-MAX, une comp\351tition ayant exist\351 200 "
    "ans avant le F-ZERO. Gr\342ce aux pouvoirs inexplicables de la science et de la magie noire, il est de retou"
    "r dans notre monde pour courir une fois de plus. Avec sa formidable ma\356trise et sa capacit\351 de r\351ac"
    "tion, il a maintenant la possibilit\351 de prouver sa supr\351matie \340 une nouvelle g\351n\351ration.",
"The Skull fue el mejor piloto del Grand Prix de F-MAX, la competici\363n que precedi\363 a F-ZERO hace unos "
    "200 a\361os. Los inexplicables poderes de la ciencia y la magia negra le han permitido regresar para competi"
    "r una vez m\341s. Dotado de una excelente t\351cnica y una extraordinaria habilidad para tomar siempre la de"
    "cisi\363n correcta, The Skull tiene una vez m\341s la oportunidad de ser el mejor.",
"The Skull \350 stato uno dei pi\371 grandi corridori del Gran Premio F-MAX, una competizione che ha precedut"
    "o l'avvento di F-ZERO di circa 200 anni. Grazie un' arcana commistione di scienza e magia, \350 tornato al m"
    "ondo per competere ancora una volta. Con la sua incredibile tecnica e i suoi decisivi poteri, ha ora la poss"
    "ibilit\340 di perpetuare la sua supremazia anche nella nuova era.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:241\215\316\n\201uF-ZERO\201v\202\314\221O\220g\202\305\202"
    "\240\202\351\201uF-MAX\203O\203\211\203\223\203v\203\212\201v\202\311\202\250\202\242\202\304"
    "\220\224\201X\202\314\213L\230^\202\360\216c\202\265\202\275200\224N\210\310\217\343\221O\202"
    "\311\212\210\226\364\202\265\202\275\223`\220\340\202\314\203p\203C\203\215\203b\203g\201B\211"
    "\310\212w\202\306\215\225\226\202\217p\202\314\227\315\202\311\202\346\202\350\214\273\220\242"
    "\202\311\225\234\212\210\202\265\201A\201uF-ZERO\201v\203p\203C\203\215\203b\203g\202\306\202"
    "\265\202\304\201A\221O\211\361\202\314\201uF-ZERO X \203O\203\211\203\223\203v\203\212\201v\202"
    "\346\202\350\203Q\203X\203g\216Q\220\355\202\265\202\304\202\242\202\351\201B\202\273\202\314"
    "\221\354\211z\202\265\202\275\203e\203N\203j\203b\203N\202\306\213\354\202\257\210\370\202\253"
    "\202\315\201A\201uF-ZERO\201v\203\214\201[\203X\202\311\202\250\202\242\202\304\202\340\217\\"
    "\225\252\222\312\202\266\202\351\202\340\202\314\202\305\202\240\202\350\201A\201uF-ZERO\201v"
    "\202\314\203X\203s\201[\203h\202\311\202\340\202\267\202\301\202\251\202\350\212\265\202\352\202"
    "\275\215\241\211\361\202\315\201A\220V\202\275\202\310\202\351\223`\220\340\202\360\215\217\202"
    "\335\202\273\202\244\202\310\220\250\202\242\202\305\202\240\202\351\201B"
};
static char bio16[6][2048] = {
BIO_HEAD("Sex:Male Age:36\n")
    "Antonio was the right-hand man of Samurai Goroh, but Goroh betrayed and abandon"
    "ed him into the hands of the Galactic Space Allies. After his release, he became a solo bandit, "
    "and now his only purpose in life is to have his revenge on Goroh, ideally in front of millions o"
    "f fans on the F-ZERO circuit. ",
#if VERSION == VERSION_PAL
"Antonio war die rechte Hand von Samurai Goroh, aber Goroh hat ihn verraten und \374berlie\337 ihn den Galakt"
    "ischen Weltraumalliierten. Nach seiner Freilassung wurde er ein einzelg\344ngerischer Bandit und sein einzig"
    "er Lebensinhalt ist, sich an Goroh, am besten vor den Augen von Millionen F-ZERO Zuschauern, zu r\344chen.",
"Antonio \351tait le bras droit de Samurai Goroh, mais celui-ci le trahit et l'abandonna aux mains de l'Allia"
    "nce Galactique. A sa lib\351ration, il devint un bandit solitaire et son seul but est d'obtenir sa vengeance"
    " sur Goroh... si possible devant les millions de fans du Grand Prix F-ZERO.",
"Antonio era la mano derecha de Samurai Goroh, pero \351ste le traicion\363, haci\351ndolo caer en manos de l"
    "os Aliados Espaciales Gal\341cticos. Tras su puesta en libertad, se convirti\363 en un bandido solitario. Ah"
    "ora, su \372nico objetivo en la vida es vengarse de Goroh, preferentemente delante de los millones de seguid"
    "ores del circuito de F-ZERO.",
"Antonio era il braccio destro di Samurai Goroh, ma Goroh l'ha tradito e abbandonato nelle braccia dell'Allea"
    "nza Galattica. Dopo il rilascio, \350 divenuto un bandito solitario, ed ora il suo unico scopo nella vita "
    "\350 di vendicarsi di Goroh, possibilmente di fronte a milioni di persone su un circuito F-ZERO.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:36\215\316\n\202\251\202\302\202\304\203T\203\200\203\211"
    "\203C \203S\203\215\201[\202\314\211E\230r\202\306\202\265\202\304\211F\222\210\223\220\221\257"
    "\222c\202\305\223\255\202\242\202\304\202\242\202\275\201B\202\265\202\251\202\265\203S\203\215"
    "\201[\202\314\227\240\220\330\202\350\202\311\202\346\202\301\202\304\201A\202P\220l\202\276\202"
    "\257\213\342\211\315\211F\222\210\230A\226M\202\311\221\337\225\337\202\263\202\352\202\304\202"
    "\265\202\334\202\244\201B\222\246\226\360\202\360\216\363\202\257\202\275\202\252\201A\211\374"
    "\220S\202\267\202\351\202\261\202\306\202\310\202\255\217o\217\212\202\265\202\275\224\336\202"
    "\315\210\352\225C\230T\202\314\223\220\221\257\202\306\202\310\202\350\201A\203S\203\215\201["
    "\202\326\202\314\225\234\217Q\202\276\202\257\202\360\215l\202\246\202\304\220\266\202\253\202"
    "\304\202\250\202\350\201A\221\345\220\250\202\314\201uF-ZERO\201v\203t\203@\203\223\202\252\214"
    "\251\202\302\202\337\202\304\202\242\202\351\203\214\201[\203X\202\305\222@\202\253\202\314\202"
    "\337\202\265\201A\220\324\202\301\222p\202\360\202\251\202\251\202\271\202\346\202\244\202\306"
    "\215l\202\246\202\304\202\242\202\351\201B"
};
static char bio17[6][2048] = {
BIO_HEAD("Sex:Male Age:30\n")
    "Beastman became a beast hunter after a nasty encounter with a gigantic crocodil"
    "e on the planet White" TEXT(". A", "-a") "fter surviving the ordeal, he decided that he wanted to protect people f"
    "rom such dangerous creatures. He is actually quite shy and in order to keep his bashful nature f"
    "rom being discovered, he adorned himself in the imposing outfit of a dinosaur. Before long, due "
    "to his heroic deeds and growing popularity, he became known as the Beastman. Having dealt with a"
    "ll the beasts on his own planet, he entered the F-ZERO X Grand Prix for promotional reasons. The"
    "re, he met Bio Rex for the first time, and knowing the creature was competing, he made a vow to "
    "protect the other pilots and crowd from such a dangerous beast. ",
#if VERSION == VERSION_PAL
"Beastman entschloss sich, J\344ger zu werden, nachdem er eine b\366se Begegnung mit einem Riesenkrokodil auf"
    " dem Planeten White hatte. Nachdem er diese Begegnung \374berlebt hatte, wollte er die Menschen vor solch ge"
    "f\344hrlichen Tieren sch\374tzen. Er ist eigentlich recht sch\374chtern und damit dies niemand entdeckt, ver"
    "kleidet er sich mit einem imposanten Dinosaurierkost\374m. Schon bald wurde er aufgrund seiner Heldentaten u"
    "nd wachsenden Popularit\344t als Beastman bekannt. Nachdem er mit allen gef\344hrlichen Tieren auf seinem Pl"
    "aneten zu tun hatte, entschied er sich aus Werbegr\374nden f\374r eine Teilnahme am F-ZERO Grand Prix. Dort "
    "traf er zum ersten Mal auf Bio Rex. Als er erfuhr, dass Bio Rex auch teilnehmen w\374rde, hat Beastman gesch"
    "woren, die anderen Teilnehmer und die Zuschauer vor diesem gef\344hrlichen Tier zu besch\374tzen.",
"Beastman est devenu un chasseur de cr\351atures apr\350s sa rencontre avec un crocodile gigantesque sur la p"
    "lan\350te White. Apr\350s cet affrontement qui faillit lui co\373ter la vie, il d\351cida qu'il se devait de"
    " prot\351ger les gens contre de tels monstres. Il est en r\351alit\351 d'un caract\350re plut\364t timide et"
    " utilise son impressionnant costume de dinosaure pour cacher ce trait de caract\350re que certains pourraien"
    "t qualifier de faiblesse. Tr\350s rapidement, les gens commenc\350rent \340 l'appeler Beastman \340 cause de"
    " ses nombreux faits h\351ro\357ques et de sa popularit\351 croissante. S'\351tant d\351barrass\351 de tous l"
    "es monstres de sa plan\350te, il rejoignit le Grand Prix F-ZERO pour des raisons purement promotionnelles. C"
    "'est l\340 qu'il rencontra Bio Rex pour la premi\350re fois et qu'il fit le serment de prot\351ger le reste "
    "des pilotes et le public de cette dangereuse cr\351ature.",
"Beastman se convirti\363 en cazador tras un desagradable encuentro con un cocodrilo gigante en el planeta Wh"
    "ite. Despu\351s de sobrevivir a aquel percance, decidi\363 dedicar su vida a proteger a la gente de estas pe"
    "ligrosas criaturas. En realidad se trata de una persona bastante t\355mida, lo que trata de ocultar vistiend"
    "o un imponente traje de dinosaurio. Al poco tiempo, gracias a sus heroicas haza\361as y creciente popularida"
    "d, empez\363 a ser conocido como Beastman. Una vez hubo acabado con todas las bestias de su planeta natal, d"
    "ecidi\363 participar en el Grand Prix de F-ZERO X para promocionarse. All\355 conoci\363 a Bio Rex y, al sab"
    "er que iba a competir, jur\363 solemnemente proteger a los otros pilotos y a los espectadores de tan peligro"
    "so ser.",
"Beastman divenne un cacciatore dopo un brutto incontro con un coccodrillo gigante sul pianeta White. Sopravv"
    "issuto alla prova, decise che doveva proteggere la gente da queste tremende creature. \310 molto timido, e p"
    "er tenere nascosto questo tratto del suo carattere, ha scelto di indossare la pelle di un dinosauro. Non ci "
    "volle molto, perch\351 grazie ai suoi atti eroici e alla sua crescente popolarit\340, inizi\362 a essere con"
    "osciuto come Beastman. Dopo aver sistemato tutte le fiere del suo pianeta, si iscrisse al GP F-ZERO X per mo"
    "tivi d'immagine. L\340 incontr\362 Bio Rex per la prima volta, e avendo saputo che la creatura era un suo av"
    "versario, giur\362 di proteggere gli spettatori e gli altri piloti da una bestia tanto terribile.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:30\215\316\n\220\314\201A\213\220\221\345\202\310\224\222"
    "\202\242\211F\222\210\203\217\203j\202\311\220H\202\327\202\347\202\352\202\273\202\244\202\311"
    "\202\310\202\301\202\275\202\261\202\306\202\251\202\347\201A\212\353\214\257\202\310\226\322"
    "\217b\202\251\202\347\220l\201X\202\360\216\347\202\351\203n\203\223\203^\201[\202\311\202\310"
    "\202\301\202\275\201B\222p\202\270\202\251\202\265\202\252\202\350\211\256\202\314\224\336\202"
    "\315\201A\216\251\225\252\202\314\220\263\221\314\202\252\203o\203\214\202\310\202\242\202\346"
    "\202\244\202\311\213\255\202\273\202\244\202\310\213\260\227\263\202\314\203w\203\213\203\201"
    "\203b\203g\202\360\224\355\202\301\202\304\213~\217\225\212\210\223\256\202\360\215s\202\301\202"
    "\304\202\242\202\275\202\275\202\337\201A\202\242\202\302\202\314\215\240\202\251\202\347\202"
    "\251\201A\220l\201X\202\251\202\347\201u\203r\201[\203X\203g\203}\203\223\201v\202\314\210\244"
    "\217\314\202\305\214\304\202\316\202\352\202\351\202\346\202\244\202\311\202\310\202\301\202\275"
    "\201B\202\265\202\251\202\265\216\251\225\252\202\314\230f\220\257\202\314\226\322\217b\202\360"
    "\221\336\216\241\202\265\220s\202\255\202\265\202\304\202\265\202\334\202\301\202\275\224\336"
    "\202\315\201A\216\251\225\252\202\360\220\351\223`\202\265\202\304\220V\202\275\202\310\216d\216"
    "\226\202\314\217\352\202\360\222T\202\273\202\244\202\306\216v\202\301\202\304\201A\221O\211\361"
    "\202\314\201uF-ZERO X \203O\203\211\203\223\203v\203\212\201v\202\311\216Q\220\355\202\265\202"
    "\275\201B\202\273\202\261\202\305\213\260\227\263\202\305\202\240\202\351\203o\203C\203I \203"
    "\214\203b\203N\203X\202\306\211^\226\275\223I\202\310\217o\211\357\202\242\202\360\202\265\201A"
    "\215\241\211\361\202\315\212\353\214\257\202\310\213\260\227\263\202\251\202\347\220l\201X\201i"
    "\203p\203C\203\215\203b\203g\202\342\212\317\213q\202\310\202\307\201j\202\360\216\347\202\353"
    "\202\244\202\306\216Q\220\355\202\360\214\210\210\323\202\265\202\275\201B"
};
static char bio18[6][2048] = {
BIO_HEAD("Sex:Male Age:16\n")
    "Leon is from the war-torn planet of Zou, where he lost both of his parents duri"
    "ng the big war 12 years ago. As the planet suffered through the aftereffects of the war, it was "
    "decided that one F-ZERO machine should be sent to the Grand Prix with Leon as its pilot" TEXT("; ", "-") "a symbo"
    "l of hope for the ailing planet. Leon has a great track record in the F-ZERO races as a result o"
    "f his well-balanced abilities, and he desperately wishes to become champion in order to save the"
    " children of Zou from poverty. ",
#if VERSION == VERSION_PAL
"Leon stammt von dem von vielen Kriegen heimgesuchten Planeten Zou. Vor 12 Jahren verlor er seine Eltern im G"
    "ro\337en Krieg. Da der Planet unter den Folgen des Krieges schwer litt, beschloss man, einen Gleiter, als Ze"
    "ichen der Hoffnung f\374r den am Boden liegenden Planeten, mit Leon als Piloten zum F-ZERO Grand Prix zu ent"
    "senden. Aufgrund seiner ausgewogenen F\344higkeiten sorgten Leons Leistungen beim Grand Prix bereits f\374r "
    "Aufsehen. Er w\374nscht sich nichts mehr, als Champion zu werden, um die Kinder vom Planeten Zou vor der Arm"
    "ut zu bewahren. ",
"Leon est originaire de Zou, une plan\350te d\351vast\351e o\371 il perdit son p\350re et sa m\350re lors de "
    "la grande guerre il y a 12 ans. Comme la plan\350te souffre toujours des effets de cette guerre, il a \351t"
    "\351 d\351cid\351 qu'un vaisseau F-ZERO participerait au Grand Prix et que Leon serait son pilote, ceci comm"
    "e symbole d'espoir pour toute une plan\350te en reconstruction. Les tr\350s bonnes qualit\351s de pilote de "
    "Leon lui permettent g\351n\351ralement d'obtenir de tr\350s bons temps pendant les courses et son souhait le"
    " plus cher est de devenir le champion pour sauver les enfants de Zou de la pauvret\351.",
"Leon es natural del planeta Zou, que hace 12 a\361os fue asolado por una gran guerra en la que Leon perdi"
    "\363 a sus padres. Mientras el planeta sufr\355a los duros efectos de la posguerra, se decidi\363 que enviar"
    "\355an al Grand Prix una nave F-ZERO pilotada por Leon: todo un s\355mbolo de esperanza para el debilitado p"
    "laneta. Leon cuenta con un gran historial en las carreras de F-ZERO como resultado de sus equilibradas habil"
    "idades y desea ganar a toda costa para poder sacar de la pobreza a los ni\361os de su planeta natal.",
"Leon proviene dal pianeta Zou, straziato dagli scontri, dove ha perduto entrambi i genitori nella grande gue"
    "rra di 12 anni fa. Mentre il pianeta soffriva per le conseguenze della guerra, fu deciso di inviare una vett"
    "ura F-ZERO al Gran Premio pilotata da Leon - un simbolo di speranza per questa terra sofferente. Leon ha ott"
    "enuto ottimi risultati nelle gare F-ZERO, grazie alle sue capacit\340 ben bilanciate. Vuole assolutamente di"
    "ventare campione per salvare i figli di Zou dalla povert\340.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:16\215\316\n\230f\220\257\201u\203Y\201[\201v\217o\220g\202"
    "\314\201uF-ZERO\201v\203p\203C\203\215\203b\203g\201B\230f\220\257\201u\203Y\201[\201v\202\31512"
    "\224N\202\331\202\307\221O\202\311\221\345\202\253\202\310\220\355\221\210\202\252\202\240\202"
    "\350\201A\202\273\202\352\202\252\214\264\210\366\202\305\221\345\220\250\202\314\220l\202\275"
    "\202\277\202\252\216\200\202\361\202\276\201B\203\214\203I\203\223\202\340\202\273\202\314\220"
    "\355\221\210\202\305\227\274\220e\202\360\226S\202\255\202\265\202\304\202\265\202\334\202\301"
    "\202\275\202\314\202\276\201B\202\273\202\361\202\310\220\355\221\210\202\314\217\235\220\325"
    "\202\252\202\242\202\334\202\340\202\310\202\250\220[\202\255\216c\202\351\230f\220\257\201u\203"
    "Y\201[\201v\202\314\202\275\202\301\202\275\202P\202\302\202\314\212\363\226]\202\314\214\365"
    "\202\306\202\265\202\304\201A\202P\221\344\202\314\201uF-ZERO\201v\203}\203V\203\223\202\252\220"
    "\273\215\354\202\263\202\352\201A\202\273\202\314\203p\203C\203\215\203b\203g\202\306\202\265"
    "\202\304\221I\202\316\202\352\202\275\202\314\202\252\201A\203\214\203I\203\223\202\276\202\301"
    "\202\275\201B\224\336\202\311\202\315\202\275\202\256\202\242\202\334\202\352\202\310\224\275"
    "\216\313\220_\214o\202\306\211^\223\256\224\\\227\315\202\252\224\365\202\355\202\301\202\304"
    "\202\250\202\350\201A\201uF-ZERO\201v\203\214\201[\203X\202\305\202\251\202\310\202\350\202\314"
    "\215D\220\254\220\321\202\360\203}\201[\203N\202\265\202\304\202\242\202\351\201B\202\273\202"
    "\265\202\304\225n\215\242\202\311\213\352\202\265\202\336\230f\220\257\201u\203Y\201[\201v\202"
    "\314\216q\213\237\202\275\202\277\202\360\217\225\202\257\202\351\202\275\202\337\201A\202\242"
    "\202\302\202\251\225K\202\270\203O\203\211\203\223\203v\203\212\227D\217\237\202\360\211\312\202"
    "\275\202\265\201A\215\202\212z\202\314\217\334\213\340\202\360\216\350\202\311\223\374\202\352"
    "\202\346\202\244\202\306\216v\202\301\202\304\202\242\202\351\201B"
};
static char bio19[6][2048] = {
BIO_HEAD("Sex:Male Age:35\n")
    "Super Arrow is a superhero who defends peace on Earth. He entered the last F-ZE"
    "RO race to chase his old enemy, Zoda. At the time, Super Arrow had never even driven before, so "
    "he had to hurriedly register for an F-ZERO license just so that he could enter the race. Even so"
    ", he managed to race competitively by utilizing his superpowers. Zoda has entered the race again"
    ", and Super Arrow must do all he can to stop him and end his reign of terror. He is known for hi"
    "s relentlessly unforgiving attitude toward criminals, but when it comes to his wife, Mrs. Arrow,"
    " he's as docile as a puppy. ",
#if VERSION == VERSION_PAL
"Super Arrow ist ein Superheld, der den Frieden auf der Erde bewahrt. Er nahm am letzten F-ZERO Grand Prix te"
    "il, um seinen Langzeitfeind Zoda zu verfolgen. Zu diesem Zeitpunkt hatte er noch keine Rennerfahrung und er "
    "musste sich sputen, noch eine Lizenz zur Teilnahme zu erhalten. Unter Einsatz seiner Superkr\344fte hat er s"
    "ich wacker geschlagen. Da Zoda erneut am Grand Prix teilnimmt, sah sich auch Super Arrow gezwungen erneut te"
    "ilzunehmen, um Zoda und seinem Bollwerk des Terrors ein Ende zu bereiten. Super Arrow ist bekannt f\374r sei"
    "nen unerm\374dlichen Kampf gegen das Verbrechen, aber bei Frau Arrow wird er zahm wie ein Scho\337h\374ndche"
    "n.",
"Super Arrow est un super h\351ros qui d\351fend la paix sur terre. Il prit part \340 la derni\350re course F"
    "-ZERO pour combattre Zoda, son vieil ennemi. N'ayant jamais pilot\351 de sa vie, il dut obtenir tr\350s rapi"
    "dement une licence de pilote pour pouvoir participer au championnat. Malgr\351 \347a, il r\351ussit \340 se "
    "montrer comp\351titif gr\342ce \340 ses super pouvoirs. Zoda a de nouveau pris part \340 la course et Super "
    "Arrow doit faire tout ce qui est en son pouvoir pour l'arr\352ter et mettre fin \340 son r\350gne de terreur"
    ". Il est connu pour \352tre impitoyable envers les criminels, mais d\350s qu'il s'agit de sa femme, Mrs. Arr"
    "ow, il devient aussi docile qu'un jeune chiot.",
"Super Arrow es un superh\351roe con una sola misi\363n: preservar la paz en la Tierra. Particip\363 en la "
    "\372ltima carrera de F-ZERO para perseguir a su viejo enemigo, Zoda. Super Arrow no hab\355a conducido nunca"
    " antes en su vida y tuvo que solicitar una licencia F-ZERO en el \372ltimo momento para poder participar en "
    "la carrera. A pesar de los contratiempos, consigui\363 salir del paso gracias a sus superpoderes. Zoda va a "
    "competir de nuevo y Super Arrow debe hacer todo lo posible para detenerlo y acabar con su reinado del terror"
    ". Es famoso por ser implacable con los criminales, aunque con su mujer es tan d\363cil como un corderito...",
"Super Arrow \350 un supereroe che difende la pace sulla terra. Si \350 iscritto all'ultima corsa F-ZERO per "
    "inseguire il suo arcinemico, Zoda. Fino a quel momento, Super Arrow non aveva mai guidato, e cos\354 ha dovu"
    "to affrettarsi a ottenere in tempo la patente F-ZERO per poter correre. Riusc\354 comunque ad essere competi"
    "tivo grazie ai suoi superpoteri. Zoda si \350 iscritto di nuovo, e Super Arrow deve fare tutto il possibile "
    "per mettere fine al suo regno di terrore. \310 famoso per il suo atteggiamento inflessibile nei confronti de"
    "i criminali, ma di fronte a sua moglie, Mrs. Arrow, \350 docile come un cagnolino.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:35\215\316\n\222n\213\205\202\314\225\275\230a\202\360\216"
    "\347\202\351\220\263\213`\202\314\203X\201[\203p\201[\203q\201[\203\215\201[\201B\221O\211\361"
    "\201A\217h\223G\202\314\203]\201[\203_\202\252\201uF-ZERO\201v\202\311\217o\217\352\202\265\202"
    "\275\202\275\202\337\201A\202\273\202\352\202\334\202\305\203y\201[\203p\201[\203h\203\211\203C"
    "\203o\201[\202\276\202\301\202\275\224\336\202\340\202\273\202\352\202\360\222\307\202\301\202"
    "\304\213}\202\253\202\345\201uF-ZERO\201v\203p\203C\203\215\203b\203g\203\211\203C\203Z\203\223"
    "\203X\202\360\216\346\223\276\202\265\202\304\216Q\220\355\202\265\202\275\201B\202\273\202\265"
    "\202\304\217\211\216Q\211\301\202\310\202\252\202\347\202\340\201A\220l\212\324\227\243\202\352"
    "\202\265\202\275\203X\201[\203p\201[\203p\203\217\201[\202\360\216g\202\301\202\304\215D\220\254"
    "\220\321\202\360\216c\202\265\202\275\201B\215\241\211\361\202\340\203]\201[\203_\202\252\216Q"
    "\220\355\202\265\202\304\202\242\202\351\202\314\202\305\201A\202\273\202\314\226\354\226]\202"
    "\360\202\244\202\277\215\323\202\255\202\275\202\337\201A\210\370\202\253\221\261\202\253\216Q"
    "\220\355\202\265\202\304\202\242\202\351\201B\210\253\220l\202\311\221\316\202\265\202\304\202"
    "\315\202\337\202\301\202\333\202\244\213\255\202\242\202\252\201A\215\310\202\314\203~\203Z\203X"
    " \203A\203\215\201[\202\311\202\315\220\342\221\316\223\252\202\252\217\343\202\252\202\347\202"
    "\310\202\242\213\260\215\310\211\306\202\305\202\240\202\351\201B"
};
static char bio20[6][2048] = {
BIO_HEAD("Sex:Female Age:27\n")
    "Mrs. Arrow strives to defend her husband, Super Arrow, in and out of the home"
    ". She entered the last F-ZERO race to assist her husband, who had no previous experience as a pi"
    "lot. An F-ZERO circuit model before marriage, she was the first former circuit model to compete "
    "as a pilot. ",
#if VERSION == VERSION_PAL
"Frau Arrow versucht ihren Ehemann Super Arrow sowohl zu Hause als auch unterwegs zu besch\374tzen. Sie nahm "
    "am letzten F-ZERO Grand Prix teil, um ihrem damals noch unerfahrenen Ehemann Beistand zu leisten. Mit ihrer "
    "Teilnahme am Grand Prix wurde sie das erste F-ZERO Model, das auch als Pilotin an den Start ging.",
"Mrs. Arrow fait de son mieux pour prot\351ger son mari, aussi bien \340 la maison qu'\340 l'ext\351rieur. El"
    "le a repris le Grand Prix F-ZERO pour assister son mari qui n'avait aucune exp\351rience du monde de la cour"
    "se. Avant son mariage, elle fut le premier mannequin F-ZERO \340 \352tre engag\351 pour courir comme pilote.",
"Mrs. Arrow defiende a ultranza a su marido, Super Arrow, tanto dentro como fuera de su hogar. De hecho, tom"
    "\363 parte en la pasada carrera F-ZERO para asesorarlo, pues carec\355a de experiencia previa como piloto. A"
    "ntes de casarse, era modelo de circuito en F-ZERO. Es m\341s, fue la primera modelo de circuito que consigui"
    "\363 competir como piloto.",
"Mrs. Arrow cerca sempre di difendere Super Arrow, dentro e fuori casa. Si \350 iscritta all'ultima gara F-ZE"
    "RO per essere al fianco di suo marito, che non aveva precedenti esperienze da pilota. Modella sui circuiti F"
    "-ZERO prima del matrimonio, \350 stata la prima fra queste a diventare una pilota.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\217\227 \224N\227\356:27\215\316\n\220\263\213`\202\314\226\241\225\373\203X"
    "\201[\203p\201[ \203A\203\215\201[\202\314\215\310\202\305\201A\225\201\222i\202\251\202\347\225"
    "v\202\314\203s\203\223\203`\202\360\213~\202\244\227\307\215\310\202\324\202\350\202\360\224\255"
    "\212\366\202\265\202\304\202\242\202\351\201B\221O\211\361\201A\202\273\202\352\202\334\202\305"
    "\203y\201[\203p\201[\203p\203C\203\215\203b\203g\202\276\202\301\202\275\225v\202\314\227\373"
    "\217K\216p\202\360\214\251\202\251\202\313\202\304\201A\224\336\202\360\217\225\202\257\202\351"
    "\202\275\202\337\216\251\225\252\202\340\216Q\220\355\202\265\202\275\201B\216\300\202\315\224"
    "\336\217\227\202\315\201A\214\213\215\245\221O\202\311\201uF-ZERO\201v\202\314\203\214\201[\203X"
    "\203N\203C\201[\203\223\202\360\214o\202\304\201A\201uF-ZERO\201v\203p\203C\203\215\203b\203g"
    "\202\311\223]\220g\202\265\203O\203\211\203\223\203v\203\212\217o\217\352\202\360\211\312\202"
    "\275\202\265\202\275\202\306\202\242\202\244\224h\216\350\202\310\211\337\213\216\202\360\216"
    "\235\202\301\202\304\202\242\202\351\202\314\202\276\202\301\202\275\201B"
};
static char bio21[6][2048] = {
BIO_HEAD("Sex:Male & Male\nAge:102\n")
    "On the planet Huckmine, the Furikake people have an odd custom-they pa"
    "ir up with a partner as soon as they're born and do everything together. The intelligent Gomar i"
    "s very short and envies the stature of Shioh, while Shioh is a tall creature who admires Gomar g"
    "reatly and depends entirely on his decision-making. This peculiar pair work together, deftly man"
    "ipulating their F-ZERO machine built for two. However, these two partners-who have been together"
    " as long as they can remember-will both marry next year, thereby undergoing a partner change. Th"
    "is event has given rise to many rumors about this F-ZERO Grand Prix being their last together. ",
#if VERSION == VERSION_PAL
"Auf dem Planeten Huckmine gibt es bei den Furikake einen seltsamen Brauch. Von Geburt an suchen sie sich ein"
    "en Partner und unternehmen fortan alles mit ihm. Der intelligente Gomar ist sehr klein geraten und beneidet "
    "Shioh ob seiner Gr\366\337e, w\344hrend dieser wiederum Gomar bewundert und v\366llig von dessen Entscheidun"
    "gsgewalt abh\344ngt. Dieses besondere P\344rchen fliegt gemeinsam in seinem geschickt gebauten F-ZERO Gleite"
    "r, der f\374r zwei konstruiert wurde. Doch im n\344chsten Jahr planen die beiden, die bis dato ihr gesamtes "
    "Leben miteinander verbracht haben, zu heiraten, was nat\374rlich mit einem Partnerwechsel einhergeht. Diese "
    "Tatsache ist der N\344hrboden vieler Ger\374chte, ob es sich bei ihrer Teilnahme dieses Jahr um deren letzte"
    " handelt.",
"Sur la plan\350te Huckmine, le peuple Furikake a une bien \351trange coutume; d\350s leur naissance, ils s'a"
    "ssocient \340 une autre personne et font tout ensemble, en formant une v\351ritable paire. Gomar est intelli"
    "gent mais tr\350s petit et envie le physique de Shioh, tandis que ce dernier est en admiration devant l'espr"
    "it de Gomar et d\351pend enti\350rement des choix qu'il peut faire pour eux deux. Ce duo particulier fonctio"
    "nne parfaitement et utilise habilement le vaisseau F-ZERO con\347u tout sp\351cialement pour eux. Pourtant, "
    "ces deux partenaires qui ont \351t\351 ensemble aussi loin qu'ils peuvent s'en souvenir, vont se marier l'an"
    "n\351e prochaine et vont donc s'associer \340 un nouveau partenaire. Cet \351v\351nement a fait na\356tre de"
    " nombreuses rumeurs selon lesquelles ce Grand Prix serait le dernier qu'ils feraient ensemble. ",
"Los furikake del planeta Huckmine tienen una extra\361a costumbre: emparejan a dos reci\351n nacidos desde s"
    "u llegada al mundo para que hagan todo juntos a partir de entonces. El inteligente Gomar es bajito y envidia"
    " la estatura de Shioh, quien, a su vez, admira profundamente a su compa\361ero, al que deja tomar todas las "
    "decisiones. Este peculiar d\372o trabaja en equipo pilotando h\341bilmente su nave F-ZERO. Ahora bien, ambos"
    " se casar\341n el a\361o que viene y, por lo tanto, cambiar\341n de \"pareja\". La noticia ha originado gran"
    " cantidad de rumores que aseguran que \351sta ser\341 la \372ltima vez que compitan juntos en el Grand Prix "
    "de F-ZERO.",
"Sul pianeta Huckmine, i Furikake hanno una curiosa tradizione - ad ognuno dei nuovi nati affiancano un compa"
    "gno con cui faranno tutto insieme. L'intelligente Gomar \350 molto piccolo e invidia la statura di Shioh, il"
    " quale \350 una creatura altissima che rispetta immensamente Gomar e dipende da lui per ogni decisione. Ques"
    "ta strana coppia opera all'unisono, maneggiando con abilit\340 la propria vettura F-ZERO, costruita per due."
    " Entrambi per\362, che hanno vissuto insieme fin da quando ne hanno memoria, si sposeranno all'inizio del pr"
    "ossimo anno, andando incontro ad un doppio cambio di partner. Questo fatto ha dato adito a molte supposizion"
    "i sulla possibilit\340 che questa sia la loro ultima corsa F-ZERO insieme.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:\225s\226\276\n\230f\220\257\201u\203n\203b\203N\203}\203C"
    "\203\223\201v\202\311\217Z\202\336\201u\203t\203\212\203J\203P\203\213\220l\201v\202\315\201A"
    "\220\266\202\334\202\352\202\275\202\306\202\253\202\251\202\347\202Q\220l\202P\221g\202\305\215"
    "s\223\256\202\267\202\351\202\306\202\242\202\244\225\317\202\355\202\301\202\275\217K\212\265"
    "\202\360\216\235\202\302\216\355\221\260\202\305\202\240\202\351\201B\203S\203}\201[\202\315\223"
    "\252\202\315\214\253\202\242\202\252\202\251\202\310\202\350\224w\202\252\222\341\202\242\202"
    "\314\202\305\201A\220g\222\267\202\314\215\202\202\242\203V\203I\201[\202\360\224\361\217\355"
    "\202\311\202\244\202\347\202\342\202\334\202\265\202\255\216v\202\301\202\304\202\242\202\351"
    "\201B\202\340\202\244\225\320\225\373\202\314\203V\203I\201[\202\315\201A\223\252\202\252\214"
    "\253\202\255\202\304\202\242\202\353\202\242\202\353\202\310\202\261\202\306\202\360\222m\202"
    "\301\202\304\202\242\202\351\203S\203}\201[\202\360\221\270\214h\202\265\202\304\202\250\202\350"
    "\201A\224\336\202\314\214\276\202\244\202\261\202\306\202\310\202\347\211\275\202\305\202\340"
    "\220M\202\266\202\304\202\265\202\334\202\244\202\306\202\261\202\353\202\252\202\240\202\351"
    "\201B\220\342\226\255\202\310\203R\203\223\203r\203l\201[\203V\203\207\203\223\202\305\201A\202Q"
    "\220l\217\346\202\350\202\314\201uF-ZERO\201v\203}\203V\203\223\202\360\211\330\227\355\202\311"
    "\221\200\217c\202\267\202\351\201B\222\267\224N\203R\203\223\203r\202\360\221g\202\361\202\305"
    "\202\253\202\275\202\252\201A\227\210\224N\202\250\214\335\202\242\202\311\214\213\215\245\202"
    "\265\202\304\221\212\226_\202\252\225\317\202\355\202\351\202\275\202\337\201A\215\241\211\361"
    "\202\252\202\261\202\314\203R\203\223\203r\202\305\217o\217\352\202\267\202\351\215\305\214\343"
    "\202\306\202\310\202\351\202\306\202\314\211\\\202\252\202\240\202\351\202\252\201A\226{\223\226"
    "\202\314\202\306\202\261\202\353\202\315\222\350\202\251\202\305\202\315\202\310\202\242\201B"
    "\202\277\202\310\202\335\202\311\203S\203}\201[\202\314\211\234\202\263\202\361\202\315\203X\203"
    "\212\201[\201A\203V\203I\201[\202\314\211\234\202\263\202\361\202\315\203T\203g\201[\202\306\202"
    "\242\202\244\202\347\202\265\202\242\201B"
};
static char bio22[6][2048] = {
BIO_HEAD("Sex:Male Age:98\n")
    "People call " TEXT("Neelsen", "Neelson") " " TEXT("\"", "&quot;") "Ironman Silver." TEXT("\"", "&quot;") " Despite holding the record for the most"
    " F-ZERO races entered by a single pilot, he has yet to win a Grand Prix. He turns 99 next year a"
    "nd is debating retirement, but he also considers it a good possibility that he'll continue his r"
    "ace career even after he turns 100. Silver still loves the old-school machines, and he's become "
    "quite crotchety in his old age" TEXT(". H", "-h") "e often criticizes the newfangled machines that other pilots ar"
    "e racing. ",
#if VERSION == VERSION_PAL
"Die Leute nennen Neelsen den ,,Silbernen Eisenmann\". Obwohl er den Rekord f\374r die meisten Single-Teilnah"
    "men am F-ZERO Grand Prix inne hat, hat er ihn noch nie gewonnen. Im n\344chsten Jahr wird er 99 und denkt "
    "\374ber seinen Ruhestand nach, aber er h\344lt es auch durchaus f\374r m\366glich, dass er seine Rennfahrerk"
    "arriere auch nach dem 100. Geburtstag weiterf\374hrt. Silver liebt immer noch die alten Gleiter und wird mit"
    " zunehmendem Alter immer m\374rrischer. Oft \374bt er Kritik an den neumodischen Gleitern der anderen Pilote"
    "n.",
"\"Ironman Silver\", voil\340 comment le public surnomme Neelsen. M\352me s'il d\351tient le record individue"
    "l du nombre de participations aux courses F-ZERO, il n'a malheureusement pas encore gagn\351 le moindre Gran"
    "d Prix. Il aura 99 ans l'ann\351e prochaine et commence \340 parler de sa retraite, mais il y a de fortes pr"
    "obabilit\351s pour qu'il continue de courir apr\350s avoir pass\351 la centaine. Silver devient de plus en p"
    "lus difficile \340 vivre \340 cause de son \342ge. Ses machines pr\351f\351r\351es sont celles de l'ancienne"
    " g\351n\351ration et il passe son temps \340 critiquer les nouvelles machines que les autres pilotes utilise"
    "nt pour courir.",
"Neelsen se ha ganado el apodo de \"Hombre de hierro\" Silver. A\372n no se ha hecho con ning\372n Grand Prix"
    " a pesar de ostentar el r\351cord de participaci\363n en carreras F-ZERO. El a\361o que viene cumple 99 y es"
    "t\341 pensando en retirarse, aunque hay posibilidades de que contin\372e compitiendo incluso despu\351s de h"
    "aber cumplido el siglo de vida. Silver a\372n prefiere las naves a la vieja usanza y se ha vuelto bastante c"
    "ascarrabias con la edad. No es raro o\355rle criticar las modernas naves que conducen otros pilotos.",
"La gente chiama Neelsen \"Silver Ironman\". Nonostante detenga il record di gare F-ZERO disputate, deve anco"
    "ra vincere un GP. Compir\340 99 anni l'anno prossimo e pensa alla pensione, ma sta considerando anche la pos"
    "sibilit\340 di continuare la sua carriera sportiva anche superati i cent'anni. Silver ama ancora le vetture "
    "della vecchia scuola e con l'et\340 sta diventando un po' scorbutico. Critica spesso le nuove vetture che gu"
    "idano gli altri piloti.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:98\215\316\n\201uF-ZERO\201v\203\214\201[\203X\215\305\221"
    "\275\217o\217\352\213L\230^\202\360\216\235\202\277\201A\201u\223S\220l\203V\203\213\203o\201["
    "\201v\202\306\214\304\202\316\202\352\202\304\202\242\202\351\202\252\201A\227D\217\237\214o\214"
    "\261\202\315\210\352\223x\202\340\202\310\202\242\201B\226{\220l\202\242\202\355\202\255\201u"
    "\216Q\211\301\202\267\202\351\202\261\202\306\202\311\210\323\213`\202\252\202\240\202\351\201v"
    "\202\306\202\314\202\261\202\306\201B\202\265\202\251\202\265\227\210\224N\224\222\216\365\201i9"
    "9\215\313\201j\202\310\202\314\202\305\201A\202\340\202\244\202\273\202\353\202\273\202\353\210"
    "\370\221\336\202\265\202\346\202\244\202\251\201A\202\273\202\352\202\306\202\340100\215\313\202"
    "\360\211z\202\246\202\304\202\340\221\261\202\257\202\346\202\244\202\251\224Y\202\361\202\305"
    "\202\242\202\351\202\347\202\265\202\242\201B\202\251\202\310\202\350\213\214\216\256\202\314"
    "\203}\203V\203\223\202\360\226\242\202\276\202\311\210\244\227p\202\265\202\304\202\250\202\350"
    "\201A\202\334\202\275\215\316\202\314\202\271\202\242\202\251\214\373\202\244\202\351\202\263"
    "\202\255\202\310\202\350\201A\221\274\220l\202\314\215\305\220V\203}\203V\203\223\202\311\203P"
    "\203`\202\360\202\302\202\257\202\351\202\261\202\306\202\252\221\275\202\242\201B"
};
static char bio23[6][2048] = {
BIO_HEAD("Sex:Male Age:39\n")
    "Michael is the head of the racing clan known as Bloody Chain, whose membership "
    "up until a few years ago exceeded ten" TEXT(" ", "-") "thousand " TEXT("racers", "members") ". He enters the F-ZERO to showcase his skil"
    "ls and to represent the entire crew, but his efforts are falling short and members have begun to"
    " leave the organization. The Bloody Chain member numbers have now fallen well below ten thousand"
    ", and it's rumored that the crew could be totally dissolved in the next several years. ",
#if VERSION == VERSION_PAL
"Michael ist der Kopf des Space Racer Clans, auch bekannt als Bloody Chain, dessen Mitgliederanzahl vor einig"
    "en Jahren bereits die 10 000er-Marke \374berschritten hat. Er nimmt am F-ZERO Grand Prix teil, um seine F"
    "\344higkeiten unter Beweis zu stellen und um den ganzen Clan zu vertreten. Jedoch lassen seine Bem\374hungen"
    " zu w\374nschen \374brig und etliche Mitglieder haben daraufhin den Clan verlassen. Die Mitgliederanzahl von"
    " Bloody Chain ist unter 10 000 gesunken und es geht das Ger\374cht, dass sie sich in den n\344chsten Jahren "
    "komplett aufl\366sen.",
"Michael est le chef d'un groupe de pilotes que l'on appelle les Bloody Chain. Ce groupe comptait plus de 100"
    "00 membres il y a encore quelques ann\351es. Il participa au F-ZERO pour montrer ses talents et pour repr"
    "\351senter toute sa bande, mais son manque de r\351sultats provoqua le d\351part de nombreux membres. Le nom"
    "bre de ces membres a aujourd\201fhui largement diminu\351 et on raconte que la bande pourrait \352tre dissou"
    "te dans les ann\351es \340 venir.",
"Michael es el jefe del clan de pilotos conocido como Bloody Chain. Se ha inscrito en F-ZERO para hacer gala "
    "de sus habilidades y representar a su clan, aunque sus esfuerzos se quedan cortos y, como consecuencia, su o"
    "rganizaci\363n ha empezado a perder miembros. Hasta hace algunos a\361os, Bloody Chain estaba formada por m"
    "\341s de diez mil personas, aunque hoy en d\355a son muchos menos y se rumorea que podr\355a llegar a desapa"
    "recer en pocos a\361os.",
"Michael \350 a capo di un clan di corridori spaziali noto come Bloody Chain, i cui membri, fino a pochi anni"
    " fa, superavano le 10.000 unit\340. Partecipa ai GP F-ZERO per dimostrare la sua abilit\340 e per rappresent"
    "are tutto il suo clan, ma i suoi sforzi finora non hanno convinto, ed i suoi compagni hanno iniziato a lasci"
    "are l'organizzazione. Il numero di iscritti ai Bloody Chain \350 calato drasticamente, e molti sono convinti"
    " che nei prossimi anni il gruppo \350 destinato a dissolversi.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:39\215\316\n\211F\222\210\202\360\213\354\202\257\202\351"
    "\226\\\221\226\221\260\201u\203u\203\211\203f\203B\201[\203`\203F\201[\203\223\201v\202\314\203w"
    "\203b\203h\202\305\201A\220\224\224N\221O\202\334\202\305\202\315\211\275\226\234\220l\202\306"
    "\202\242\202\244\224z\211\272\202\360\216\235\202\301\202\304\202\242\202\275\201B\216\350\211"
    "\272\202\275\202\277\202\311\216\251\225\252\202\314\221\226\202\350\202\360\214\251\202\271\202"
    "\351\202\275\202\337\202\311\201uF-ZERO\201v\202\311\216Q\220\355\202\265\221\261\202\257\202"
    "\304\202\242\202\351\202\314\202\276\202\252\201A\202\273\202\314\214\370\211\312\202\340\202"
    "\310\202\255\222E\221\336\202\267\202\351\203\201\203\223\203o\201[\202\252\214\343\202\360\220"
    "\342\202\275\202\310\202\242\201B\214\273\215\335\202\314\203\201\203\223\203o\201[\202\314\221"
    "\215\220l\220\224\202\315\202P\226\234\220l\202\311\202\340\226\236\202\275\202\310\202\242\202"
    "\306\214\276\202\355\202\352\202\304\202\250\202\350\201A\202Q\201A\202R\224N\214\343\202\311"
    "\202\315\220\342\226\305\202\306\202\314\211\\\202\340\217o\202\304\202\253\202\304\202\242\202"
    "\351\201B\203\201\203\223\203o\201[\202\360\221\235\202\342\202\267\202\275\202\337\202\311\202"
    "\340\201A\203O\203\211\203\223\203v\203\212\227D\217\237\202\360\221_\202\301\202\304\202\242"
    "\202\351\201B"
};
static char bio24[6][2048] = {
BIO_HEAD("Sex:Male Age:37\n")
    "Although listed in the race literature as 37 years old, Blood Falcon is actuall"
    "y a clone created from Captain Falcon's DNA, which was stolen while he was hospitalized after th"
    "e huge accident four years ago. With that in mind, Blood Falcon is technically only four years o"
    "ld. He is capable of everything Captain Falcon can do, but he has been strictly taught to obey a"
    "ll the commands of his evil master, Black Shadow. ",
#if VERSION == VERSION_PAL
"Obwohl die einschl\344gige Rennsportliteratur das Alter von Blood Falcon mit 37 Jahren angibt, ist er ein Kl"
    "on von Captain Falcon. Dessen DNS wurde w\344hrend seines Krankenhausaufenthalts vor vier Jahren - nach dem "
    "gro\337en Unfall - gestohlen. Unter Ber\374cksichtigung dieser Tatsache ist Blood Falcon technisch gesehen n"
    "ur 4 Jahre alt. Er ist in der Lage, alles das zu tun, zu dem Captain Falcon f\344hig ist, aber wurde von Beg"
    "inn an darauf gedrillt, den Befehlen seines b\366sen Meisters Black Shadow Folge zu leisten. ",
"Blood Falcon est en r\351alit\351 un clone cr\351\351 \340 partir de l'ADN de Captain Falcon. Des pr\351l"
    "\350vements de cet ADN furent effectu\351s secr\350tement tandis que Captain Falcon \351tait hospitalis\351 "
    "\340 la suite du terrible accident survenu il y a quatre ans. Bien qu'il soit d\351clar\351 comme ayant 37 a"
    "ns, il n'est donc \342g\351 en r\351alit\351 que de 4 ans. Il peut r\351aliser tout ce dont Captain Falcon e"
    "st capable, mais suit aveugl\351ment les ordres du ma\356tre du mal, Black Shadow.",
"Blood Falcon es en realidad un clon de Captain Falcon creado a partir del ADN que robaron al capit\341n mien"
    "tras se encontraba hospitalizado despu\351s del gran accidente que se produjo hace cuatro a\361os. Aunque en"
    " su ficha consta que tiene 37 a\361os, t\351cnicamente Blood Falcon tan s\363lo tiene cuatro. Se trata de un"
    "a r\351plica perfecta de Captain Falcon y cuenta con todas sus habilidades, pero est\341 sometido a la volun"
    "tad de su malvado jefe, Black Shadow, cuyas \363rdenes obedece al pie de la letra.",
"Nonostante negli annali delle corse risulti avere 37 anni, Blood Falcon in realt\340 \350 un clone creato da"
    "l DNA di Captain Falcon, che gli venne rubato durante la sua deggenza in ospedale dopo il gigantesco inciden"
    "te di quattro anni fa. Tenendo presente tutto ci\362, Blood Falcon tecnicamente ha solo 4 anni. \310 capace "
    "di tutto ci\362 che Captain Falcon pu\362 fare, ma gli \350 stata insegnata la pi\371 stretta aderenza agli "
    "ordini del suo malvagio padrone, Black Shadow.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:37\215\316\n\203\214\201[\203X\202\314\223o\230^\213L\230^"
    "\202\305\202\31537\215\313\202\311\202\310\202\301\202\304\202\242\202\351\202\252\201A\216\300"
    "\202\315\210\253\202\314\222\351\211\244\203u\203\211\203b\203N \203V\203\203\203h\201[\202\252"
    "\202S\224N\221O\202\314\221\345\216\226\214\314\202\305\225a\211@\202\311\222S\202\254\215\236"
    "\202\334\202\352\202\275\203L\203\203\203v\203e\203\223 \203t\203@\203\213\203R\203\223\202\251"
    "\202\347\223\220\202\335\216\346\202\301\202\275DNA\202\251\202\347\222a\220\266\202\265\202\275"
    "\203N\203\215\201[\203\223\220l\212\324\202\305\202\240\202\350\201A\216\300\224N\227\356\202"
    "\315\202S\215\313\202\305\202\240\202\351\201B\202\240\202\347\202\344\202\351\226\312\202\311"
    "\202\250\202\242\202\304\203L\203\203\203v\203e\203\223 \203t\203@\203\213\203R\203\223\202\306"
    "\223\257\223\231\202\314\224\\\227\315\202\360\216\235\202\301\202\304\202\242\202\351\202\252"
    "\201A\210\253\202\314\211\273\220g\202\306\202\265\202\304\220\364\224]\202\263\202\352\202\304"
    "\202\250\202\350\201A\203u\203\211\203b\203N \203V\203\203\203h\201[\202\314\226\275\227\337\202"
    "\311\220\342\221\316\225\236\217]\202\265\201A\202\273\202\314\224\306\215\337\202\311\211\327"
    "\222S\202\265\202\304\202\242\202\351\201B"
};
static char bio25[6][2048] = {
BIO_HEAD("Sex:Male Age:31\n")
    "John, the mechanic of the Galactic Space Federation, is in the same unit as Jod"
    "y Summers. Secretly harboring feelings for her, he entered the race to protect her from danger. "
    "If, by a stroke of luck, he wins the Grand Prix, he's even considering proposing. ",
#if VERSION == VERSION_PAL
"John, der Mechaniker der Galaktischen Weltraumf\366deration ist in derselben Einheit wie Jody Summers. Da er"
    " insgeheim etwas f\374r sie empfindet, nimmt er am Rennen teil, um sie vor Gefahren zu besch\374tzen. Falls "
    "er Gl\374ck hat und den Grand Prix gewinnt, denkt er sogar dar\374ber nach, ihr einen Antrag zu machen.",
"John, le m\351canicien de la F\351d\351ration Galactique, appartient \340 la m\352me unit\351 que Jody Summe"
    "r. Follement mais secr\350tement \351pris de cette derni\350re, il participe aux courses pour pouvoir la pro"
    "t\351ger. Il s'est promis de la demander en mariage s'il parvient \340 gagner le Grand Prix.",
"John, mec\341nico de la Federaci\363n Espacial Gal\341ctica, trabaja en la misma unidad que Jody Summers. Se"
    "cretamente enamorado de ella, ha decidido participar en la carrera para protegerla de cualquier peligro. Si "
    "en un golpe de suerte consiguiera ganar el Grand Prix, no descartar\355a pedirle que se casara con \351l.",
"John, il meccanico della Federazione Galattica, \350 nella stessa unit\340 di Jody Summers. Covando per lei "
    "una segreta passione, si \350 iscritto alle gare per proteggerla. Se, per un colpo di fortuna, riuscisse a v"
    "incere il Gran Premio, potrebbe anche dichiararsi.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:31\215\316\n\213\342\211\315\211F\222\210\230A\226M\202\314"
    "\203\201\203J\203j\203b\203N\203}\203\223\202\306\202\265\202\304\201A\203W\203\207\203f\203B "
    "\203T\203}\201[\202\252\217\212\221\256\202\265\202\304\202\242\202\351\225\224\221\340\202\314"
    "\220\355\223\254\213@\202\360\203\201\203\223\203e\203i\203\223\203X\202\265\202\304\202\242\202"
    "\351\201B\203W\203\207\203f\203B\202\311\226\247\202\251\202\310\227\366\220S\202\360\225\370"
    "\202\242\202\304\202\242\202\351\224\336\202\315\203W\203\207\203f\203B\202\314\203\214\201[\203"
    "X\216Q\220\355\202\314\230b\202\360\225\267\202\253\201A\212\353\214\257\202\310\203\214\201["
    "\203X\202\251\202\347\203W\203\207\203f\203B\202\314\220g\202\360\216\347\202\353\202\244\202"
    "\306\216\251\225\252\202\340\210\352\217\217\202\311\216Q\220\355\202\267\202\351\202\261\202"
    "\360\216u\212\350\202\265\202\275\201B\202\273\202\265\202\304\201A\211^\227\307\202\255\203O"
    "\203\211\203\223\203v\203\212\202\305\227D\217\237\202\265\202\275\202\306\202\253\202\311\202"
    "\315\201A\203W\203\207\203f\203B\202\311\203v\203\215\203|\201[\203Y\202\265\202\346\202\244\202"
    "\306\215l\202\246\202\304\202\242\202\351\201B"
};
static char bio26[6][2048] = {
BIO_HEAD("Sex:Male Age:137\n")
    "Draq works with Roger Buster, managing a portion of their cargo-shipping busin"
    "ess. He is an absolutely gigantic fan of F-ZERO and has dreamed of entering the circuit himself "
    "since he was small. Roughly one year ago, Draq and Roger came across two F-ZERO machines tagged "
    "with an unknown recipient and no return address. Draq quickly convinced Roger to let them enter "
    "the machines in the last Grand Prix, telling him that they would surely be recognized and the ri"
    "ghtful owners would come forward to claim them. No one claimed the machines, however, and the tw"
    "o partners have decided to try again. Draq hopes to win a Grand Prix himself before the owners c"
    "ome to claim the machines-then he could use the prize money to buy a craft of his own. ",
#if VERSION == VERSION_PAL
"Draq arbeitet mit Roger Buster zusammen in einer Logistikfirma. Er ist ein riesiger Fan von F-ZERO und tr"
    "\344umt schon seit Kindesbeinen davon, selbst einmal an den Rennen teilzunehmen. Vor ungef\344hr einem Jahr "
    "sollten sie zwei F-ZERO Gleiter ohne Absender an einen unbekannten Empf\344nger versenden. Draq hat Roger sc"
    "hnell \374berzeugen k\366nnen, dass sich der rechtm\344\337ige Besitzer meldet, wenn sie mit den Gleitern am"
    " F-ZERO Grand Prix teilnehmen und er seine Gleiter sieht. Da sich niemand gemeldet hat, probieren es die bei"
    "den Partner jetzt erneut. Draq hofft, selbst einmal einen Grand Prix zu gewinnen, ehe der Eigent\374mer sein"
    "e Gleiter zur\374ckhaben m\366chte. Von dem Preisgeld m\366chte er sich dann einen eigenen Gleiter kaufen.",
"Draq est associ\351 \340 Roger Buster. A eux deux, ils g\350rent une entreprise de transport spatial. C'est "
    "un v\351ritable fan de F-ZERO et il r\352ve depuis sa plus tendre enfance de devenir pilote de course. Il y "
    "a de cela un an, ils eurent \340 livrer deux machines F-ZERO \340 une adresse inconnue. Ignorant le nom de l"
    "'exp\351diteur, Draq r\351ussit rapidement \340 convaincre Roger de participer au Grand Prix avec ces machin"
    "es, argumentant que leurs propri\351taires les reconna\356traient s\373rement et viendraient les r\351clamer"
    ". Mais personne ne vint et les deux partenaires, ayant pris go\373t \340 la course d\351cid\350rent de conti"
    "nuer ainsi. Draq esp\350re pouvoir gagner un Grand Prix avant que les v\351ritables propri\351taires ne r"
    "\351cup\350rent leurs machines, il pourrait alors utiliser ses gains pour acheter sa propre machine.",
"Draq trabaja con Roger Buster y gestiona una parte de su empresa de transporte de mercanc\355as. Es un segui"
    "dor apasionado de F-ZERO y desde ni\361o ha so\361ado con competir en el circuito. Hace m\341s o menos un a"
    "\361o, Draq y Roger recibieron dos naves F-ZERO con destinatario desconocido y sin remitente. Draq convenci"
    "\363 r\341pidamente a Roger para inscribir las naves en el \372ltimo Grand Prix, aduciendo que los verdadero"
    "s propietarios las reconocer\355an y vendr\355an a reclamarlas. Nadie se interes\363 por ellas y los dos soc"
    "ios decidieron volver a probar suerte. Draq sue\361a con ganar un Grand Prix antes de que los due\361os de l"
    "as naves las reclamen, pues con el dinero del premio podr\355a comprar su propio b\363lido.",
"Draq lavora con Roger Buster, occupandosi di dirigere una parte della loro societ\340 di spedizioni. \310 un"
    " tifoso esagerato di F-ZERO e sogna di essere lui stesso un pilota sin da quando era piccolo. All'incirca un"
    " anno fa, Draq e Roger si imbatterono in due vetture F-ZERO con un indirizzo sconosciuto e nessun mittente. "
    "Non ci volle molto a Draq per convincere Roger a iscrivere le due vetture al Gran Premio, assicurandogli che"
    " in quel modo sarebbero state riconosciute e i proprietari le avrebbero potute reclamare. Nessuno si fece av"
    "anti per\362, e i due colleghi decisero di riprovarci. Draq spera di vincere almeno un Gran Premio, prima ch"
    "e i proprietari vengano a chiedere la restituzione delle vetture - cos\354 potrebbe sfruttare i soldi del pr"
    "emio per comprare un mezzo F-ZERO tutto suo.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:137\215\316\n\203\215\203W\203\203\201[ \203o\203X\203^\201"
    "[\202\314\216d\216\226\222\207\212\324\202\305\201A\202\242\202\302\202\340\202\315\227A\221\227"
    "\221D\202\314\221\200\217c\202\360\222S\223\226\202\265\202\304\202\242\202\351\201B\201uF-ZERO"
    "\201v\202\314\224M\213\266\223I\203t\203@\203\223\202\305\201A\203T\201[\203L\203b\203g\202\305"
    "\221\226\202\351\202\261\202\306\202\360\222\267\224N\226\262\214\251\202\304\202\242\202\275"
    "\201B\202\273\202\265\202\304\202P\224N\224\274\221O\201A\220\317\202\335\211\327\202\314\222"
    "\206\202\311\216\363\216\346\220l\225s\226\276\202\314\201uF-ZERO\201v\203}\203V\203\223\202Q"
    "\221\344\202\252\202\240\202\301\202\275\201B\202\273\202\261\202\305\201uF-ZERO\201v\203\214"
    "\201[\203X\202\311\216Q\220\355\202\265\202\304\201A\201u\220\317\202\335\211\327\202\314\203}"
    "\203V\203\223\202\252\221\226\202\301\202\304\202\242\202\351\216p\202\360\214\251\202\271\202"
    "\302\202\257\202\352\202\316\201A\216\363\216\346\220l\202\252\226\274\217\346\202\350\217o\202"
    "\304\202\255\202\351\202\311\210\341\202\242\202\310\202\242\201v\202\306\221\212\226_\202\314"
    "\203\215\203W\203\203\201[\202\360\220\340\223\276\202\265\202\304\201A\221O\211\361\224O\212"
    "\350\202\314\203\214\201[\203X\217o\217\352\202\360\211\312\202\275\202\267\201B\202\265\202\251"
    "\202\265\216\363\216\346\220l\202\252\202\334\202\276\214\273\202\352\202\304\202\261\202\310"
    "\202\242\202\314\202\305\201A\215\241\211\361\202\340\203\215\203W\203\203\201[\202\306\213\244"
    "\202\311\201uF-ZERO GX \203O\203\211\203\223\203v\203\212\201v\202\311\216Q\220\355\202\265\202"
    "\275\201B\216\363\216\346\220l\202\252\214\273\202\352\202\351\221O\202\311\203O\203\211\203\223"
    "\203v\203\212\202\305\227D\217\237\202\265\202\304\201A\221\274\220l\202\314\202\340\202\314\202"
    "\305\202\315\202\310\202\255\216\251\225\252\216\251\220g\202\314\201uF-ZERO\201v\203}\203V\203"
    "\223\202\360\216\350\202\311\223\374\202\352\202\346\202\244\202\306\212\346\222\243\202\301\202"
    "\304\202\242\202\351\201B"
};
static char bio27[6][2048] = {
BIO_HEAD("Sex:Male Age:41\n")
    "Roger is a galactic deliveryman famous for his policy of " TEXT("\"", "&quot;") "No consignment too d"
    "angerous!" TEXT("\"", "&quot;") " He's set to enter the race again with Draq in machines of unknown ownership. While D"
    "raq is a huge F-ZERO fan, Roger himself isn't too interested in it. For Roger, finding the prope"
    "r owner of the machines so that he can complete his deliveries is the overall goal of the compet"
    "ition. ",
#if VERSION == VERSION_PAL
"Roger ist ein galaktischer Lieferant, der f\374r sein Motto ber\374hmt ist: \"Kein Auftrag ist zu gef\344hrl"
    "ich!\" Er nimmt erneut, wie Draq, mit fremden Gleitern am Rennen teil. W\344hrend Draq ein riesiger Fan von "
    "F-ZERO ist, h\344lt sich Rogers Interesse in Grenzen. F\374r ihn z\344hlt nur, den rechtm\344\337igen Eigent"
    "\374mer der Gleiter zu finden und somit seinen Lieferauftrag erfolgreich zu beenden. ",
"Roger est un livreur galactique dont le mot d'ordre est qu'il n'existe pas de livraison trop dangereuse! Il "
    "prend part aux courses F-ZERO aux c\364t\351s de Draq \340 bord de machines dont les propri\351taires sont i"
    "nconnus. Alors que Draq est un v\351ritable fan de F-ZERO, Roger n'est pas plus emball\351 que \347a et ne v"
    "oit en ces courses que le moyen de retrouver les v\351ritables propri\351taires de ces machines. Terminer sa"
    " livraison est donc la seule raison qui le pousse \340 concourir.",
"Roger es un repartidor intergal\341ctico que se ha hecho famoso con el lema \"\241Ninguna entrega es demasia"
    "do arriesgada!\". Una vez m\341s, va a competir junto a Draq, pilotando una nave de propietario desconocido."
    " Draq es un gran aficionado a F-ZERO, mientras que al propio Roger no se interesa demasiado por estas lides."
    " Para \351l, el verdadero objetivo de la competici\363n es encontrar al propietario de la nave, de forma que"
    " pueda dar por concluido este encargo.",
"Roger \350 un fattorino galattico, conosciuto per il suo motto: \201gNessuna consegna \350 troppo pericolosa"
    "!\201h.  \310 pronto ad entrare in corsa con Draq usando delle vetture di propriet\340 incerta. Al contrario"
    " di Draq, che adora F-ZERO, Roger non se ne interessa particolarmente. Per lui, trovare i proprietari delle "
    "vetture, per poterle finalmente consegnare \350 il vero obiettivo della competizione.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:41\215\316\n\226{\220E\202\315\230f\220\257\212\324\211^"
    "\221\227\213\306\216\322\202\305\201A\201u\227\212\202\334\202\352\202\352\202\316\202\307\202"
    "\361\202\310\212\353\214\257\202\310\202\340\202\314\202\340\211^\202\324\201v\202\306\202\242"
    "\202\244\203|\203\212\203V\201[\202\360\216\235\202\301\202\304\202\242\202\351\201B\221O\211"
    "\361\202\311\210\370\202\253\221\261\202\253\201A\221\212\226_\202\314\203h\203\211\203N\202\311"
    "\202\302\202\253\202\240\202\301\202\304\201A\216\363\216\346\220l\225s\226\276\202\314\211\327"
    "\225\250\201uF-ZERO\201v\203}\203V\203\223\202\360\213\354\202\350\201A\203\214\201[\203X\202"
    "\311\216Q\220\355\202\265\202\304\202\242\202\351\201B\221\212\226_\202\314\203h\203\211\203N"
    "\202\315\224M\227\363\202\310\201uF-ZERO\201v\203t\203@\203\223\202\276\202\252\201A\203\215\203"
    "W\203\203\201[\216\251\220g\202\315\201uF-ZERO\201v\202\311\221\316\202\265\202\304\201A\202\240"
    "\202\334\202\350\213\273\226\241\202\252\202\310\202\242\201B\216\251\225\252\202\275\202\277"
    "\202\252\217\346\202\301\202\304\202\242\202\351\201uF-ZERO\201v\203}\203V\203\223\202\314\216"
    "\363\216\346\220l\202\360\221\201\202\255\214\251\202\302\202\257\202\276\202\265\202\304\201A"
    "\221\227\202\350\223\315\202\257\202\351\202\261\202\306\202\360\221\346\210\352\202\311\216v"
    "\202\301\202\304\202\242\202\351\215\252\202\301\202\251\202\347\202\314\211^\202\321\211\256"
    "\202\305\202\240\202\351\201B"
};
static char bio28[6][2048] = {
BIO_HEAD("Sex:Male Age:55\n")
    "Dr. Clash is an F-ZERO engineer unable to give up his dream of becoming an F-ZE"
    "RO pilot. He created a special gadget to compensate for his limited athletic abilities" TEXT("", ",") " and, afte"
    "r spending years of research to customize his F-ZERO machine, finally got to race. ",
#if VERSION == VERSION_PAL
"Dr. Clash ist ein F-ZERO Ingenieur, der seinen Traum von der Teilnahme am Grand Prix nicht aufgeben kann. Er"
    " hat ein spezielles Ger\344t entwickelt, das seine unterentwickelten athletischen F\344higkeiten kompensiert"
    ". Nach Jahren der Forschung ist es ihm gelungen, seinen F-ZERO Gleiter so zu modifizieren, dass er am Rennen"
    " teilnehmen kann.",
"Dr. Clash \351tait un ing\351nieur F-ZERO qui ne parvenait pas \340 renoncer \340 son r\352ve de devenir pil"
    "ote de course. Il cr\351a de nombreux gadgets cens\351s compenser ses faibles qualit\351s athl\351tiques et,"
    " apr\350s de nombreuses ann\351es de recherches pour mettre au point sa machine, a finalement r\351ussi \340"
    " participer aux courses.",
"El Dr. Clash es un ingeniero de F-ZERO incapaz de renunciar a su sue\361o de convertirse en piloto. Ide\363 "
    "un artilugio especial para compensar su limitada constituci\363n f\355sica y, tras pasar a\361os personaliza"
    "ndo su nave F-ZERO, finalmente se decidi\363 a competir.",
"Dr. Clash \350 un ingegnere di F-ZERO che ha coltivato da sempre il sogno di diventare un pilota. Per sopper"
    "ire alle sue deficienze atletiche ha creato un meccanismo speciale, ed ora dopo anni di ricerche per persona"
    "lizzare la sua vettura F-ZERO, \350 sceso finalmente in pista.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:55\215\316\n\202\340\202\306\202\340\202\306\202\315\201uF-"
    "ZERO\201v\203}\203V\203\223\202\314\203G\203\223\203W\203j\203A\202\276\202\301\202\275\202\252"
    "\201A\202\342\202\315\202\350\225\\\225\221\221\344\202\311\227\247\202\304\202\351\203p\203C"
    "\203\215\203b\203g\202\326\202\314\226\262\202\360\216\314\202\304\202\347\202\352\202\270\216Q"
    "\220\355\202\265\202\275\201B\216\251\202\347\212J\224\255\202\265\202\275\221\200\217c\225\342"
    "\217\225\213\357\202\305\201A\211^\223\256\225s\221\253\202\314\223\367\221\314\202\360\203t\203"
    "H\203\215\201[\202\265\202\304\202\242\202\351\201B\202\273\202\265\202\304\222\267\224N\201A"
    "\203G\203\223\203W\203j\203A\202\360\202\265\202\304\224|\202\301\202\275\213Z\217p\202\360\221S"
    "\202\304\220\267\202\350\215\236\202\361\202\276\212\256\221S\203I\203\212\203W\203i\203\213\202"
    "\314\216\251\216\345\220\335\214v\203}\203V\203\223\202\311\217\346\202\350\215\236\202\335\201A"
    "\227D\217\237\202\360\221_\202\244\201B"
};
static char bio29[6][2048] = {
BIO_HEAD("Sex:Male Age:Unknown\n")
    "Black Shadow is a cold-blooded king of evil feared by all. However, Captai"
    "n Falcon has seen much success capturing his foot soldiers, and Black Shadow wants nothing more "
    "than to see the end of this meddling bounty hunter, preferably in front of millions of fans. ",
#if VERSION == VERSION_PAL
"Black Shadow ist der kaltbl\374tige K\366nig allen B\366sen, der von allen gef\374rchtet wird. Captain Falco"
    "n ist es jedoch gelungen, seine Fu\337soldaten einzufangen und darum m\366chte Black Shadow nichts lieber, a"
    "ls den Untergang dieses st\366renden Kopfgeldj\344gers, am besten vor den Augen von Millionen von Fans.",
"Black Shadow, ce roi du mal au sang froid, est redout\351 de tous. Seul Captain Falcon ose vraiment se dress"
    "er devant lui. Il d\351tient \340 son palmar\350s l'arrestation d'un grand nombre de ses sbires. Black Shado"
    "w ne souhaite qu'une chose: mettre fin \340 l'ing\351rence du chasseur de primes et, si possible, devant des"
    " millions de fans.",
"Black Shadow es un maestro del mal carente de sentimientos a quien todos temen... Excepto quiz\341s Captain "
    "Falcon, que ha conseguido capturar a muchos de sus sicarios. Black Shadow no desea m\341s que acabar de una "
    "vez por todas con este cazarrecompensas entrometido, preferentemente delante de sus millones de admiradores.",
"Black Shadow \350 uno spietato signore del male, temuto da tutti. Captain Falcon, per\362, \350 riuscito a c"
    "atturare i suoi luogotenenti e non c'\350 niente che Black Shadow voglia di pi\371 che vedere la fine di que"
    "sto noioso cacciatore di taglie. Possibilmente di fronte a milioni di tifosi.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:\225s\226\276\n\225\300\212O\202\352\202\275\227\342\215"
    "\223\202\263\202\306\216c\224E\202\263\202\360\216\235\202\277\201A\221S\211F\222\210\202\305"
    "\215\305\202\340\213\260\202\352\202\347\202\352\202\304\202\242\202\351\210\253\202\314\222\351"
    "\211\244\201B\216\251\225\252\202\314\227L\224\\\202\310\216\350\211\272\202\360\217\334\213\340"
    "\211\322\202\254\202\305\202\240\202\351\203L\203\203\203v\203e\203\223 \203t\203@\203\213\203R"
    "\203\223\202\311\211\275\220l\202\340\225\337\202\334\202\246\202\347\202\352\202\304\201A\210"
    "\253\202\314\214v\211\346\202\360\202\261\202\306\202\262\202\306\202\255\216\327\226\202\202"
    "\263\202\352\202\304\202\242\202\351\201B\202\273\202\314\202\275\202\337\201A\203L\203\203\203v"
    "\203e\203\223 \203t\203@\203\213\203R\203\223\202\360\226\225\216E\202\265\202\346\202\244\202"
    "\306\215l\202\246\202\304\202\242\202\351\201B\211\275\220\347\211\255\202\340\202\314\220l\201X"
    "\202\314\226\332\202\314\221O\202\305\203L\203\203\203v\203e\203\223 \203t\203@\203\213\203R\203"
    "\223\202\360\214\214\215\325\202\350\202\311\217\343\202\260\202\351\202\275\202\337\202\311\201"
    "uF-ZERO X \203O\203\211\203\223\203v\203\212\201v\202\311\216Q\220\355\202\265\202\304\202\253"
    "\202\275\202\314\202\276\202\252\201A\221O\211\361\202\314\203O\203\211\203\223\203v\203\212\202"
    "\305\202\315\213t\202\311\203R\203e\203\223\203p\203\223\202\311\202\342\202\347\202\352\202\304"
    "\202\265\202\334\202\242\201A\202\265\202\251\202\340\227D\217\237\202\334\202\305\202\263\202"
    "\352\202\304\202\265\202\334\202\244\202\306\202\242\202\244\216\270\221\324\202\360\211\211\202"
    "\266\202\304\202\265\202\334\202\301\202\275\201B\215\241\211\361\202\315\225\234\217Q\202\314"
    "\211\212\202\311\224R\202\246\201A\202\307\202\361\202\310\202\261\202\306\202\360\202\265\202"
    "\304\202\305\202\340\203L\203\203\203v\203e\203\223 \203t\203@\203\213\203R\203\223\202\360\223|"
    "\202\265\201A\227D\217\237\202\265\202\346\202\244\202\306\215l\202\246\202\304\202\242\202\351"
    "\201B"
};
static char bio30[6][2048] = {
BIO_HEAD("Sex:Male Age:Unknown\n")
    "This mysterious pilot makes even Black Shadow, the evil emperor, shudder w"
    "ith fear. Since the huge accident four years ago, several F-ZERO pilots have turned up missing" TEXT(": ", "-")
    "in all of the missing-persons investigations conducted by the Space Police, Deathborn was the pr"
    "imary suspect. Deathborn has died three times, but each time was brought back to life by exchang"
    "ing his real body parts for mechanical ones. Through these procedures, he has become essentially"
    " immortal. A device installed within his body allows him to travel freely through space, making "
    "it possible for him to mysteriously appear anywhere at any" TEXT(" ", "") "time. He banishes those he dislikes t"
    "o the outer limits of space where they become drifting vagabonds for all eternity. Deathborn is "
    "plotting to take over the universe" TEXT(". H", "-h") "is plan is to obtain the ultimate power that would allow hi"
    "m to determine life and death on every star as he sees fit. ",
#if VERSION == VERSION_PAL
"Beim Gedanken an diesen mysteri\366sen Piloten l\344uft sogar dem m\344chtigen Kaiser Black Shadow ein kalte"
    "r Schauer \374ber den R\374cken. Nach dem schweren Unfall beim F-ZERO Grand Prix vor vier Jahren, bei dem ei"
    "nige Piloten auf geheimnisvolle Art und Weise verschwanden, galt Deathborn in jedem der F\344lle, die von de"
    "r Weltraumpolizei untersucht wurden, als Hauptverd\344chtiger. Deathborn ist bereits drei Mal gestorben, kam"
    " aber immer wieder zur\374ck, indem er die besch\344digten Teile seines menschlichen K\366rpers durch mechan"
    "ische ersetzte. Durch diese Vorgehensweise ist er praktisch unsterblich. Ein Ger\344t, das in seinen K\366rp"
    "er eingebaut wurde, erm\366glicht es ihm, frei durch Zeit und Raum zu reisen. Dadurch kann er zu jeder Zeit "
    "an jedem beliebigen Ort auftauchen. Diejenigen, die er verabscheut, verbannt er in die unendlichen Weiten de"
    "s Universums, wo sie ein herumstreunendes Vagabundendasein bis in alle Ewigkeit fristen. Deathborn hat sich "
    "zum Ziel gesetzt, das Universum zu beherrschen, indem er die absolute Macht erh\344lt, die es ihm erm\366gli"
    "cht, Herrscher \374ber Leben und Tod nach seinem Ermessen auf allen Planeten zu sein.",
"Ce pilote myst\351rieux et terrifiant arrive m\352me \340 faire trembler de peur Black Shadow, l'Empereur du"
    " Mal. Depuis le terrible accident survenu il y a quatre ans, Deathborn est le suspect principal des enqu\352"
    "tes men\351es par la Police de l'Espace sur la disparition de nombreux pilotes F-ZERO. Deathborn a d\351j"
    "\340 connu la mort par trois fois, mais est toujours revenu \340 la vie en rempla\347ant ses organes par des"
    " pi\350ces m\351caniques. Apr\350s toutes ces transformations, il a quasiment atteint le stade de l'immortal"
    "it\351. Un appareil plac\351 dans son corps lui permet de voyager \340 sa guise \340 travers l'espace et lui"
    " conf\350re ainsi le pouvoir d'appara\356tre n'importe o\371, n'importe quand. Il chasse ses ennemis au-del"
    "\340 des limites de l'univers et les condamne \340 errer tels des vagabonds de l'espace pour l'\351ternit"
    "\351. Deathborn est d\351termin\351 \340 prendre le contr\364le de l'univers; son plan est d'obtenir le pouv"
    "oir ultime qui lui permettrait de d\351cider de la vie et la mort sur chaque \351toile selon son bon vouloir"
    ".",
"Este misterioso piloto logra que incluso Black Shadow, el Emperador del Mal, tiemble de miedo. Desde el gran"
    " accidente que se produjo hace cuatro a\361os, varios pilotos de F-ZERO han desaparecido y, en todas las inv"
    "estigaciones llevadas a cabo por la Polic\355a Espacial Gal\341ctica, Deathborn es el sospechoso principal. "
    "Deathborn ha muerto tres veces, pero fue resucitado en cada una de ellas gracias a la sustituci\363n de miem"
    "bros de su cuerpo por piezas mec\341nicas. Sirvi\351ndose de estos procedimientos, se ha convertido en un se"
    "r pr\341cticamente inmortal. Un dispositivo instalado en el interior de su cuerpo le permite viajar libremen"
    "te por el espacio, por lo que puede aparecer en cualquier lugar de la manera m\341s inesperada. Arroja a tod"
    "os aquellos que le resultan molestos a los confines del espacio, convirti\351ndolos en vagabundos estelares "
    "por toda la eternidad. Deathborn est\341 conspirando para apoderarse del universo. Su plan es adue\361arse d"
    "el poder supremo: el que le permitir\341 repartir la vida y la muerte en cada sistema estelar a su antojo.",
"Questo misterioso pilota \350 capace di far tremare di paura persino Black Shadow, imperatore della violenza"
    ". Dopo lo spaventoso incidente di quattro anni fa, molti corridori di F-ZERO sono misteriosamente scomparsi."
    " Finora, in tutte le indagini condotte dalla Polizia dello Spazio, Deathborn \350 stato il sospetto principa"
    "le. Deathborn \350 morto tre volte, ma in ogni occasione \350 stato riportato in vita grazie alla sostituzio"
    "ne di parti umane con parti meccaniche. A causa di queste operazioni, \350 diventato praticamente immortale."
    " Un meccanismo installato nel suo corpo gli permette di viaggiare liberamente nello spazio, rendendogli poss"
    "ibile apparire e scomparire come e quando vuole. \310 noto per trasportare ai confini dello spazio coloro ch"
    "e non gli vanno a genio, lasciandoli vagare per l'eternit\340. Deathborn vuole conquistare l'universo. Il su"
    "o piano \350 ottenere il potere assoluto per decidere della vita e della morte di ogni stella e pianeta a su"
    "o piacimento.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:\225s\226\276\n\210\253\202\314\222\351\211\244\203u\203"
    "\211\203b\203N \203V\203\203\203h\201[\202\340\213\260\202\352\202\250\202\314\202\314\202\255"
    "\223\344\202\314\203p\203C\203\215\203b\203g\201B\202S\224N\221O\202\314\221\345\216\226\214\314"
    "\210\310\215~\201A\201uF-ZERO\201v\203p\203C\203\215\203b\203g\220\224\226\274\202\252\215s\225"
    "\373\225s\226\276\202\311\202\310\202\351\202\306\202\242\202\244\216\226\214\217\202\252\224"
    "\255\220\266\202\265\202\304\202\250\202\350\201A\202\273\202\314\227e\213^\216\322\202\306\202"
    "\265\202\304\216\236\213\363\214x\216@\202\314\221{\215\270\220\374\217\343\202\311\225\202\202"
    "\251\202\321\217\343\202\252\202\301\202\275\201B\211\337\213\216\202\311\202R\223x\216\200\202"
    "\361\202\276\214o\214\261\202\252\202\240\202\351\202\252\201A\202\273\202\314\223x\202\311\223"
    "\367\221\314\202\360\213@\212B\202\314\203p\201[\203c\202\306\214\360\212\267\202\265\202\304"
    "\202\242\202\253\201A\202\302\202\242\202\311\225s\216\200\220g\202\314\221\314\202\360\216\350"
    "\202\311\223\374\202\352\202\275\202\306\202\242\202\244\201B\216\236\213\363\202\360\216\251"
    "\227R\202\311\210\332\223\256\202\305\202\253\202\351\221\225\222u\202\360\223\340\221\240\202"
    "\265\202\304\202\250\202\350\201A\202\307\202\261\202\311\202\305\202\340\220_\217o\213S\226v"
    "\202\305\214\273\202\352\202\351\201B\202\334\202\275\201A\213C\202\311\223\374\202\347\202\310"
    "\202\242\223z\202\315\216\236\213\363\202\314\211\312\202\304\202\311\221\227\202\350\215\236"
    "\202\335\201A\211i\211\223\202\311\234f\234r\202\246\202\351\225\372\230Q\216\322\202\311\202"
    "\265\202\304\202\265\202\334\202\244\201B\211F\222\210\220\252\225\236\202\360\202\340\202\255"
    "\202\353\202\335\201A\220\257\201X\202\314\220\266\216\200\202\360\202\340\216\251\225\252\202"
    "\314\216v\202\244\202\252\202\334\202\334\202\311\202\305\202\253\202\351\213\206\213\311\202"
    "\314\227\315\202\360\216\350\202\311\223\374\202\352\202\346\202\244\202\306\202\265\202\304\202"
    "\242\202\351\201B"
};
static char bio31[6][2048] = {
BIO_HEAD("Sex:Male Age:65\n")
    "Don Genie is the famous mogul head of the universal traders. He has been arrest"
    "ed countless times for secretly trading in energy resources and weapons. Each time he's arrested"
    ", he's forced to pay a small fortune in bail to get himself free. At this time, it's unknown whe"
    "ther Don is participating in the F-ZERO races because he wants to publicize his trading company "
    "or whether it's just for fun. One thing is for sure, though" TEXT(": ", "-") "it must be related to some sinister"
    " gambling ploy he's put together. It's also rumored that Don Genie has some connection with " TEXT("", "the ") "Blac"
    "k Shadow, the emperor of evil. ",
#if VERSION == VERSION_PAL
"Don Genie ist der ber\374hmte Mogul der Universalh\344ndler. Er wurde bereits mehrmals wegen Schwarzhandel m"
    "it Energieressourcen und wegen Waffenschieberei verhaftet. Jedes Mal muss er ein kleines Verm\366gen als Kau"
    "tion hinterlegen, um freizukommen. Momentan ist noch unklar, ob Don am Grand Prix teilnimmt, um seine Handel"
    "sfirma der \326ffentlichkeit n\344her zu bringen oder einfach nur zum Spa\337. Aber eines ist sicher: Es mus"
    "s mit einem \374blen Gl\374cksspieltrick zu tun haben. Es geht auch das Ger\374cht um,  dass Don Genie in Ve"
    "rbindung zu Black Shadow, dem Kaiser des B\366sen, steht.",
"Don Genie est la fameuse t\352te pensante des n\351gociants universels. Il a \351t\351 arr\352t\351 \340 de "
    "nombreuses reprises pour avoir vendu ill\351galement des armes ainsi que des ressources \351nerg\351tiques. "
    "A chaque arrestation, il doit verser une tr\350s forte caution pour pouvoir \352tre rel\342ch\351. Actuellem"
    "ent, personne ne sait r\351ellement si Don participe aux courses F-ZERO par plaisir ou seulement pour promou"
    "voir sa compagnie de n\351goce. Mais une chose est cependant certaine, il doit y avoir une histoire de paris"
    " et de gros sous derri\350re tout \347a. On raconte \351galement que Don Genie aurait des contacts avec Blac"
    "k Shadow, l'Empereur du Mal.",
"Don Genie es un magnate, la cabeza visible del gremio universal de comerciantes. Ha sido arrestado en incont"
    "ables ocasiones por tr\341fico de armas y recursos energ\351ticos y cada vez se ha visto obligado a entregar"
    " una peque\361a fortuna para conseguir salir en libertad bajo fianza. A d\355a de hoy, se desconoce si Don p"
    "articipa en las carreras de F-ZERO porque quiere dar publicidad a su empresa de comercio o por pura diversi"
    "\363n. Una cosa es segura: tiene que estar relacionado con un siniestro sistema de apuestas que se ha puesto"
    " en marcha. Tambi\351n se rumorea que existe alg\372n tipo de conexi\363n entre Don Genie y Black Shadow, el"
    " Emperador del Mal.",
"Don Genie \350 il famoso mogul capo dei commercianti universali. \310 stato arrestato innumerevoli volte per"
    " commercio proibito di risorse energetiche ed armi. Dopo ogni arresto ha dovuto sborsare una fortuna in bust"
    "arelle per essere liberato. Al momento non \350 ancora chiaro se Don stia partecipando al GP F-ZERO per prom"
    "uovere i suoi commerci, per fare pubblicit\340 alla sua compagnia o solo per puro divertimento. Una cosa "
    "\350 certa, per\362: la sua partecipazione \350 sicuramente legata a qualche oscuro giro di scommesse da lui"
    " creato. Si mormora anche che Don Genie abbia dei contatti con Black Shadow, l'imperatore del male.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:65\215\316\n\211F\222\210\217\244\220l\202\314\216\361\227"
    "\314\202\306\202\265\202\304\227L\226\274\202\310\220l\225\250\201B\203G\203l\203\213\203M\201["
    "\216\221\214\271\202\342\225\272\212\355\202\310\202\307\202\314\221\345\227\312\226\247\224\204"
    "\202\311\202\346\202\350\201A\211\275\223x\202\340\221\337\225\337\202\263\202\352\202\304\202"
    "\253\202\275\202\252\201A\202\273\202\314\223s\223x\201A\215\202\212z\202\314\225\333\216\337"
    "\213\340\202\360\216x\225\245\202\244\202\261\202\306\202\305\221\246\216\337\225\372\202\306"
    "\202\310\202\301\202\304\202\242\202\351\201B\210\253\202\314\222\351\211\244\203u\203\211\203b"
    "\203N \203V\203\203\203h\201[\202\306\202\340\212\326\202\355\202\350\202\252\202\240\202\351"
    "\202\347\202\265\202\242\201B\202\242\202\334\202\314\202\306\202\261\202\353\203\214\201[\203X"
    "\216Q\211\301\202\314\227\235\227R\202\315\201A\214o\211c\202\267\202\351\226f\210\325\217\244"
    "\216\320\202\314\220\351\223`\202\314\202\275\202\337\202\251\201A\222P\202\310\202\351\223\271"
    "\212y\202\310\202\314\202\251\221S\202\255\225s\226\276\202\311\202\310\202\301\202\304\202\242"
    "\202\351\202\252\201A\224\336\202\314\215s\202\255\202\306\202\261\202\353\225K\202\270\201u\202"
    "\250\213\340\226\327\202\257\201v\202\311\227\215\202\336\210\253\215I\202\335\202\252\215s\202"
    "\355\202\352\202\351\202\261\202\306\202\315\212\324\210\341\202\242\202\310\202\242\201B"
};
static char bio32[6][2048] = {
BIO_HEAD("Sex:Male Age:8\n")
    "Digi-boy's real name is Terry Getter, and he's a young genius currently attendin"
    "g Einstein Academy. While he's still just a kid, he's been dubbed Digi-boy because there's no di"
    "gital device he can't deftly use-he's even invented many of his own. He's also analyzed every pa"
    "st F-ZERO race and has subsequently devised a perfect equation to work with his self-built machi"
    "ne so that he can win the next race. In his dictionary, there is no such word as luck. ",
#if VERSION == VERSION_PAL
"Der richtige Name von Digi-boy lautet Terry Getter. Er ist ein junges Genie, der momentan die Einstein Akade"
    "mie besucht. Er ist noch ein Kind und wurde Digi-boy getauft, weil es kein digitales Ger\344t gibt, das er n"
    "icht geschickt bedienen kann. Viele hat er selbst erfunden. Auch hat er jedes der vergangenen F-ZERO Rennen "
    "analysiert und hat schrittweise eine perfekte Gleichung seines selbstentwickelten Gleiters geschaffen, um da"
    "s n\344chste Rennen zu gewinnen. Das Wort Gl\374ck existiert in seinem Wortschatz nicht.",
"Le vrai nom de Digi-boy est Terry Getter. C'est un v\351ritable petit g\351nie qui \351tudie actuellement "
    "\340 l'acad\351mie Einstein. On l'a surnomm\351 Digi-boy car malgr\351 son jeune \342ge, l'\351lectronique e"
    "t l'informatique n'ont aucun secret pour lui, \340 tel point qu'il a d\351j\340 cr\351\351 certains appareil"
    "s lui-m\352me. Il a patiemment analys\351 toutes les courses pass\351es de F-ZERO et a mis au point une \351"
    "quation qui une fois ins\351r\351e dans l'ordinateur de sa machine, devrait lui permettre de remporter toute"
    "s les courses. Le mot chance n'existe apparemment pas dans son dictionnaire.",
"El verdadero nombre de Digi-boy es Terry Gette, un ni\361o prodigio que actualmente asiste a clase en la Aca"
    "demia Einstein. Aunque es tan s\363lo un cr\355o, le han apodado Digi-boy porque no hay aparato digital que "
    "se le resista, e incluso ha llegado a inventar alguno por s\355 mismo. Tambi\351n ha analizado cada carrera "
    "de F-ZERO y calculado la ecuaci\363n com\372n a todas las victorias, que despu\351s ha aplicado a su propia "
    "nave con vistas a ganar la pr\363xima carrera. En su diccionario personal, no existe la palabra \"suerte\".",
"Il vero nome di Digi-boy \350 Terry Getter. \310 un giovane genio che frequenta la rinomata Einstein Academy"
    ". Nonostante sia solo un bambino, \350 stato soprannominato Digi-boy perch\351 non c'\350 strumento elettron"
    "ico che non riesca ad usare con destrezza - oltre ad averne inventati parecchi. Inoltre, ha analizzato i ris"
    "ultati di ogni gara F-ZERO ed ha conseguentemente sviluppato un'equazione perfetta affinch\351, applicata al"
    "la sua vettura, lo aiuti a vincere in gara. Nel suo vocabolario la parola fortuna non esiste.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:8\215\316\n\226{\226\274\203e\203\212\201[ \203Q\203b\203^"
    "\201[\201B\203A\203C\203\223\203V\203\205\203^\203C\203\223\201E\203A\203J\203f\203~\201[\215"
    "\335\212w\222\206\202\314\222\264\223V\215\313\217\255\224N\202\305\202\240\202\350\201A\222n"
    "\213\205\220l\202\314\222\206\202\305\215\305\202\340\215\202\202\242\222m\224\\\216w\220\224"
    "\202\314\216\235\202\277\216\345\202\306\203E\203\217\203T\202\263\202\352\202\304\202\242\202"
    "\351\201B\202\334\202\276\216q\213\237\202\305\202\315\202\240\202\351\202\252\201A\202\240\202"
    "\347\202\344\202\351\203f\203W\203^\203\213\213@\212\355\202\360\216g\202\242\202\261\202\310"
    "\202\265\201A\202\242\202\353\202\242\202\353\202\310\224\255\226\276\202\360\202\265\202\304"
    "\202\242\202\351\202\261\202\306\202\251\202\347\201A\201u\203f\203W \203{\201[\203C\201v\202"
    "\306\214\304\202\316\202\352\202\351\202\346\202\244\202\311\202\310\202\301\202\275\201B\211"
    "\337\213\216\202\314\203\214\201[\203X\223W\212J\202\360\221S\202\304\225\252\220\315\202\265"
    "\202\304\201A\216\251\225\252\202\252\227D\217\237\202\267\202\351\202\346\202\244\202\311\212"
    "\256\340\370\202\311\203V\203~\203\205\203\214\201[\203g\202\263\202\352\202\275\217\237\227\230"
    "\202\314\225\373\222\366\216\256\202\305\201A\216\251\225\252\202\305\220\335\214v\220\247\215"
    "\354\202\265\202\275\201uF-ZERO\201v\203}\203V\203\223\202\305\201A\203O\203\211\203\223\203v"
    "\203\212\202\311\222\247\202\361\202\305\202\242\202\351\201B\224\336\202\314\216\253\217\221"
    "\202\311\202\315\201u\217\237\225\211\202\315\216\236\202\314\211^\201v\202\306\202\242\202\244"
    "\214\276\227t\202\315\202\310\202\242\201B"
};
static char bio33[6][2048] = {
BIO_HEAD("Sex:Male/Female/Male Age:64\n")
    "These triplets come from the planet Shinar. The average lifespan of"
    " the beings on Shinar is 200 years, extremely long compared to that of earthlings. However, even"
    " after reaching adulthood, they remain quite small. Using telepathy, they don't need to speak to"
    " communicate. Dai, San, and Gen have incredible teamwork skills and an amazing ability to operat"
    "e their machine as one. Dai takes care of handling, San handles navigation, and Gen handles acce"
    "leration and braking. ",
#if VERSION == VERSION_PAL
"Diese Drillinge kommen vom Planeten Shinar. Die durchschnittliche Lebenserwartung auf Shinar liegt bei 200 J"
    "ahren. Das ist sehr lange im Vergleich zu Erdenbewohnern. Selbst wenn sie erwachsen sind, bleiben sie dennoc"
    "h recht kleinw\374chsig. Da sie Telepathie einsetzen, m\374ssen sie nicht miteinander sprechen, um zu kommun"
    "izieren. Dai, San und Gen sind ein eingespieltes Team und sind perfekt im gemeinsamen Umgang mit dem Gleiter"
    ". Dai ist zust\344ndig f\374r die Steuerung, San f\374r die Navigation und Gen k\374mmert sich um die Beschl"
    "eunigung und das Verz\366gern.",
"Ces tripl\351s viennent de la plan\350te Shinar. L'esp\351rance de vie moyenne des habitants de Shinar est d"
    "e 200 ans, ce qui est extr\352mement long compar\351 \340 celle des terriens. Ils conservent leur petite tai"
    "lle m\352me en atteignant l'\342ge adulte. Ils ne parlent pas et utilisent la t\351l\351pathie pour communiq"
    "uer. Dai, San et Gen travaillent en parfait accord et ma\356trisent leur machine comme s'ils ne formaient qu"
    "'un seul et unique pilote. Dai est \340 la direction, San g\350re la navigation et Gen s'occupe des freins e"
    "t de l'acc\351l\351rateur.",
"Estos trillizos provienen del planeta Shinar. Los habitantes de Shinar viven unos 200 a\361os, una esperanza"
    " de vida extremadamente larga en comparaci\363n con la de los habitantes de la Tierra. Sin embargo, incluso "
    "una vez llegada la madurez, siguen teniendo una corta estatura. Gracias a sus capacidades telep\341ticas, no"
    " necesitan hablar para comunicarse. Dai, San y Gen poseen una gran capacidad de trabajo en equipo y una asom"
    "brosa habilidad para manejar su nave como si fuesen uno. Dai es el piloto, San la copiloto y Gen se encarga "
    "de acelerar y frenar.",
"Questo trio proviene dal pianeta Shinar. La vita media su Shinar \350 di 200 anni; estremamente lunga se par"
    "agonata a quella degli umani. La loro statura per\362, rimane piuttosto bassa anche raggiunta l'et\340 adult"
    "a. Grazie alla telepatia, non hanno bisogno di parlare per comunicare. Dai, San e Gen hanno un'incredibile c"
    "apacit\340 di lavorare in squadra e una stupenda capacit\340 di condurre la macchina all'unisono. Dai si occ"
    "upa di guidare, San pensa alla navigazione e Gen frena e accelera.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j\201E\217\227\201E\222j \224N\227\356:64\215\316\n\203`\203\203\203C\203i"
    "\203\213\220\257\202\314\216O\202\302\216q\201B\224\336\202\347\201u\203`\203\203\203C\203i\203"
    "\213\220\257\220l\201v\202\315\201A\225\275\213\317\216\365\226\275\202\315200\215\313\202\306"
    "\222n\213\205\220l\202\306\224\344\202\327\202\351\202\306\222\267\220\266\202\253\202\276\202"
    "\252\201A\221\345\220l\202\311\202\310\202\301\202\304\202\340\224\361\217\355\202\311\217\254"
    "\225\277\202\310\221\314\214^\202\305\202\251\202\355\202\242\202\347\202\265\202\242\201B\203e"
    "\203\214\203p\203V\201[\202\360\216g\202\242\201A\202\250\214\335\202\242\202\311\230b\202\263"
    "\202\310\202\255\202\304\202\340\210\323\216u\202\314\221a\222\312\202\252\202\305\202\253\201A"
    "\203`\201[\203\200\203\217\201[\203N\202\315\224\262\214Q\202\305\202\240\202\350\201A\202\306"
    "\202\304\202\340\202R\220l\202\252\225\252\222S\215\354\213\306\202\305\221\200\215\354\202\265"
    "\202\304\202\242\202\351\202\306\202\315\216v\202\246\202\310\202\242\203h\203\211\203C\203r\203"
    "\223\203O\203e\203N\203j\203b\203N\202\360\214\251\202\271\202\351\201B\203_\203C\202\315\203n"
    "\203\223\203h\203\212\203\223\203O\201A\203T\203\223\202\315\203i\203r\203Q\201[\203V\203\207"
    "\203\223\202\306\203u\201[\203X\203g\201A\203Q\203\223\202\315\203A\203N\203Z\203\213\202\306"
    "\203u\203\214\201[\203L\202\360\202\273\202\352\202\274\202\352\222S\223\226\202\265\202\304\202"
    "\242\202\351\201B"
};
static char bio34[6][2048] = {
BIO_HEAD("Sex:Male Age:Unknown\n")
    "Spade is a circus performer and an accomplished magician. He has decided t"
    "o take up racing in order to win enough money to rescue the circus from its financial difficulti"
    "es. His racing techniques are risky and sometimes amazing, but he's quite fickle and will someti"
    "mes drop out of a race suddenly or not run it seriously. As a result, his overall record isn't t"
    "hat great. Nobody, not even his friends at the circus, have seen the face behind Spade's mask. ",
#if VERSION == VERSION_PAL
"Spade ist ein Zirkusartist und ein verdienter Zauberer. Er hat sich entschlossen, am Grand Prix teilzunehmen"
    ", um mit dem Preisgeld dem Zirkus aus seiner finanziellen Misere zu helfen. Sein Rennstil ist riskant und ma"
    "nchmal bemerkenswert, aber er ist recht wankelm\374tig und manchmal bricht er ein Rennen pl\366tzlich ab ode"
    "r l\344sst den n\366tigen Ernst vermissen. Daraus resultiert seine nicht besondere Allzeitstatistik. Niemand"
    ", auch nicht seine Freunde beim Zirkus, haben je das Gesicht hinter der Maske gesehen.",
"Spade est un artiste de cirque et un magicien accompli. Il participe au Grand Prix pour gagner l'argent qui "
    "lui permettrait de sauver son cirque de la faillite. Sa technique de pilotage est risqu\351e et souvent tr"
    "\350s impressionnante, mais il est tellement capricieux qu'il est capable d'arr\352ter soudainement de couri"
    "r ou de ne pas participer s\351rieusement. Sa moyenne g\351n\351rale n'est donc pas si bonne. Personne, et p"
    "as m\352me ses amis du cirque, n'a jamais pu voir le visage qui se cache derri\350re son masque.",
"Spade es un artista de circo y un consumado mago. Ha decidido tomar parte en las carreras para ganar suficie"
    "nte dinero y sacar a su circo del bache econ\363mico en el que se encuentra. Su t\351cnica de conducci\363n "
    "es arriesgada y en ocasiones resulta asombrosa, pero en general es m\341s bien poco constante: es frecuente "
    "que se retire repentinamente de la competici\363n o no se tome en serio una carrera. Como consecuencia, sus "
    "marcas totales no son particularmente brillantes. Nadie, ni siquiera sus compa\361eros del circo, han visto "
    "el rostro que se esconde tras su m\341scara.",
"Spade \350 un artista circense ed un mago esperto. Ha iniziato a correre con l'intento di accumulare abbasta"
    "nza denaro per risollevare il circo dalle sue difficolt\340 finanziarie. Le sue tecniche di gara sono rischi"
    "ose e spesso spettacolari, ma \350 un po' volubile e a volte si ritira da una gara o non si impegna fino in "
    "fondo. Cos\354, i suoi risultati non sono stati impressionanti. Nessuno sa chi si nasconda dietro la sua mas"
    "chera, neppure i suoi amici nel circo.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:\225s\226\276\n\203T\201[\203J\203X\222c\202\305\216\350"
    "\225i\202\360\224\342\230I\202\265\202\304\202\242\202\351\212\357\217p\216t\201B\214o\211c\215"
    "\242\223\357\202\311\202\240\202\351\203T\201[\203J\203X\222c\202\360\227\247\202\304\222\274"
    "\202\267\216\221\213\340\217W\202\337\202\314\202\275\202\337\202\311\216Q\220\355\202\265\202"
    "\275\202\347\202\265\202\242\201B\221\226\215s\203e\203N\203j\203b\203N\202\315\203g\203\212\203"
    "b\203L\201[\202\305\220\246\202\334\202\266\202\242\202\340\202\314\202\360\212\264\202\266\202"
    "\351\202\252\201A\226{\220l\202\252\213C\202\334\202\256\202\352\202\310\220\253\212i\202\314"
    "\202\275\202\337\201A\223r\222\206\202\305\216\216\215\207\202\360\225\372\212\374\202\265\202"
    "\304\226{\213C\202\305\221\226\202\347\202\310\202\242\202\306\202\253\202\252\202\240\202\351"
    "\202\275\202\337\201A\222\312\216Z\220\254\220\321\202\315\210\253\202\242\201B\202\334\202\275"
    "\201A\203}\203X\203N\202\311\225\357\202\334\202\352\202\275\202\273\202\314\221f\212\347\202"
    "\311\202\302\202\242\202\304\202\315\201A\203T\201[\203J\203X\222c\202\314\222\207\212\324\202"
    "\275\202\277\202\340\212\334\202\337\202\304\222N\202\340\222m\202\347\202\310\202\242\201B"
};
static char bio35[6][2048] = {
BIO_HEAD("Sex:Male Age:10\n")
    "Daigoroh is the only son of Samurai Goroh. He's so bad that even his father can"
    "'t keep him under control. Daigoroh is a master swordsman and loves to run riot with his sword w"
    "hipping through the air. He has immense respect for his father and will boast about him regardin"
    "g any subject. He hopes to earn the praise of his father by defeating Captain Falcon, his father"
    "'s biggest enemy. As a pilot, he has more aptitude and potential than his father, and many are e"
    "agerly waiting to see what kind of pilot he grows up to be. ",
#if VERSION == VERSION_PAL
"Daigoroh ist der einzige Sohn von Samurai Goroh. Er ist so verzogen, dass ihn nicht einmal sein Vater unter "
    "Kontrolle halten kann. Daigoroh ist ein Meister des Schwertkampfes und liebt es, mit dem Schwert schwingend "
    "f\374r Aufruhr zu sorgen. Er respektiert seinen Vater sehr und gibt mit ihm an, egal worum es sich handelt. "
    "Durch einen Sieg \374ber Captain Falcon, den gr\366\337ten Feind seines Vaters, hofft er auf Lob von ihm. Se"
    "ine Begabung und sein Potential als Pilot sind gr\366\337er, als die seines Vaters und viele warten gespannt"
    " darauf, was f\374r ein Pilot er wird, wenn er erwachsen ist.",
"Daigoroh est le fils unique de Samurai Goroh. Il est si turbulent que m\352me son p\350re ne parvient pas "
    "\340 le calmer. Daigoroh ma\356trise parfaitement le maniement de l'\351p\351e et il ne manque pas une occas"
    "ion de le prouver en fendant l'air de son sabre. Il a le plus grand respect envers son p\350re et ne cesse d"
    "e s'en vanter quelle que soit la situation. Il esp\350re gagner la reconnaissance de Goroh en battant Captai"
    "n Falcon, le plus grand ennemi de son p\350re. En tant que pilote, son potentiel est plus \351lev\351 que ce"
    "lui de Goroh, et nombreux sont ceux qui patientent pour voir quel type de pilote il deviendra en grandissant"
    ". ",
"Daigoroh es el \372nico hijo de Samurai Goroh y es tan malvado que ni su padre lo puede meter siempre en ver"
    "eda. Daigoroh es un maestro espadach\355n y disfruta desenvainando su espada para montar buenos jaleos. Sien"
    "ts un inmenso respeto por su padre y presume de \351l siempre que tiene ocasi\363n. Su sue\361o es ganarse s"
    "u aprobaci\363n derrotando a su mayor enemigo, Captain Falcon. Como piloto, demuestra m\341s capacidad y pot"
    "encial que su padre. Muchos est\341n deseando ver hasta d\363nde llegar\341 con el tiempo. ",
"Daigoroh \350 l'unico figlio di Samurai Goroh. \310 talmente scalmanato che neppure suo padre riesce a tener"
    "lo sotto controllo. Daigoroh \350 un esperto spadaccino, e adora correre fendendo l'aria con la spada. Ha un"
    " enorme rispetto per suo padre e si vanta sempre di lui a prescindere dall'argomento. Spera di guadagnarsi l"
    "a sua ammirazione, sconfiggendo Captain Falcon, l'acerrimo nemico di suo padre. Come pilota \350 pi\371 port"
    "ato del suo pap\340 ed ha un buon potenziale. Molti attendono di vedere cosa riuscir\340 a fare crescendo.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:10\215\316\n\203T\203\200\203\211\203C \203S\203\215\201["
    "\202\314\202\320\202\306\202\350\221\247\216q\202\276\202\252\201A\225\203\220e\202\305\202\240"
    "\202\351\203S\203\215\201[\202\311\202\340\216\350\202\252\225\211\202\246\202\310\202\242\202"
    "\331\202\307\202\314\210\253\203K\203L\202\305\202\240\202\351\201B\214\225\217p\202\252\223\276"
    "\210\323\202\305\201A\223\201\202\360\220U\202\301\202\304\226\\\202\352\211\361\202\351\201B"
    "\225\203\220e\202\360\202\306\202\304\202\340\221\270\214h\202\265\202\304\202\250\202\350\201A"
    "\211\275\202\251\202\311\202\302\202\257\202\304\225\203\220e\202\314\216\251\226\235\230b\202"
    "\360\202\267\202\351\201B\225\203\220e\202\314\217h\223G\202\305\202\240\202\351\203L\203\203"
    "\203v\203e\203\223 \203t\203@\203\213\203R\203\223\202\360\202\242\202\302\202\251\216\251\225"
    "\252\202\305\223|\202\265\202\304\201A\225\203\220e\202\311\202\331\202\337\202\304\202\340\202"
    "\347\202\250\202\244\202\306\216v\202\301\202\304\202\242\202\351\201B\201uF-ZERO\201v\203p\203C"
    "\203\215\203b\203g\202\306\202\265\202\304\202\314\221f\216\277\202\315\225\203\220e\202\346\202"
    "\350\202\340\215\202\202\273\202\244\202\305\201A\215\241\214\343\202\252\212y\202\265\202\335"
    "\202\310\221\266\215\335\202\305\202\240\202\351\201B"
};
static char bio36[6][2048] = {
BIO_HEAD("Sex:Female Age:16\n")
    "Princia Ramode is the princess of the Desert Kingdom on the Planet Magica, a "
    "society with highly advanced scientific knowledge. Her characteristic curiosity often leads her "
    "into mischief and often gets her into dangerous predicaments. In order to increase her wisdom an"
    "d life experience before becoming queen, she secretly ran off with her servants on an adventure "
    "to a host of other planets. When she arrived on Earth, she happened to catch a glimpse of an F-Z"
    "ERO Grand Prix and whimsically decided that she, too, wanted to race. Knowing that no amount of "
    "persuasion will budge her once she sets her mind on something, her servants were left with no ch"
    "oice but to prepare a machine that fully utilized the scientific technology of Magica. ",
#if VERSION == VERSION_PAL
"Princia Ramode ist die Prinzessin des W\374stenk\366nigreichs auf dem Planeten Magica, einer hochentwickelte"
    "n Gesellschaft mit enormem Forschungswissen. Ihre ber\374chtigte Neugier veranlasst sie, oft Schabernack zu "
    "treiben und bringt sie h\344ufig in prek\344re Situationen. Um ihre Weisheit und Lebenserfahrung ehe sie K"
    "\366nigin wird noch zu schulen, rannte sie heimlich mit ihren Dienern weg, um auf einigen anderen Planeten A"
    "benteuer zu erleben. Als sie auf die Erde kam, sah sie zuf\344llig den F-ZERO Grand Prix und hat spontan ent"
    "schieden, daran teilzunehmen.  Da sie wussten, dass man ihr nichts ausreden kann, was sie sich einmal in den"
    " Kopf gesetzt hat, haben ihre Diener unter Ausnutzung der modernen Technologie von Magica einen Gleiter geba"
    "ut.",
"Princia Ramode est la princesse du Royaume du D\351sert de la plan\350te Magica, une soci\351t\351 technolog"
    "iquement tr\350s d\351velopp\351e. Sa curiosit\351 compulsive lui cause souvent des probl\350mes et la condu"
    "it souvent dans des situations p\351rilleuses. Pour obtenir suffisamment d'exp\351rience et de sagesse avant"
    " son accession au tr\364ne, elle d\351cida de partir secr\350tement avec quelques-uns de ses servants pour v"
    "oyager de plan\350te en plan\350te. Cette aventure la conduisit jusque sur la Terre o\371 elle d\351couvrit "
    "le Grand Prix F-ZERO et d\351cida dans un caprice qu'elle deviendrait pilote. Sachant que tous les efforts d"
    "u monde ne parviendraient pas \340 la faire changer d'avis, ses servants n'eurent pas d'autre choix que de l"
    "ui pr\351parer une machine en utilisant toutes les derni\350res technologies de Magica.",
"Princia Ramode es la princesa del Reino del Desierto del planeta Magica, una sociedad poseedora de avanzados"
    " conocimientos cient\355ficos. Su insaciable curiosidad la suele llevar a cometer muchas diabluras y la mete"
    " en m\341s de un apuro. Para adquirir sabidur\355a y experiencia antes de convertirse en reina, se embarc"
    "\363 en una aventura secreta que la llevar\355a por una serie de planetas. Al llegar a la Tierra, la casuali"
    "dad quiso que viera fugazmente un Grand Prix de F-ZERO y se encaprichara con participar en la competici\363n"
    ". Sabedores de que nada la disuadir\355a una vez tomada una decisi\363n, sus sirvientes no tuvieron m\341s s"
    "alida que poner a punto una nave dotada de todos los avances cient\355ficos y tecnol\363gicos de Magica.",
"Princia Ramode \350 la principessa del Regno del Deserto del pianeta Magica, una societ\340 dalle avanzate c"
    "onoscenze tecnologiche. La sua curiosit\340 giovanile spesso la mette in cattiva luce conducendola in situaz"
    "ioni di grande imbarazzo. Per divenire pi\371 saggia e accumulare maggiori esperienze prima di essere incoro"
    "nata regina, \350 fuggita insieme ai suoi servitori per un'avventura su una girandola di pianeti. Giunta sul"
    "la terra, le \350 capitato di osservare un GP F-ZERO e su due piedi ha deciso di partecipare. I suoi servito"
    "ri, sapendo che nulla avrebbe potuto dissuaderla, non hanno avuto altra scelta che costruirle una vettura ch"
    "e sfruttasse tutte le conoscenze tecnologiche di Magica.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\217\227 \224N\227\356:16\215\316\n\211\310\212w\202\252\224\361\217\355\202"
    "\311\224\255\223W\202\265\202\304\202\242\202\351\203}\203W\203J\201[\203\213\220\257\202\314"
    "\203f\203U\201[\203g\211\244\215\221\202\314\202\250\225P\202\263\202\334\202\276\202\252\201A"
    "\216\235\202\277\221O\202\314\215D\212\357\220S\202\252\215\320\202\242\202\265\202\304\201A\202"
    "\242\202\302\202\340\212\353\214\257\202\310\226\332\202\311\221\230\213\366\202\267\202\351\201"
    "B\214\273\215\335\201A\211\244\217\227\202\306\202\310\202\351\221O\202\311\202\242\202\353\202"
    "\242\202\353\202\310\222m\216\257\202\342\221\314\214\261\202\360\223\276\202\351\202\275\202"
    "\337\202\311\201A\211\306\227\210\202\306\213\244\202\311\202\250\224E\202\321\202\305\217\224"
    "\215\221\201i\220\257\201j\226\237\227V\202\314\227\267\202\311\217o\202\304\202\242\202\351\201"
    "B\202\265\202\251\202\265\222n\213\205\202\311\227\247\202\277\212\361\202\301\202\275\215\333"
    "\201A\201uF-ZERO\203O\203\211\203\223\203v\203\212\201v\202\360\202\262\212\317\227\227\202\311"
    "\202\310\202\350\201A\216\251\202\347\203\214\201[\203X\202\311\217o\217\352\202\265\202\275\202"
    "\242\202\306\202\355\202\252\202\334\202\334\202\360\214\276\202\242\217o\202\265\202\275\201B"
    "\202\355\202\252\202\334\202\334\202\360\214\276\202\242\217o\202\265\202\275\202\347\203e\203R"
    "\202\305\202\340\223\256\202\251\202\310\202\242\220\253\212i\202\305\202\240\202\351\202\261"
    "\202\306\202\360\217n\222m\202\265\202\304\202\242\202\351\211\306\227\210\202\275\202\277\202"
    "\315\201A\216d\225\373\202\310\202\255\203}\203W\203J\201[\203\213\220\257\202\314\211\310\212w"
    "\213Z\217p\202\314\220\210\202\360\214\213\217W\202\265\202\275\201uF-ZERO\201v\203}\203V\203"
    "\223\202\360\227p\210\323\202\265\202\275\202\314\202\276\202\301\202\275\201B"
};
static char bio37[6][2048] = {
BIO_HEAD("Sex:Female Age:14\n")
    "Lily is affiliated with the reserves of the Galactic Space Forces and has rec"
    "eived extensive warfare training since shortly after she was born. She has always received excel"
    "lent marks in her training classes and has even participated in recent skirmishes as emergency s"
    "upport. While she sometimes displays the air of a naive little girl, she strictly obeys every co"
    "mmand of her superior officers and aims to execute all of her responsibilities perfectly, regard"
    "less of their nature. Lily has entered the F-ZERO competition simply as part of her training. Sh"
    "e hopes to polish her snap decision-making skills under pressure. ",
#if VERSION == VERSION_PAL
"Lily hat eine Schw\344che f\374r die Reservisten der Galaktischen Weltraumtruppen und genoss bereits kurz na"
    "ch ihrer Geburt ausgiebiges Kampftraining. Ihre Bewertungen in den Trainingskursen waren stets gut und sie h"
    "at sogar vor kurzem in echten Eins\344tzen als Notunterst\374tzung ausgeholfen. Obwohl sie manchmal den Eind"
    "ruck des naiven, kleinen M\344dchens erweckt, befolgt sie jeden Befehl, den ihr ein H\366herrangiger erteilt"
    " und versucht, ihren Verantwortlichkeiten perfekt nachzukommen, egal worum es sich handelt. Lily nimmt nur a"
    "us Trainingsgr\374nden am F-ZERO Grand Prix teil. Sie hofft, dadurch ihre Entscheidungskraft unter Druck zu "
    "verbessern.",
"Lily est r\351serviste dans les Forces Galactiques et suit un entra\356nement au combat depuis son plus jeun"
    "e \342ge. Elle a toujours obtenu de tr\350s bonnes notes au cours de sa formation et a m\352me fait partie d"
    "es renforts d'urgence qui durent intervenir lors des derni\350res escarmouches. Bien qu'elle fasse parfois p"
    "enser \340 une petite fille na\357ve, elle ob\351it aveugl\351ment au moindre des ordres de ses sup\351rieur"
    "s, quelle que soit leur nature et jusqu'\340 ce que son devoir soit accompli. La pr\351sence de Lily au Gran"
    "d Prix F-ZERO fait partie de sa formation. Elle esp\350re bien pouvoir am\351liorer sa capacit\351 \340 pren"
    "dre des d\351cisions sous la pression.",
"Lily forma parte de las fuerzas de reserva del Ej\351rcito Espacial Gal\341ctico y, desde su m\341s tierna i"
    "nfancia, ha recibido un entrenamiento de combate intensivo. Siempre ha destacado en los entrenamientos e inc"
    "luso ha tomado parte en las recientes escaramuzas de la unidad de apoyo de emergencia. Aunque su aspecto es "
    "el de una ni\361a joven e inocente, obedece sin rechistar cada orden de sus superiores, cumpli\351ndolas a l"
    "a perfecci\363n independientemente de la naturaleza de las mismas. Lily participa en la competici\363n de F-"
    "ZERO como parte de su entrenamiento. Espera pulir su capacidad de toma r\341pida de decisiones en situacione"
    "s de estr\351s.",
"Lily fa parte delle riserve della Forza Galattica ed ha ricevuto, fin dalla nascita, un'educazione improntat"
    "a alla guerra. Ha sempre ottenuto voti eccellenti nelle sue prove d'allenamento, e di recente ha anche parte"
    "cipato a delle battaglie come supporto d'emergenza. Nonostante a volte appaia come un'innocua ragazza, in re"
    "alt\340 obbedisce perfettamente ad ogni ordine dei suoi superiori ed aspira ad eseguire perfettamente ogni s"
    "uo compito, qualunque esso sia. Lily partecipa alla competizione di F-ZERO come parte del suo allenamento. S"
    "pera di affinare la sua abilit\340 di prendere rapide decisioni sotto pressione.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\217\227 \224N\227\356:14\215\316\n\213\342\211\315\211F\222\210\230A\226M\214R"
    "\202\314\227\\\224\365\225\224\221\340\202\311\217\212\221\256\202\265\202\304\202\250\202\350"
    "\201A\220\266\202\334\202\352\202\275\202\306\202\253\202\251\202\347\211\337\215\223\202\310"
    "\220\355\223\254\214P\227\373\202\360\216\363\202\257\202\304\202\242\202\351\201B\214P\227\373"
    "\216\236\202\314\220\254\220\321\202\315\224\361\217\355\202\311\227D\217G\202\305\201A\215\305"
    "\213\337\202\315\213\331\213}\216\236\202\314\203T\203|\201[\203g\202\306\202\265\202\304\216"
    "\300\220\355\202\311\202\340\216Q\211\301\202\265\202\304\202\242\202\351\201B\216\236\220\334"
    "\201A\223V\220^\340\243\226\237\202\310\217\255\217\227\202\347\202\265\202\242\210\352\226\312"
    "\202\360\214\251\202\271\202\351\202\306\202\253\202\340\202\240\202\351\202\252\201A\216i\227"
    "\337\212\257\202\251\202\347\202\314\226\275\227\337\202\311\202\315\220\342\221\316\225\236\217"
    "]\202\265\201A\221P\210\253\202\314\213\346\225\312\202\310\202\255\224C\226\261\202\314\220\213"
    "\215s\202\314\202\335\202\360\226\332\225W\202\311\202\265\202\304\202\242\202\351\201B\201uF-ZE"
    "RO\201v\216Q\220\355\202\315\217u\216\236\202\314\224\273\222f\224\\\227\315\202\360\226\201\202"
    "\253\217\343\202\260\202\351\202\275\202\337\202\314\214\265\202\265\202\242\214P\227\373\202"
    "\314\210\352\212\302\202\306\202\265\202\304\215s\202\355\202\352\202\304\202\242\202\351\201B"
};
static char bio38[6][2048] = {
BIO_HEAD("Sex:Male Age:35\n")
    "PJ works as a cabbie for Galaxy Cab, a company whose taxis travel from planet t"
    "o planet all over the universe. As the biggest earner at Galaxy Cab, he demanded an increase in "
    "wages, which resulted in a fight with the owner of the company and wound up earning him a tempor"
    "ary suspension. PJ then saw an article about the F-ZERO races, and it changed his life. He took "
    "all of his savings and transformed his taxi into an F-ZERO machine. Can he really take the drivi"
    "ng skills that he forged as " TEXT("a ", "") "taxi driver and use them to win the Grand Prix\077 ",
#if VERSION == VERSION_PAL
"PJ arbeitet als Taxifahrer f\374r Galaxie Taxi, einer Taxifirma, deren Taxis Fahrg\344ste von Planet zu Plan"
    "et im ganzen Universum bef\366rdert. Da er von allen Fahrern f\374r den gr\366\337ten Teil des Umsatzes vera"
    "ntwortlich war, verlangte er von seinem Chef eine Gehaltserh\366hung, was zu einem heftigen Streit zwischen "
    "ihnen f\374hrte und PJ eine zeitweise Suspendierung vom Dienst einbrachte. Kurz darauf sah PJ einen Artikel "
    "\374ber den F-ZERO Grand Prix und dies ver\344nderte sein Leben total. Er nahm seine gesamten Ersparnisse un"
    "d baute sein Taxi in einen F-ZERO Gleiter um. Reicht seine jahrelange Fahrpraxis als Taxifahrer aus, um den "
    "Grand Prix zu gewinnen?",
"PJ travaille comme chauffeur de taxi chez Galaxy Cab, une compagnie dont les taxis voyagent de plan\350te en"
    " plan\350te \340 travers l'univers. Etant le meilleur employ\351 de cette compagnie, il exigea une augmentat"
    "ion de salaire, ce qui aboutit \340 une grosse querelle avec son patron ainsi qu'\340 une suspension proviso"
    "ire. C'est \340 ce moment que PJ tomba sur un article \340 propos des courses F-ZERO et qu'il d\351cida de c"
    "hanger de vie. Il prit toutes ses \351conomies et transforma son taxi en machine de course F-ZERO. Son plus "
    "grand d\351fi sera d'oublier son style de conduite tranquille que poss\350dent tous les chauffeurs de taxi e"
    "t de pouvoir enfin conduire comme dans une vraie course.",
"PJ trabaja como taxista en Galaxy Cab, una compa\361\355a que dispone de una flota de taxis que viajan de pl"
    "aneta en planeta por todo el universo. Dado que era el que m\341s dinero ganaba con las carreras, pidi\363 u"
    "n aumento de sueldo al due\361o de la compa\361\355a. Este episodio acab\363 en un fuerte enfrentamiento y l"
    "e supuso una suspensi\363n temporal. Fue entonces cuando PJ ley\363 un art\355culo sobre las carreras F-ZERO"
    " y decidi\363 dar un giro a su vida: se gast\363 todos sus ahorros para transformar su taxi en una nave F-ZE"
    "RO. \277Le servir\341 su experiencia como taxista para ganar el Grand Prix?",
"PJ lavora per Galaxy Cab, una compagnia i cui tassisti viaggiano di pianeta in pianeta per tutto l'universo."
    " Essendo il tassista che intasca di pi\371 per Galaxy Cab, ha chiesto un aumento. La richiesta \350 sfociata"
    " in un litigio con il capo della compagnia e gli \350 valsa una sospensione temporanea. \310 stato cos\354 c"
    "he PJ ha letto un articolo sulle corse F-ZERO che gli ha cambiato la vita. Dando fondo a tutti i suoi rispar"
    "mi, ha trasformato il suo taxi in una vettura F-ZERO. Riuscir\340 a far fruttare la sua capacit\340 di guida"
    ", che ha sviluppato come tassista, vincendo un Gran Premio?",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:35\215\316\n\221S\211F\222\210\202\360\202\334\202\275\202"
    "\311\202\251\202\257\202\304\211^\211c\202\265\202\304\202\242\202\351\230f\220\257\212\324\203^"
    "\203N\203V\201[\211\357\216\320\201u\203M\203\203\203\211\203N\203V\201[\201E\203L\203\203\203u"
    "\201v\217\212\221\256\202\314\203^\203N\203V\201[\203h\203\211\203C\203o\201[\201B\201u\203M\203"
    "\203\203\211\203N\203V\201[\201E\203L\203\203\203u\201v\202\311\202\250\202\242\202\304\210\352"
    "\224\324\202\314\211\322\202\254\223\252\202\276\202\301\202\275\224\336\202\315\213\213\227^"
    "\203A\203b\203v\202\360\227v\213\201\202\265\202\304\201A\216\320\222\267\202\306\203P\203\223"
    "\203J\202\360\202\265\202\304\202\265\202\334\202\242\201A\202\265\202\316\202\347\202\255\202"
    "\314\212\324\202\276\202\252\213\336\220T\217\210\225\252\202\360\213\362\202\347\202\301\202"
    "\304\202\265\202\334\202\301\202\275\201B\202\273\202\361\202\310\222\206\201A\202\323\202\306"
    "\226\332\202\311\202\265\202\275\201uF-ZERO\201v\203\214\201[\203X\202\314\213L\216\226\202\311"
    "\202\346\202\301\202\304\201A\224\336\202\314\220l\220\266\202\315\221\345\202\253\202\255\225"
    "\317\202\355\202\351\201B\221S\215\340\216Y\202\360\202\302\202\254\215\236\202\361\202\305\201A"
    "\203^\203N\203V\201[\202\360\201uF-ZERO\201v\203}\203V\203\223\202\311\211\374\221\242\202\265"
    "\202\275\201B\211\312\202\275\202\265\202\304\216d\216\226\202\305\222b\202\246\202\275\203n\203"
    "\223\203h\203\213\202\263\202\316\202\253\202\315\201A\203\214\201[\203X\202\305\202\340\222\312"
    "\227p\202\267\202\351\202\314\202\305\202\240\202\353\202\244\202\251!\077"
};
static char bio39[6][2048] = {
BIO_HEAD("Sex:Unknown Age:Unknown\n")
    "QQQ is a junk robot that was found buried in a scrap pile in a galactic"
    " waste-management facility. It's still unclear why it was discarded there, but it was coincident"
    "ally picked from the heap and repaired by a very able space-police detective named Phoenix and q"
    "uickly became his partner. For a robot, QQQ" PAL_TEXT("\201f", "'") "s construction is quite obsolete, but its artifi"
    "cial intelligence is still considered cutting-edge for any age. QQQ is tortured by the knowledge"
    " that some very important data lies somewhere in its AI programming. Since the robot was damaged"
    " when it was thrown away, its memory cannot currently access it. The truth of the mystery data i"
    "s this: QQQ was brought from the future by Phoenix and has the necessary navigation hardware nee"
    "ded to traverse time. However, if its AI is not repaired " TEXT("(", "\201i") "thereby restoring its memory" TEXT(")", "\201j") ", it will"
    " never be able to return to the future. ",
#if VERSION == VERSION_PAL
"QQQ ist ein Roboter aus M\374ll, der auf einer galaktischen M\374llkippe in einem Stapel Abfall vergraben wu"
    "rde. Es ist immer noch unklar, warum er entsorgt wurde, aber er wurde zuf\344llig aus einem Stapel gezogen u"
    "nd von einem technisch versierten Weltraumpolizisten namens Phoenix, dessen sp\344terer Partner er auch wurd"
    "e, repariert. F\374r einen Roboter ist die Konstruktion von QQQ \374berholt, aber seine k\374nstliche Intell"
    "igenz gilt immer noch als brandneu. QQQ wird von der Tatsache geplagt, dass wichtige Daten versteckt und unz"
    "ug\344nglich irgendwo in seiner KI-Programmierung stecken. Da der Roboter beim Entsorgen besch\344digt wurde"
    ", hat er darauf momentan keinen Zugriff. Die Wahrheit dieser geheimnisvollen Daten ist folgende: QQQ wurde v"
    "on Phoenix aus der Zukunft geholt und verf\374gt \374ber die notwendige Hardware, um durch die Zeit zu reise"
    "n. Wenn seine KI jedoch nicht wieder repariert und somit sein Speicher wiederhergestellt wird, ist es ihm ni"
    "cht m\366glich, in die Zukunft zur\374ckzukehren.",
"Ce tas de ferraille est un robot trouv\351 enfoui au fond d'un tas de d\351chets dans une d\351charge galact"
    "ique. On ne sait pas vraiment pourquoi il se trouvait l\340, mais sa restauration commen\347a lorsque Phoeni"
    "x, un inspecteur de la police de l'espace, tomba dessus. Peu apr\350s, il lui proposa de devenir son co\351q"
    "uipier. Pour un robot, la conception de QQQ est plut\364t obsol\350te, mais son logiciel d'intelligence arti"
    "ficielle est si d\351velopp\351 que personne ne sait vraiment d'o\371 il peut venir. QQQ est tortur\351 par "
    "l'id\351e que des informations tr\350s importantes puissent se trouver enfouies quelque part dans ses circui"
    "ts imprim\351s, mais l'\351tat dans lequel il fut retrouv\351 a rendu toute une partie de sa m\351moire tota"
    "lement inaccessible. En r\351alit\351, QQQ vient du futur et sa m\351moire contient les informations n\351ce"
    "ssaires au voyage temporel. Cependant, si sa m\351moire n'est pas r\351par\351e, il ne pourra jamais retourn"
    "er dans son \351poque. ",
"QQQ fue encontrado entre un mont\363n de chatarra en un desguace intergal\341ctico. A\372n se desconoce c"
    "\363mo lleg\363 a parar all\355, pero la suerte quiso que fuese recogido y reparado por Phoenix, un detectiv"
    "e espacial muy h\341bil que hizo de \351l su compa\361ero. El cuerpo rob\363tico de QQQ parece m\341s bien o"
    "bsoleto, pero su inteligencia artificial est\341 considerada como un producto de \372ltima generaci\363n. QQ"
    "Q vive atormentado, consciente de que unos datos de la mayor importancia yacen ocultos en alg\372n lugar de "
    "la programaci\363n de su IA. Debido a los da\361os que sufri\363 al ser abandonado en el desguace, la memori"
    "a del robot no puede acceder a todos sus archivos. La verdad es que Phoenix hizo venir a QQQ del futuro, de "
    "modo que el robot dispone del hardware necesario para viajar a trav\351s del tiempo. Ahora bien, si no se co"
    "nsigue reparar su IA (restaurando as\355 su memoria), nunca podr\341 volver a su \351poca.",
"QQQ \350 un robot di scarto, trovato sepolto sotto una pila di spazzatura in un'azienda per la gestione dei "
    "rifiuti galattici. Non \350 ancora chiaro chi e perch\351 l'avesse messo l\354, certo \350 che fu raccolto c"
    "asualmente dall'abile poliziotto spaziale Phoenix, e che divenne immediatamente il suo partner. Come robot, "
    "QQQ \350 un modello obsoleto, ma la sua intelligenza artificiale \350 ancora all'avanguardia. QQQ \350 tortu"
    "rato dalla consapevolezza che sepolti nella sua I.A. ci siano dei dati d'importanza capitale. A causa dei da"
    "nni riportati dopo essere stato gettato via, la sua memoria non riesce ad avere accesso a quei dati. La veri"
    "t\340 \350 questa: QQQ \350 stato portato dal futuro da Phoenix e dispone dell'hardware necessario per viagg"
    "iare nel tempo. Per\362 se la sua I.A. non viene riparata, (ottenendo cos\354 l'accesso alla memoria), non s"
    "ar\340 mai in grado di tornare al futuro.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\225s\226\276 \224N\227\356:\225s\226\276\n\211F\222\210\203S\203~\217\210\227"
    "\235\217\352\202\311\220\317\202\334\202\352\202\275\203X\203N\203\211\203b\203v\202\314\222\206"
    "\202\311\226\204\202\340\202\352\202\304\202\242\202\275\203|\203\223\203R\203c\203\215\203{\203"
    "b\203g\201B\202\310\202\272\202\273\202\361\202\310\217\352\217\212\202\311\216\314\202\304\202"
    "\347\202\352\202\304\202\242\202\275\202\314\202\251\202\315\225s\226\276\202\276\202\252\201A"
    "\213\364\221R\202\311\202\340\216\236\213\363\214x\216@\202\314\225q\230r\214Y\216\226\203t\203F"
    "\203j\203b\203N\203X\202\311\217E\202\355\202\352\217C\227\235\202\263\202\352\202\304\201A\224"
    "\336\202\314\221\212\226_\202\311\202\310\202\301\202\275\202\306\202\242\202\244\201B\203\215"
    "\203{\203b\203g\202\306\202\265\202\304\202\314\215\\\221\242\202\315\202\251\202\310\202\350"
    "\202\314\213\214\216\256\202\276\202\252\201A\223\213\215\332\202\263\202\352\202\304\202\242"
    "\202\351\220l\215H\223\252\224]\202\276\202\257\202\315\211\275\220\242\221\343\202\340\220\346"
    "\202\314\203e\203N\203m\203\215\203W\201[\202\360\216g\202\301\202\275\215\202\220\253\224\\\202"
    "\310\202\340\202\314\202\347\202\265\202\242\201B\202\273\202\314\220l\215H\223\252\224]\202\311"
    "\202\315\211\275\202\251\217d\227v\202\310\203f\201[\203^\202\252\213L\230^\202\263\202\352\202"
    "\304\202\242\202\351\202\347\202\265\202\242\202\314\202\276\202\252\201A\216\314\202\304\202"
    "\347\202\352\202\275\202\306\202\253\202\314\217\325\214\202\202\305\214\314\217\341\202\265\202"
    "\304\202\265\202\334\202\242\201A\213L\211\257\221r\216\270\217\363\221\324\202\311\212\327\202"
    "\301\202\304\202\242\202\351\201B\201i\216\300\202\315\203L\203\205\201[\203X\203\212\201[\202"
    "\315\203t\203F\203j\203b\203N\203X\202\252\226\242\227\210\202\251\202\347\230A\202\352\202\304"
    "\202\253\202\275\203\215\203{\203b\203g\202\305\201A\202\263\202\347\202\311\203^\203C\203\200"
    "\203g\203\211\203x\203\213\202\267\202\351\202\275\202\337\202\311\225K\227v\202\310\203i\203r"
    "\203Q\201[\203^\201[\203\201\203J\202\305\202\340\202\240\202\351\202\314\202\276\202\252\201A"
    "\220l\215H\223\252\224]\202\252\216\241\202\301\202\304\213L\211\257\202\252\221h\202\347\202"
    "\310\202\242\202\306\201A\226\242\227\210\202\311\202\340\202\307\202\351\202\261\202\306\202"
    "\252\202\305\202\253\202\310\202\242\202\314\202\276\201B\201j"
};
static char bio40[6][2048] = {
BIO_HEAD("Sex:Male Age:26\n")
    "Phoenix is" TEXT(" a", "") " time traveler who has come back in time from the future. His role "
    "is that of a space detective dispatched to protect the natural progression of time and history. "
    "He came to this era after receiving information that an event would occur in this next F-ZERO Gr"
    "and Prix that would change the history of the entire universe. He's now busy running around in h"
    "is beloved time machine, the Rainbow Phoenix, trying to stop this event before it occurs. ",
#if VERSION == VERSION_PAL
"Phoenix ist ein Zeitreisender, der aus der Zukunft kommt. Er ist eine Art Weltraumkommissar, der den nat\374"
    "rlichen Ablauf von Zeit und Geschichte sch\374tzen soll. Er ist in diese Epoche gereist, weil er Information"
    "en erhielt, dass sich beim n\344chsten F-ZERO Grand Prix etwas ereignet, das die gesamte Geschichte des Univ"
    "ersums ver\344ndert. Nun ist er damit besch\344ftigt, in seinem geliebten Gleiter Rainbow Phoenix herumzud"
    "\374sen, um dieses Ereignis aufzuhalten, ehe es passiert.",
"Phoenix est un voyageur spatio-temporel venant du futur. Sa mission de d\351tective de l'espace est de prot"
    "\351ger le d\351roulement naturel du temps et de l'histoire. Il est arriv\351 dans cette \351poque apr\350s "
    "avoir \351t\351 inform\351 qu'un \351v\351nement risquant de mettre en p\351ril l'histoire de l'univers tout"
    " entier se d\351roulerait durant le prochain Grand Prix F-ZERO. Il doit participer \340 la course \340 bord "
    "de sa machine, le Rainbow Phoenix, et arr\352ter cet \351v\351nement avant m\352me qu'il ne se produise.",
"Phoenix es un viajero llegado del futuro. Se trata de un detective espacial encargado de proteger el transcu"
    "rso normal del tiempo y de la historia. Se desplaz\363 a esta \351poca despu\351s de recibir un soplo que af"
    "irmaba que en esta edici\363n del Grand Prix de F-ZERO se producir\355a un suceso que cambiar\355a completam"
    "ente el curso de la historia del universo. Actualmente est\341 muy ocupado, saltando de una \351poca a otra "
    "en su querida m\341quina del tiempo, la Rainbow Phoenix, e intentando evitar que dicho suceso tenga lugar.",
"Phoenix \350 un viaggiatore temporale proveniente dal futuro. Il suo ruolo \350 quello di detective spaziale"
    " ingaggiato per proteggere il flusso naturale di tempo e storia. \310 giunto fin qui, dopo aver saputo grazi"
    "e ad una soffiata, che nel prossimo GP F-ZERO sarebbe successo qualcosa che avrebbe cambiato la storia dell'"
    "intero universo. Ora, corre con la sua amata macchina del tempo, Rainbow Phoenix, cercando di evitare che tu"
    "tto ci\362 accada.",
#else
"",
"",
"",
"",
#endif
"\220\253\225\312:\222j \224N\227\356:26\215\316\n\203t\203F\203j\203b\203N\203X\202\315\226\242"
    "\227\210\202\314\220\242\212E\202\251\202\347\211\337\213\216\202\311\202\342\202\301\202\304"
    "\202\253\202\275\203^\203C\203\200\203g\203\211\203x\203\211\201[\202\305\202\240\202\350\201A"
    "\220\263\202\265\202\242\227\360\216j\202\314\227\254\202\352\202\360\216\347\202\351\202\275"
    "\202\337\202\311\224h\214\255\202\263\202\352\202\275\216\236\213\363\214x\216@\202\314\225q\230"
    "r\214Y\216\226\202\310\202\314\202\305\202\240\202\351\201B\215\241\211\361\215s\202\355\202\352"
    "\202\351\201uF-ZERO GX \203O\203\211\203\223\203v\203\212\201v\202\305\201A\211F\222\210\221S"
    "\221\314\202\314\227\360\216j\202\252\225\317\202\355\202\301\202\304\202\265\202\334\202\244"
    "\221\345\216\226\214\217\202\252\213N\202\261\202\351\202\306\202\242\202\244\217\356\225\361"
    "\202\360\223\374\216\350\202\265\202\304\201A\202\261\202\314\216\236\221\343\202\311\202\342"
    "\202\301\202\304\202\253\202\275\202\314\202\276\201B\203^\203C\203\200\203}\203V\203\223\202"
    "\305\202\340\202\240\202\351\210\244\213@\201u\203\214\203C\203\223\203{\201[\203t\203F\203j\203"
    "b\203N\203X\201v\202\360\213\354\202\350\201A\221\345\216\226\214\217\202\360\226\242\221R\202"
    "\311\226h\202\262\202\244\202\306\226z\221\226\202\267\202\351\201B"
};
static ProfileMachineText machine00 = {
{
"CY96-Z1\201~1",
#if VERSION == VERSION_PAL
"CY96-Z1\201~1",
"CY96-Z1\201~1",
"CY96-Z1\201~1",
"CY96-Z1\201~1",
#else
"",
"",
"",
"",
#endif
"CY96-Z1\201~1"
},
{
"Cyber Stick, Inc.",
#if VERSION == VERSION_PAL
"Cyber Stick, Inc.",
"Cyber Stick, Inc.",
"Cyber Stick, S.A.",
"Cyber Stick, Inc.",
#else
"",
"",
"",
"",
#endif
"\203T\203C\203o\203X\203e\203B\203b\203N\216\320"
}
};
static ProfileMachineText machine01 = {
{
"FGS-E055S\201~4",
#if VERSION == VERSION_PAL
"FGS-E055S\201~4",
"FGS-E055S\201~4",
"FGS-E055S\201~4",
"FGS-E055S\201~4",
#else
"",
"",
"",
"",
#endif
"FGS-E055S\201~4"
},
{
"Galactic Space Federation / Warplane Research Department",
#if VERSION == VERSION_PAL
"Weltraumf\366deration / Forschungsabteilung Kriegsflugzeuge",
"Galactic Space Federation / Warplane Research Department",
"Federaci\363n Espacial Gal\341ctica / Departamento de Investigaci\363n de Aviaci\363n Militar",
"Federazione Galattica / Sezione Ricerca e Sviluppo",
#else
"",
"",
"",
"",
#endif
"\213\342\211\315\211F\222\210\230A\226M\201@\214R\227p\213@\214\244\213\206\212J\224\255\225\224"
    "\221\340"
}
};
static ProfileMachineText machine02 = {
{
"GF-2614\201~4",
#if VERSION == VERSION_PAL
"GF-2614\201~4",
"GF-2614\201~4",
"GF-2614\201~4",
"GF-2614\201~4",
#else
"",
"",
"",
"",
#endif
"GF-2614\201~4"
},
{
"Kevin Stewart",
#if VERSION == VERSION_PAL
"Kevin Stewart",
"Kevin Stewart",
"Kevin Stewart",
"Kevin Stewart",
#else
"",
"",
"",
"",
#endif
"\203P\203r\203\223\201@\203X\203`\203\205\203\217\201[\203g"
}
};
static ProfileMachineText machine03 = {
{
"RF-2E-SD\201~2",
#if VERSION == VERSION_PAL
"RF-2E-SD\201~2",
"RF-2E-SD\201~2",
"RF-2E-SD\201~2",
"RF-2E-SD\201~2",
#else
"",
"",
"",
"",
#endif
"RF-2E-SD\201~2"
},
{
"F-ZERO Pilot Training School " TEXT("-", "&#8211;") " Machine Design Committee",
#if VERSION == VERSION_PAL
"F-ZERO Fakult\344t f\374r Pilotenausbildung - Abteilung Gleiter-Design",
"F-ZERO Pilot Training School - Machine Design Committee",
"Escuela de Pilotos de F-ZERO - Comit\351 de Dise\361o de Naves",
"Centro Addestramento Piloti F-ZERO - Commissione Sviluppo Vetture",
#else
"",
"",
"",
"",
#endif
"F-ZERO\203p\203C\203\215\203b\203g\227{\220\254\217\212\201@\203}\203V\203\223\220\247\215\354"
    "\216\272"
}
};
static ProfileMachineText machine04 = {
{
"RS-5060\201~2",
#if VERSION == VERSION_PAL
"RS-5060\201~2",
"RS-5060\201~2",
"RS-5060\201~2",
"RS-5060\201~2",
#else
"",
"",
"",
"",
#endif
"RS-5060\201~2"
},
{
"Toraemon Echigoya",
#if VERSION == VERSION_PAL
"Toraemon Echigoya",
"Toraemon Echigoya",
"Toraemon Echigoya",
"Toraemon Echigoya",
#else
"",
"",
"",
"",
#endif
"\203g\203\211\203G\203\202\203\223\201@\203G\203`\203S\203\204"
}
};
static ProfileMachineText machine05 = {
{
"ES8302\201~3",
#if VERSION == VERSION_PAL
"ES8302\201~3",
"ES8302\201~3",
"ES8302\201~3",
"ES8302\201~3",
#else
"",
"",
"",
"",
#endif
"ES8302\201~3"
},
{
"General Repeat",
#if VERSION == VERSION_PAL
"General Repeat",
"General Repeat",
"General Repeat",
"Generale Repeat",
#else
"",
"",
"",
"",
#endif
"\203T\201[\203W\203F\203\223\203g\201@\203\212\203s\203g"
}
};
static ProfileMachineText machine06 = {
{
"BF2003\201~4",
#if VERSION == VERSION_PAL
"BF2003\201~4",
"BF2003\201~4",
"BF2003\201~4",
"BF2003\201~4",
#else
"",
"",
"",
"",
#endif
"BF2003\201~4"
},
{
"Unknown",
#if VERSION == VERSION_PAL
"Unbekannt",
"Inconnu",
"Desconocido",
"Sconosciuto",
#else
"",
"",
"",
"",
#endif
"\225s\226\276"
}
};
static ProfileMachineText machine07 = {
{
"OCT-108\201~2\201{ASHI-24\201~2",
#if VERSION == VERSION_PAL
"OCT-108\201~2\201{ASHI-24\201~2",
"OCT-108\201~2\201{ASHI-24\201~2",
"OCT-108\201~2\201{ASHI-24\201~2",
"OCT-108\201~2\201{ASHI-24\201~2",
#else
"",
"",
"",
"",
#endif
"OCT-108\201~2\201{ASHI-24\201~2"
},
{
"Kurosuminov Universal Shipbuilders",
#if VERSION == VERSION_PAL
"Kurosuminov Allgemeine Gleiterwerft",
"Kurosuminov Universal Shipbuilders",
"Empresa constructora universal Kurosuminov",
"Officine Universali Kurosuminov",
#else
"",
"",
"",
"",
#endif
"\203N\203\215\203X\203~\203m\203t\211F\222\210\221\242\221D"
}
};
static ProfileMachineText machine08 = {
{
"EAD152\201~2" PAL_TEXT("", " \201{ NGC-V3\201~2"),
#if VERSION == VERSION_PAL
"EAD150\201~2 \201{ NGC-V3\201~2",
"EAD150\201~2 \201{ NGC-V3\201~2",
"EAD150\201~2 \201{ NGC-V3\201~2",
"EAD152\201~2 \201{ NGC-V3\201~2",
#else
"",
"",
"",
"",
#endif
"EAD152\201~2" PAL_TEXT("", " \201{ NGC-V3\201~2")
},
{
"Shiggs Mapone",
#if VERSION == VERSION_PAL
"Shiggs Mapone",
"Shiggs Mapone",
"Shiggs Mapone",
"Shiggs Mapone",
#else
"",
"",
"",
"",
#endif
"\203V\201[\203Q\203\213\201@\203L\203\205\201[\203|\203\223"
}
};
static ProfileMachineText machine09 = {
{
"FGS-C024M\201~2",
#if VERSION == VERSION_PAL
"FGS-C024M\201~2",
"FGS-C024M\201~2",
"FGS-C024M\201~2",
"FGS-C024M\201~2",
#else
"",
"",
"",
"",
#endif
"FGS-C024M\201~2"
},
{
"Space Dynamics, Inc.",
#if VERSION == VERSION_PAL
"Space Dynamics AG",
"Space Dynamics, Inc.",
"Space Dynamics, S.A.",
"Space Dynamics, Inc.",
#else
"",
"",
"",
"",
#endif
"\203X\203y\201[\203X\203_\203C\203i\203~\203N\203X\216\320"
}
};
static ProfileMachineText machine10 = {
{
"CY95-F5\201~1",
#if VERSION == VERSION_PAL
"CY95-F5\201~1",
"CY95-F5\201~1",
"CY95-F5\201~1",
"CY95-F5\201~1",
#else
"",
"",
"",
"",
#endif
"CY95-F5\201~1"
},
{
"Mad Baboon Science Laboratories",
#if VERSION == VERSION_PAL
"Mad Baboon Forschungslabor",
"Mad Baboon Science Laboratories",
"Laboratorios cient\355ficos Mad Baboon",
"Laboratori Scientifici Mad Baboon",
#else
"",
"",
"",
"",
#endif
"\203}\203b\203h\203q\203q\211\310\212w\214\244\213\206\217\212"
}
};
static ProfileMachineText machine11 = {
{
"OZ-P1\201~2",
#if VERSION == VERSION_PAL
"OZ-P1\201~2",
"OZ-P1\201~2",
"OZ-P1\201~2",
"OZ-P1\201~2",
#else
"",
"",
"",
"",
#endif
"OZ-P1\201~2"
},
{
"Team Power Boys",
#if VERSION == VERSION_PAL
"Team Power Boys",
"Team Power Boys",
"Equipo Power Boys",
"Team Power Boys",
#else
"",
"",
"",
"",
#endif
"\203`\201[\203\200\201@\203p\203\217\201[\203{\203C\203X"
}
};
static ProfileMachineText machine12 = {
{
"ZZ-2236\201~1",
#if VERSION == VERSION_PAL
"ZZ-2236\201~1",
"ZZ-2236\201~1",
"ZZ-2236\201~1",
"ZZ-2236\201~1",
#else
"",
"",
"",
"",
#endif
"ZZ-2236\201~1"
},
{
"The Secret Society " TEXT("Deathriddle", "Nazodeath"),
#if VERSION == VERSION_PAL
"Die Geheime Gesellschaft der Nazodeath",
"The Secret Society Nazodeath",
"La sociedad secreta Nazodeath",
"Nazodeath - Societ\340 Segreta",
#else
"",
"",
"",
"",
#endif
"\224\351\226\247\214\213\216\320\203i\203]\203f\203X"
}
};
static ProfileMachineText machine13 = {
{
"SS-C503-LV\201~2",
#if VERSION == VERSION_PAL
"SS-C503-LV\201~2",
"SS-C503-LV\201~2",
"SS-C503-LV\201~2",
"SS-C503-LV\201~2",
#else
"",
"",
"",
"",
#endif
"SS-C503-LV\201~2"
},
{
"Team Lightning Bolt",
#if VERSION == VERSION_PAL
"Team Blitz",
"Team Lightning Bolt",
"Equipo Lightning Bolt",
"Team Fulmine",
#else
"",
"",
"",
"",
#endif
"\203`\201[\203\200\201@\203\211\203C\203g\203j\203\223\203O\203{\203\213\203g"
}
};
static ProfileMachineText machine14 = {
{
"TYRANNO-28\201~3",
#if VERSION == VERSION_PAL
"TYRANNO-28\201~3",
"TYRANNO-28\201~3",
"TYRANNO-28\201~3",
"TYRANNO-28\201~3",
#else
"",
"",
"",
"",
#endif
"TYRANNO-28\201~3"
},
{
"Dinosaur Racing Team",
#if VERSION == VERSION_PAL
"Dinosaurier Rennteam",
"Dinosaur Racing Team",
"Equipo Dinosaur Racing",
"Dinosaur Racing Team",
#else
"",
"",
"",
"",
#endif
"\203_\203C\203i\203\\\201[\201@\203\214\201[\203V\203\223\203O\201@\203`\201[\203\200"
}
};
static ProfileMachineText machine15 = {
{
"CY97-X4\201~1",
#if VERSION == VERSION_PAL
"CY97-X4\201~1",
"CY97-X4\201~1",
"CY97-X4\201~1",
"CY97-X4\201~1",
#else
"",
"",
"",
"",
#endif
"CY97-X4\201~1"
},
{
"Abinus Company",
#if VERSION == VERSION_PAL
"Firma Abinus ",
"Abinus Company",
"Compa\361\355a Abinus",
"Abinus Company",
#else
"",
"",
"",
"",
#endif
"\203A\203r\203k\203X\216\320"
}
};
static ProfileMachineText machine16 = {
{
"RS-5026SP\201~2",
#if VERSION == VERSION_PAL
"RS-5026SP\201~2",
"RS-5026SP\201~2",
"RS-5026SP\201~2",
"RS-5026SP\201~2",
#else
"",
"",
"",
"",
#endif
"RS-5026SP\201~2"
},
{
"Toraemon Echigoya",
#if VERSION == VERSION_PAL
"Toraemon Echigoya",
"Toraemon Echigoya",
"Toraemon Echigoya",
"Toraemon Echigoya",
#else
"",
"",
"",
"",
#endif
"\203g\203\211\203G\203\202\203\223\201@\203G\203`\203S\203\204"
}
};
static ProfileMachineText machine17 = {
{
"FGS-G105S\201~3",
#if VERSION == VERSION_PAL
"FGS-G105S\201~3",
"FGS-G105S\201~3",
"FGS-G105S\201~3",
"FGS-G105S\201~3",
#else
"",
"",
"",
"",
#endif
"FGS-G105S\201~3"
},
{
"Doctor Clash",
#if VERSION == VERSION_PAL
"Doctor Clash",
"Doctor Clash",
"Doctor Clash",
"Doctor Clash",
#else
"",
"",
"",
"",
#endif
"\203h\203N\203^\201[\201@\203N\203\211\203b\203V\203\205"
}
};
static ProfileMachineText machine18 = {
{
"ANIM-01-7\201~2",
#if VERSION == VERSION_PAL
"ANIM-01-7\201~2",
"ANIM-01-7\201~2",
"ANIM-01-7\201~2",
"ANIM-01-7\201~2",
#else
"",
"",
"",
"",
#endif
"ANIM-01-7\201~2"
},
{
"Fable Animal",
#if VERSION == VERSION_PAL
"Fable Animal",
"Fable Animal",
"Animal Fable",
"Fable Animal",
#else
"",
"",
"",
"",
#endif
"\203t\203@\201[\203u\203\213\201@\203A\203j\203}\201[\203\213"
}
};
static ProfileMachineText machine19 = {
{
"HW304-J9\201~3",
#if VERSION == VERSION_PAL
"HW304-J9\201~3",
"HW304-J9\201~3",
"HW304-J9\201~3",
"HW304-J9\201~3",
#else
"",
"",
"",
"",
#endif
"HW304-J9\201~3"
},
{
"Professor Hollow",
#if VERSION == VERSION_PAL
"Professor Hollow",
"Professor Hollow",
"Professor Hollow",
"Professor Hollow",
#else
"",
"",
"",
"",
#endif
"\203v\203\215\203t\203F\203b\203T\201[\201@\203z\203\215\203E"
}
};
static ProfileMachineText machine20 = {
{
"HW305-U2\201~2",
#if VERSION == VERSION_PAL
"HW305-U2\201~2",
"HW305-U2\201~2",
"HW305-U2\201~2",
"HW305-U2\201~2",
#else
"",
"",
"",
"",
#endif
"HW305-U2\201~2"
},
{
"Professor Hollow",
#if VERSION == VERSION_PAL
"Professor Hollow",
"Professor Hollow",
"Professor Hollow",
"Professor Hollow",
#else
"",
"",
"",
"",
#endif
"\203v\203\215\203t\203F\203b\203T\201[\201@\203z\203\215\203E"
}
};
static ProfileMachineText machine21 = {
{
"KOM-E246\201~2",
#if VERSION == VERSION_PAL
"KOM-E246\201~2",
"KOM-E246\201~2",
"KOM-E246\201~2",
"KOM-E246\201~2",
#else
"",
"",
"",
"",
#endif
"KOM-E246\201~2"
},
{
"Onigiri Drive Yard Co.",
#if VERSION == VERSION_PAL
"Onigiri Drive Yard Co.",
"Onigiri Drive Yard Co.",
"Onigiri Drive Yard y C\355a.",
"Onigiri Drive Yard Co.",
#else
"",
"",
"",
"",
#endif
"\203I\203j\203M\203\212\201[\201@\203h\203\211\203C\203u\201@\203\204\201[\203h\216\320"
}
};
static ProfileMachineText machine22 = {
{
"NT4098\201~2",
#if VERSION == VERSION_PAL
"NT4098\201~2",
"NT4098\201~2",
"NT4098\201~2",
"NT4098\201~2",
#else
"",
"",
"",
"",
#endif
"NT4098\201~2"
},
{
"Gold Hand",
#if VERSION == VERSION_PAL
"Gold Hand",
"Gold Hand",
"Gold Hand",
"Gold Hand",
#else
"",
"",
"",
"",
#endif
"\203S\203\213\203h\201@\203t\203B\203\223\203K"
}
};
static ProfileMachineText machine23 = {
{
"AM9021-R\201~2",
#if VERSION == VERSION_PAL
"AM9021-R\201~2",
"AM9021-R\201~2",
"AM9021-R\201~2",
"AM9021-R\201~2",
#else
"",
"",
"",
"",
#endif
"AM9021-R\201~2"
},
{
"Asteroid Motors",
#if VERSION == VERSION_PAL
"Asteroiden Motors",
"Asteroid Motors",
"Asteroid Motors",
"Asteroid Motors",
#else
"",
"",
"",
"",
#endif
"\203A\203X\203e\203\215\203C\203h\201@\203\202\201[\203^\201[\203X"
}
};
static ProfileMachineText machine24 = {
{
"DS019G\201~2\201{BF2001\201~2",
#if VERSION == VERSION_PAL
"DS019G\201~2\201{BF2001\201~2",
"DS019G\201~2\201{BF2001\201~2",
"DS019G\201~2\201{BF2001\201~2",
"DS019G\201~2\201{BF2001\201~2",
#else
"",
"",
"",
"",
#endif
"DS019G\201~2\201{BF2001\201~2"
},
{
"BS Group Secret Laboratories",
#if VERSION == VERSION_PAL
"BS Gruppe Geheimlabor",
"BS Group Secret Laboratories",
"Laboratorio secreto del Grupo BS",
"Laboratori segreti Gruppo BS",
#else
"",
"",
"",
"",
#endif
"\202a\202r\222c\201@\224\351\226\247\214\244\213\206\217\212"
}
};
static ProfileMachineText machine25 = {
{
"FGS-E049M\201~2",
#if VERSION == VERSION_PAL
"FGS-E049M\201~2",
"FGS-E049M\201~2",
"FGS-E049M\201~2",
"FGS-E049M\201~2",
#else
"",
"",
"",
"",
#endif
"FGS-E049M\201~2"
},
{
"John Tanaka",
#if VERSION == VERSION_PAL
"John Tanaka",
"John Tanaka",
"John Tanaka",
"John Tanaka",
#else
"",
"",
"",
"",
#endif
"\203W\203\207\203\223 \203^\203i\203J"
}
};
static ProfileMachineText machine26 = {
{
"SS-C504\201~2",
#if VERSION == VERSION_PAL
"SS-C504\201~2",
"SS-C504\201~2",
"SS-C504\201~2",
"SS-C504\201~2",
#else
"",
"",
"",
"",
#endif
"SS-C504\201~2"
},
{
"Team Shooting Star",
#if VERSION == VERSION_PAL
"Shooting Star Team",
"Team Shooting Star",
"Equipo Shooting Star",
"Team Shooting Star",
#else
"",
"",
"",
"",
#endif
"\203`\201[\203\200\201@\203V\203\205\201[\203e\203B\203\223\203O\203X\203^\201["
}
};
static ProfileMachineText machine27 = {
{
"SS-D701\201~1",
#if VERSION == VERSION_PAL
"SS-D701\201~1",
"SS-D701\201~1",
"SS-D701\201~1",
"SS-D701\201~1",
#else
"",
"",
"",
"",
#endif
"SS-D701\201~1"
},
{
"Team Shooting Star",
#if VERSION == VERSION_PAL
"Shooting Star Team",
"Team Shooting Star",
"Equipo Shooting Star",
"Team Shooting Star",
#else
"",
"",
"",
"",
#endif
"\203`\201[\203\200\201@\203V\203\205\201[\203e\203B\203\223\203O\203X\203^\201["
}
};
static ProfileMachineText machine28 = {
{
"CL05-S16\201~3",
#if VERSION == VERSION_PAL
"CL05-S16\201~3",
"CL05-S16\201~3",
"CL05-S16\201~3",
"CL05-S16\201~3",
#else
"",
"",
"",
"",
#endif
"CL05-S16\201~3"
},
{
PAL_TEXT("Dr. Clash", "Doctor Clash"),
#if VERSION == VERSION_PAL
"Doctor Clash",
"Doctor Clash",
"Doctor Clash",
"Doctor Clash",
#else
"",
"",
"",
"",
#endif
"\203h\203N\203^\201[\201@\203N\203\211\203b\203V\203\205"
}
};
static ProfileMachineText machine29 = {
{
"DS020H\201~4",
#if VERSION == VERSION_PAL
"DS020H\201~4",
"DS020H\201~4",
"DS020H\201~4",
"DS020H\201~4",
#else
"",
"",
"",
"",
#endif
"DS020H\201~4"
},
{
"BS Group Secret Laboratory",
#if VERSION == VERSION_PAL
"BS Gruppe Geheimlabor",
"BS Group Secret Laboratory",
"Laboratorio secreto del Grupo BS",
"Laboratori segreti Gruppo BS",
#else
"",
"",
"",
"",
#endif
"\202a\202r\222c\201@\224\351\226\247\214\244\213\206\217\212"
}
};
static ProfileMachineText machine30 = {
{
"DS021P\201~3",
#if VERSION == VERSION_PAL
"DS021P\201~3",
"DS021P\201~3",
"DS021P\201~3",
"DS021P\201~3",
#else
"",
"",
"",
"",
#endif
"DS021P\201~3"
},
{
"Unknown",
#if VERSION == VERSION_PAL
"Unbekannt",
"Inconnu",
"Desconocido",
"Sconosciuto",
#else
"",
"",
"",
"",
#endif
"\225s\226\276"
}
};
static ProfileMachineText machine31 = {
{
"NG-S05-GOLD\201~5",
#if VERSION == VERSION_PAL
"NG-S05-GOLD\201~5",
"NG-S05-GOLD\201~5",
"NG-S05-GOLD\201~5",
"NG-S05-GOLD\201~5",
#else
"",
"",
"",
"",
#endif
"NG-S05-GOLD\201~5"
},
{
"Genie Universal Amusement Facilities Operations Group",
#if VERSION == VERSION_PAL
"Genie Universalunterhaltungsgeb\344udeabteilung ",
"Genie Universal Amusement Facilities Operations Group",
"Grupo de operaciones log\355sticas de Genie Universal Amusement",
"Gruppo Operativo Centri di Divertimento Universali Genie",
#else
"",
"",
"",
"",
#endif
"\203W\201[\203j\201[\215\340\224\264\211F\222\210\214\342\212y\216{\220\335\220\204\220i\216\226"
    "\213\306\222c"
}
};
static ProfileMachineText machine32 = {
{
"TG3014\201~2",
#if VERSION == VERSION_PAL
"TG3014\201~2",
"TG3014\201~2",
"TG3014\201~2",
"TG3014\201~2",
#else
"",
"",
"",
"",
#endif
"TG3014\201~2"
},
{
"Digi-boy",
#if VERSION == VERSION_PAL
"Digi-boy",
"Digi-boy",
"Digi-boy",
"Digi-boy",
#else
"",
"",
"",
"",
#endif
"\203f\203W \203{\201[\203C"
}
};
static ProfileMachineText machine33 = {
{
"MJ-1192\201~3",
#if VERSION == VERSION_PAL
"MJ-1192\201~3",
"MJ-1192\201~3",
"MJ-1192\201~3",
"MJ-1192\201~3",
#else
"",
"",
"",
"",
#endif
"MJ-1192\201~3"
},
{
"Tsumo Reach",
#if VERSION == VERSION_PAL
"Tsumo Reach",
"Tsumo Reach",
"Tsumo Reach",
"Tsumo Reach",
#else
"",
"",
"",
"",
#endif
"\203c\203\202\201@\203\212\201[\203`"
}
};
static ProfileMachineText machine34 = {
{
"NG-B35-HOT\201~3",
#if VERSION == VERSION_PAL
"NG-B35-HOT\201~3",
"NG-B35-HOT\201~3",
"NG-B35-HOT\201~3",
"NG-B35-HOT\201~3",
#else
"",
"",
"",
"",
#endif
"NG-B35-HOT\201~3"
},
{
"Milk Do Samshu",
#if VERSION == VERSION_PAL
"Milk Do Samshu",
"Milk Do Samshu",
"Milk Do Samshu",
"Milk Do Samshu",
#else
"",
"",
"",
"",
#endif
"\203~\203\213\203N \203h \203T\203}\203V\203\206"
}
};
static ProfileMachineText machine35 = {
{
"RM-0634\201~1",
#if VERSION == VERSION_PAL
"RM-0634\201~1",
"RM-0634\201~1",
"RM-0634\201~1",
"RM-0634\201~1",
#else
"",
"",
"",
"",
#endif
"RM-0634\201~1"
},
{
"Toraemon Echigoya",
#if VERSION == VERSION_PAL
"Toraemon Echigoya",
"Toraemon Echigoya",
"Toraemon Echigoya",
"Toraemon Echigoya",
#else
"",
"",
"",
"",
#endif
"\203g\203\211\203G\203\202\203\223\201@\203G\203`\203S\203\204"
}
};
static ProfileMachineText machine36 = {
{
"KD-E072-PS\201~2",
#if VERSION == VERSION_PAL
"KD-E072-PS\201~2",
"KD-E072-PS\201~2",
"KD-E072-PS\201~2",
"KD-E072-PS\201~2",
#else
"",
"",
"",
"",
#endif
"KD-E072-PS\201~2"
},
{
"Desert Kingdom Science Technology Development Department",
#if VERSION == VERSION_PAL
"Abteilung f\374r Forschungs- und\nTechnologieentwicklung des W\374stenk\366nigreichs",
"Desert Kingdom Science Technology Development Department",
"Departamento de Desarrollo Tecnol\363gico y\nCient\355fico del Reino del Desierto",
"Dipartimento per lo Sviluppo Tecnologico del Regno del Deserto",
#else
"",
"",
"",
"",
#endif
"\203f\203U\201[\203g\211\244\215\221\211\310\212w\213Z\217p\222\241\212J\224\255\213\307"
}
};
static ProfileMachineText machine37 = {
{
"FGS-A007M\201~2",
#if VERSION == VERSION_PAL
"FGS-A007M\201~2",
"FGS-A007M\201~2",
"FGS-A007M\201~2",
"FGS-A007M\201~2",
#else
"",
"",
"",
"",
#endif
"FGS-A007M\201~2"
},
{
"Manticore Engineering Firm",
#if VERSION == VERSION_PAL
"Manticore Ingenieurb\374ro",
"Manticore Engineering Firm",
"Empresa Manticore Engineering",
"Industria Ingegneristica Manticora",
#else
"",
"",
"",
"",
#endif
"\203}\203\223\203e\203B\203R\203A\201@\203G\203\223\203W\203j\203A\203\212\203\223\203O\216\320"
}
};
static ProfileMachineText machine38 = {
{
"CY94-H2\201~2\201{NG-C32\201~2",
#if VERSION == VERSION_PAL
"CY94-H2\201~2\201{NG-C32\201~2",
"CY94-H2\201~2\201{NG-C32\201~2",
"CY94-H2\201~2\201{NG-C32\201~2",
"CY94-H2\201~2\201{NG-C32\201~2",
#else
"",
"",
"",
"",
#endif
"CY94-H2\201~2\201{NG-C32\201~2"
},
{
"PJ",
#if VERSION == VERSION_PAL
"PJ",
"PJ",
"PJ",
"PJ",
#else
"",
"",
"",
"",
#endif
"\203s\201[\203W\203F\201["
}
};
static ProfileMachineText machine39 = {
{
"SS-A310-CT\201~4",
#if VERSION == VERSION_PAL
"SS-A310-CT\201~4",
"SS-A310-CT\201~4",
"SS-A310-CT\201~4",
"SS-A310-CT\201~4",
#else
"",
"",
"",
"",
#endif
"SS-A310-CT\201~4"
},
{
"Phoenix",
#if VERSION == VERSION_PAL
"Phoenix",
"Phoenix",
"Phoenix",
"Phoenix",
#else
"",
"",
"",
"",
#endif
"\203t\203F\203j\203b\203N\203X"
}
};
static ProfileMachineText machine40 = {
{
"RP2001\201~2",
#if VERSION == VERSION_PAL
"RP2001\201~2",
"RP2001\201~2",
"RP2001\201~2",
"RP2001\201~2",
#else
"",
"",
"",
"",
#endif
"RP2001\201~2"
},
{
"Unknown",
#if VERSION == VERSION_PAL
"Unbekannt",
"Inconnu",
"Desconocido",
"Sconosciuto",
#else
"",
"",
"",
"",
#endif
"\225s\226\276"
}
};
/* the TU's other .data objects (0x82B00..0x82BF8) ahead of this function's strings */
s32 lbl_16_data_82B00 = -1;
s32 lbl_16_data_82B04 = -1;
s32 lbl_16_data_82B08[2] = { -1, -1 };

char *lbl_16_data_82B34[8] = {
    "SEL_WAIT",
    "SEL_WAIT",
    "SEL_WAIT",
    "SEL_WAIT_01",
    "SEL_WAIT",
    "SEL_WAIT",
    "SEL_WAIT",
    "SEL_WAIT_02"
};

u32 lbl_16_data_82B54[41] = {
    0x0000004AU, 0x00000054U, 0x00000038U, 0x0000003EU, 0x00000037U, 0x00000055U, 0x00000030U, 0x00000035U, 0x0000003AU, 0x00000040U, 0x00000044U, 0x00000050U, 0x00000033U, 0x0000002EU, 0x00000031U, 0x0000004FU, 0x00000039U, 0x0000003DU, 0x0000004CU, 0x0000003FU, 0x00000048U, 0x00000052U, 0x00000045U, 0x00000053U, 0x0000003CU, 0x00000056U, 0x00000043U, 0x00000042U, 0x00000032U, 0x0000002FU, 0x00000034U, 0x00000036U, 0x0000004DU, 0x00000046U, 0x00000041U, 0x00000051U, 0x0000004EU, 0x00000047U, 0x0000003BU, 0x0000004BU, 0x00000049U
};

/* The TU's own .bss, in address order (retail 0x0..0x220). */
/* Retail zero-initialises the light buffer pointer, which puts it first in .bss. */
u8 *lbl_16_bss_0 = 0;
char *lbl_16_bss_4[41];
ProfileMachineText *lbl_16_bss_A8[41];
struct fn_1_3CF0_Mgr *lbl_16_bss_14C;
struct fn_1_3CF0_Mgr *lbl_16_bss_150;
ProfileSlot lbl_16_bss_154[2];
#if VERSION == VERSION_PAL
static FontDrawPacket drawPackets[2000]; /* the profile screen's own draw packet list */
#endif
s32 lbl_16_bss_21C;
ProfileMachine lbl_16_bss_220[41];
s16 lbl_16_bss_B060[41];
s16 lbl_16_bss_B0B2;
u32 lbl_16_bss_B0B4;
ProfileBiographyBuffer lbl_16_bss_B0B8;
s16 lbl_16_bss_860B8[4];
ProfileRect lbl_16_bss_860C0;

#if VERSION == VERSION_PAL
extern void SprBufChg(FontDrawPacket *list, u32 count); /* draws text through this packet list */
extern void SprBufUnChg(void); /* back to the main module's own packet list */
#endif

/* fzgx:begin _prolog */
void _prolog(void) {
    s16 i;

    lbl_1_bss_7167C = fn_16_96C;
    lbl_1_bss_71680 = fn_16_9EC;
    lbl_1_bss_71684 = fn_16_910;
    lbl_1_bss_96A = PROFILE_MODE_MENU;
    if (!(lbl_1_bss_8B614.unk_4 & 0x20000000)) {
        fn_80008BEC(&lbl_1_bss_8B614, 0, sizeof(lbl_1_bss_8B614));
        lbl_1_bss_8B614.unk_8 = lbl_1_bss_8B3A0.unk_9E;
        lbl_1_bss_8B614.unk_A = lbl_801A66B4;
        lbl_1_bss_8B614.unk_C = -1;
    } else {
        lbl_1_bss_8B614.unk_4 &= ~0x20000000;
        lbl_1_bss_96A = PROFILE_MODE_DRIVER;
    }
    lbl_1_bss_8B614.busy = 0;
    lbl_1_bss_8B614.unk_5C = 0x80000000;
    lbl_1_bss_8B614.unk_60 = 0xF0000000;
    lbl_1_bss_8B614.cursor = -1;
    lbl_1_bss_8B614.unk_64 = fn_16_B10;
    lbl_1_bss_8B614.unk_68 = 0;
    lbl_1_bss_8B614.subs[0].id = -1;
    lbl_1_bss_8B614.subs[1].id = -1;
    lbl_1_bss_8B614.subs[2].id = -1;
    lbl_16_bss_4[0] = bio00[0];
    lbl_16_bss_4[1] = bio01[0];
    lbl_16_bss_4[2] = bio02[0];
    lbl_16_bss_4[3] = bio03[0];
    lbl_16_bss_4[4] = bio04[0];
    lbl_16_bss_4[5] = bio05[0];
    lbl_16_bss_4[6] = bio06[0];
    lbl_16_bss_4[7] = bio07[0];
    lbl_16_bss_4[8] = bio08[0];
    lbl_16_bss_4[9] = bio09[0];
    lbl_16_bss_4[10] = bio10[0];
    lbl_16_bss_4[11] = bio11[0];
    lbl_16_bss_4[12] = bio12[0];
    lbl_16_bss_4[13] = bio13[0];
    lbl_16_bss_4[14] = bio14[0];
    lbl_16_bss_4[15] = bio15[0];
    lbl_16_bss_4[16] = bio16[0];
    lbl_16_bss_4[17] = bio17[0];
    lbl_16_bss_4[18] = bio18[0];
    lbl_16_bss_4[19] = bio19[0];
    lbl_16_bss_4[20] = bio20[0];
    lbl_16_bss_4[21] = bio21[0];
    lbl_16_bss_4[22] = bio22[0];
    lbl_16_bss_4[23] = bio23[0];
    lbl_16_bss_4[24] = bio24[0];
    lbl_16_bss_4[25] = bio25[0];
    lbl_16_bss_4[26] = bio26[0];
    lbl_16_bss_4[27] = bio27[0];
    lbl_16_bss_4[28] = bio28[0];
    lbl_16_bss_4[29] = bio29[0];
    lbl_16_bss_4[30] = bio30[0];
    lbl_16_bss_4[31] = bio31[0];
    lbl_16_bss_4[32] = bio32[0];
    lbl_16_bss_4[33] = bio33[0];
    lbl_16_bss_4[34] = bio34[0];
    lbl_16_bss_4[35] = bio35[0];
    lbl_16_bss_4[36] = bio36[0];
    lbl_16_bss_4[37] = bio37[0];
    lbl_16_bss_4[38] = bio38[0];
    lbl_16_bss_4[39] = bio39[0];
    lbl_16_bss_4[40] = bio40[0];
    lbl_16_bss_A8[0] = &machine00;
    lbl_16_bss_A8[1] = &machine01;
    lbl_16_bss_A8[2] = &machine02;
    lbl_16_bss_A8[3] = &machine03;
    lbl_16_bss_A8[4] = &machine04;
    lbl_16_bss_A8[5] = &machine05;
    lbl_16_bss_A8[6] = &machine06;
    lbl_16_bss_A8[7] = &machine07;
    lbl_16_bss_A8[8] = &machine08;
    lbl_16_bss_A8[9] = &machine09;
    lbl_16_bss_A8[10] = &machine10;
    lbl_16_bss_A8[11] = &machine11;
    lbl_16_bss_A8[12] = &machine12;
    lbl_16_bss_A8[13] = &machine13;
    lbl_16_bss_A8[14] = &machine14;
    lbl_16_bss_A8[15] = &machine15;
    lbl_16_bss_A8[16] = &machine16;
    lbl_16_bss_A8[17] = &machine17;
    lbl_16_bss_A8[18] = &machine18;
    lbl_16_bss_A8[19] = &machine19;
    lbl_16_bss_A8[20] = &machine20;
    lbl_16_bss_A8[21] = &machine21;
    lbl_16_bss_A8[22] = &machine22;
    lbl_16_bss_A8[23] = &machine23;
    lbl_16_bss_A8[24] = &machine24;
    lbl_16_bss_A8[25] = &machine25;
    lbl_16_bss_A8[26] = &machine26;
    lbl_16_bss_A8[27] = &machine27;
    lbl_16_bss_A8[28] = &machine28;
    lbl_16_bss_A8[29] = &machine29;
    lbl_16_bss_A8[30] = &machine30;
    lbl_16_bss_A8[31] = &machine31;
    lbl_16_bss_A8[32] = &machine32;
    lbl_16_bss_A8[33] = &machine33;
    lbl_16_bss_A8[34] = &machine34;
    lbl_16_bss_A8[35] = &machine35;
    lbl_16_bss_A8[36] = &machine36;
    lbl_16_bss_A8[37] = &machine37;
    lbl_16_bss_A8[38] = &machine38;
    lbl_16_bss_A8[39] = &machine39;
    lbl_16_bss_A8[40] = &machine40;
    fn_1_4BB0();
    fn_8006CE1C(0.0f);
    lbl_16_bss_14C = fn_1_45D0(lbl_801A6410, 0x9BC, "profile.c", VERSION_SELECT(162, 162, 159));
    lbl_16_bss_150 = fn_1_45D0(lbl_801A6410, 0x9BC, "profile.c", VERSION_SELECT(163, 163, 160));
    fn_1_3CF0(lbl_16_bss_14C, 0x20);
    fn_1_3CF0(lbl_16_bss_150, 0x20);
    fn_1_435C(lbl_16_bss_14C);
    fn_1_435C(lbl_16_bss_150);
    fn_1_3F8C("DrawOrdSys", fn_1_545B8, 0, 14);
    lbl_16_bss_0 = fn_1_45D0(lbl_801A6410, fn_1_7BA08(0x20, 0x20, 0x40), "profile.c", VERSION_SELECT(171, 171, 168));
    fn_1_7BA48(lbl_16_bss_0);
    fn_1_435C(lbl_16_bss_150);
    fn_1_3F8C("LightMain", fn_1_7BAF8, lbl_16_bss_0, 2);
    fn_1_A0680();
    fn_1_47F74(0x65);
    fn_1_47F74(0x6D);
    fn_1_47F74(0x80);
    fn_1_47F74(0x58);
    fn_1_47F74(0x69);
    fn_1_47F74(0x75);
    fn_1_47F74(0x64);
    fn_1_47F74(0x74);
    fn_1_47F74(0x63);
    fn_1_47F74(0x6C);
    fn_1_47F74(0x5A);
    fn_1_47F74(0x6E);
    fn_1_47F74(0x82);
    fn_1_47F74(0x6B);
    fn_1_47F74(0x79);
    fn_1_47F74(0x68);
    fn_1_47F74(0x6A);
    fn_1_47F74(0x59);
    fn_1_47F74(0x6F);
    fn_1_47F74(0x57);
    fn_1_47F74(0x72);
    fn_1_47F74(0x7E);
    fn_1_47F74(0x73);
    fn_1_47F74(0x71);
    fn_1_47F74(0x5B);
    fn_1_47F74(0x81);
    fn_1_47F74(0x62);
    fn_1_47F74(0x7A);
    fn_1_47F74(0x5D);
    fn_1_47F74(0x7C);
    fn_1_47F74(0x5C);
    fn_1_47F74(0x61);
    fn_1_47F74(0x60);
    fn_1_47F74(0x5E);
    fn_1_47F74(0x7F);
    fn_1_47F74(0x5F);
    fn_1_47F74(0x77);
    fn_1_47F74(0x70);
    fn_1_47F74(0x76);
    fn_1_47F74(0x78);
    fn_1_47F74(0x7D);
    fn_1_47F74(0x9A);
    fn_1_47F74(0x89);
    fn_1_47F74(0x93);
    fn_1_411A4(1);
    for (i = 0; i < sizeof(lbl_16_bss_154) / sizeof(lbl_16_bss_154[0]); i++) {
        fn_1_8CED0(&lbl_16_bss_154[i], fn_1_A5D88(), 0x1E0);
        fn_1_8D0A4(&lbl_16_bss_154[i]);
    }
    fn_16_A34();
#if VERSION == VERSION_PAL
    SprBufChg(drawPackets, 2000);
#endif
}

ProfileMode lbl_16_data_82C1C[6] = {
        { "SMD_PROFILE_TOP", fn_1_12B4, fn_1_12FC, fn_1_1300 },
        { "SMD_PROFILE_MENU", fn_16_B24, fn_16_CAC, fn_16_DC8 },
        { "SMD_DRIVER_PROFILE", fn_16_1038, fn_16_14D4, fn_16_18CC },
        { "SMD_MACHINE_PROFILE", fn_16_1D18, fn_16_1F1C, fn_16_2054 },
        { "SMD_MOVIE_PROFILE", fn_16_2328, fn_16_23A8, fn_16_24A4 },
        { "SMD_PROFILE_BOTTOM", fn_1_12B4, fn_1_12FC, fn_1_1300 },
};
char lbl_16_data_82D24[12] = "vehicle/";
char lbl_16_data_82D30[4] = "..";
char lbl_16_data_82D34[8] = "RobExec";
/* fzgx:end _prolog */

/* fzgx:begin _epilog */
#include "types.h"
#include "rel/profile/profile_state.h"
#include "rel/profile/data/task_managers.h"
extern s32 lbl_16_bss_21C;
extern s16 lbl_16_bss_B060[41];
extern s16 lbl_16_bss_B0B2;
#include "rel/profile/profile_modes.h"
void _epilog(void);
void fn_16_910(void);
void fn_16_9EC(void);
void fn_16_A34(void);
u32 fn_16_A38(void);
void fn_16_AA8(void);
void * fn_16_B10(void);
void fn_16_B24(void);
void fn_16_CAC(void);
void fn_16_DC8(void);
s16 fn_16_E20(void);
extern void fn_1_4A00(s32 enabled, u8 mode, void *value);
extern s32 fn_1_4C10(void);
extern s32 fn_1_F7BE4();

/* --- rel/profile/_epilog.c --- */
typedef struct Sig_fn_1_8D168_Fn1_8D168State {
    u8 pad[0x60];
    u32 field_60;
} Sig_fn_1_8D168_Fn1_8D168State;

extern int lbl_801A6410;
extern u32 fn_1_412A0(u32);
#include "rel/main_rel/task_manager.h"
extern s32 fn_1_467F4(void);
extern u32 fn_1_A0AA4(void);
extern void fn_1_3308(void);
extern void fn_1_41A8(void);
extern void fn_1_451E4(void);
extern void fn_1_469BC(void);
#include "rel/main_rel/heap.h"
extern void fn_1_48140(int);
extern void fn_1_8D168(Sig_fn_1_8D168_Fn1_8D168State *);
extern void fn_1_D3214(void);
extern void VIWaitForRetrace(void);

void _epilog(void) {
    Sig_fn_1_8D168_Fn1_8D168State * v2;
    s16 v1;
    v1 = 0;
    v2 = (Sig_fn_1_8D168_Fn1_8D168State *)(&lbl_16_bss_154[0]);
    while ((u32)v1 < 2) {
        fn_1_8D168(v2);
        v2 = (Sig_fn_1_8D168_Fn1_8D168State *)(((u8 *)v2 + 0x64));
        v1++;
    }
    fn_1_412A0(1);
    fn_1_48140(0x93);
    fn_1_48140(0x89);
    fn_1_48140(0x9a);
    fn_1_48140(0x65);
    fn_1_48140(0x6d);
    fn_1_48140(0x80);
    fn_1_48140(0x58);
    fn_1_48140(0x69);
    fn_1_48140(0x75);
    fn_1_48140(0x64);
    fn_1_48140(0x74);
    fn_1_48140(0x63);
    fn_1_48140(0x6c);
    fn_1_48140(0x5a);
    fn_1_48140(0x6e);
    fn_1_48140(0x82);
    fn_1_48140(0x6b);
    fn_1_48140(0x79);
    fn_1_48140(0x68);
    fn_1_48140(0x6a);
    fn_1_48140(0x59);
    fn_1_48140(0x6f);
    fn_1_48140(0x57);
    fn_1_48140(0x72);
    fn_1_48140(0x7e);
    fn_1_48140(0x73);
    fn_1_48140(0x71);
    fn_1_48140(0x5b);
    fn_1_48140(0x81);
    fn_1_48140(0x62);
    fn_1_48140(0x7a);
    fn_1_48140(0x5d);
    fn_1_48140(0x7c);
    fn_1_48140(0x5c);
    fn_1_48140(0x61);
    fn_1_48140(0x60);
    fn_1_48140(0x5e);
    fn_1_48140(0x7f);
    fn_1_48140(0x5f);
    fn_1_48140(0x77);
    fn_1_48140(0x70);
    fn_1_48140(0x76);
    fn_1_48140(0x78);
    fn_1_48140(0x7d);
    fn_1_A0AA4();
    fn_1_435C(lbl_16_bss_14C);
    fn_1_41A8();
    fn_1_435C(lbl_16_bss_150);
    fn_1_41A8();
    fn_1_46B4(lbl_801A6410, lbl_16_bss_0,
              "profile.c", VERSION_SELECT(218, 221, 215));
    fn_1_469BC();
    while (fn_1_467F4() != 0) {
        fn_1_451E4();
        fn_1_3308();
        fn_1_D3214();
        VIWaitForRetrace();
    }
#if VERSION == VERSION_PAL
    SprBufUnChg();
#endif
}
/* fzgx:end _epilog */

/* fzgx:begin fn_16_910 */
#include "rel/profile/profile_modes.h"
/* --- rel/profile/fn_16_910.c --- */


extern s16 lbl_1_bss_962;
extern ProfileModeCallback lbl_1_bss_71688;
extern ProfileModeCallback lbl_1_bss_7168C;

void fn_16_910(void) {
    ProfileMode *modes = lbl_16_data_82C1C;
    s32 index = lbl_1_bss_962 - PROFILE_MODE_TOP;
    lbl_1_bss_71688 = modes[index].update;
    lbl_1_bss_7168C = modes[index].leave;
    modes[index].enter();
}
/* fzgx:end fn_16_910 */

/* fzgx:begin fn_16_96C */
/* --- rel/profile/fn_16_96C.c --- */

extern s16 lbl_1_bss_968;

void fn_16_96C(void) {
    u32 v1;
    u32 v2;
    fn_16_AA8();
    if ((s32)fn_16_A38() == 0 && (s32)fn_1_4C10() == 0) {
        v1 = lbl_1_bss_8B614.unk_4;
        v2 = v1;
        if ((v1 & ~0x7FFFFFFF) != 0) {
            v2 = (v2 & 0x7FFFFFFF);
            lbl_1_bss_8B614.unk_4 = v2;
            lbl_1_bss_968 = 1;
        } else if ((v2 & 0x40000000) != 0) {
            v2 = (v2 & 0xBFFFFFFF);
            lbl_1_bss_8B614.unk_4 = v2;
            lbl_1_bss_968 = 8;
        }
    }
}
/* fzgx:end fn_16_96C */

/* fzgx:begin fn_16_9EC */
/* --- rel/profile/fn_16_9EC.c --- */

#include "rel/profile/data/task_managers.h"
extern void fn_1_3CC4(void);
extern void fn_1_407C(void);

struct fn_16_9EC_lbl_16_bss_14C {
    u32 unk_0;
};
struct fn_16_9EC_lbl_16_bss_150 {
    u32 unk_0;
};

void fn_16_9EC(void) {
    fn_1_435C(lbl_16_bss_14C);
    fn_1_407C();
    fn_1_3CC4();
    fn_1_435C(lbl_16_bss_150);
    fn_1_407C();
}
/* fzgx:end fn_16_9EC */

/* fzgx:begin fn_16_A34 */
/* --- rel/profile/fn_16_A34.c --- */

// fn_16_A34: empty in retail (single blr).
void fn_16_A34(void) {
}
/* fzgx:end fn_16_A34 */

/* fzgx:begin fn_16_A38 */
/* --- rel/profile/fn_16_A38.c --- */

struct fn_16_A38_lbl_1_bss_8B614 {
    u8 pad_0[0x4];
    u32 unk_4;
    u8 pad_8[0x44];
    u32 unk_4C;
};


u32 fn_16_A38(void) {
    u32 flags;
    if ((s32)lbl_16_bss_21C == -1) {
        fn_1_4C10();
    }
    flags = lbl_1_bss_8B614.unk_4C;
    if ((flags & 0x80000000) != 0 &&
        (flags & 0x1) == 0 &&
        (lbl_1_bss_8B614.unk_4 & 0x10000000) == 0) {
        return 1;
    }
    return fn_1_4C10() != 0;
}
/* fzgx:end fn_16_A38 */

/* fzgx:begin fn_16_AA8 */
/* --- rel/profile/fn_16_AA8.c --- */

struct fn_16_AA8_lbl_1_bss_8B614 {
    u8 pad_0[0x4C];
    u32 unk_4C;
    s16 unk_50;
    s16 unk_52;
    s16 unk_54;
};


void fn_16_AA8(void) {
    s16 delta;
    s16 value;
    struct ProfileState *p = &lbl_1_bss_8B614;

    if (!(p->unk_4C & 0x80000000)) {
        return;
    }
    delta = p->unk_50;
    value = p->unk_52;
    value += delta;
    p->unk_52 = value;
    if (delta <= 0 || value < p->unk_54) {
        if (delta >= 0) {
            return;
        }
        if (p->unk_52 > lbl_1_bss_8B614.unk_54) {
            return;
        }
    }
    p->unk_4C = 0;
}
/* fzgx:end fn_16_AA8 */

/* fzgx:begin fn_16_B10 */
/* --- rel/profile/fn_16_B10.c --- */


struct fn_16_B10_lbl_1_bss_8B614 {
    u8 pad_0[0x58];
    u16 unk_58;
};

void * fn_16_B10(void) {
    lbl_1_bss_8B614.busy = 2;
    return &lbl_1_bss_8B614;
}
/* fzgx:end fn_16_B10 */

/* fzgx:begin fn_16_B24 */
/* advances a pending mode change or screen transition; nonzero while one is still running */
static s32 profile_is_busy(void) {
    if (lbl_16_bss_21C == -1) {
        fn_1_4C10();
    }
    if ((lbl_1_bss_8B614.unk_4C & 0x80000000) && !(lbl_1_bss_8B614.unk_4C & 1) && !(lbl_1_bss_8B614.unk_4 & 0x10000000)) {
        return 1;
    }
    if (fn_1_4C10()) {
        return 1;
    }
    return 0;
}

struct Params { s16 a, b; u32 c; u8 d; u8 pad[23]; };
extern s32 fn_1_80CC4(s32,s32,s32,void *);
extern void fn_1_12AB38(void *);
extern void fn_1_80270(void *,void *);

/* loads machine index into its table entry and draws it once with its default parameters */
static void profileLoadMachine(s16 index) {
    struct Params params;

    lbl_16_bss_220[index].handle = (s16)fn_1_80CC4(index, 0, 0, &lbl_16_bss_220[index]);
    fn_80008BEC(&params, 0, sizeof(params));
    params.b = index;
    params.c = 0;
    params.d = 15;
    params.a = index;
    fn_1_12AB38(lbl_16_data_82D24);
    fn_1_80270(&params, &lbl_16_bss_220[index]);
    fn_1_12AB38(lbl_16_data_82D30);
}

/* lists the unlocked pilots in order, pilot 30 first */
static void profile_list_pilots(void) {
    s32 i;
    s32 count = 0;

    if (fn_1_F7BE4(30)) {
        lbl_16_bss_B060[(s16)count++] = 30;
    }
    for (i = 0; (u32)(s16)i < 41; i++) {
        if ((s16)i != 30 && fn_1_F7BE4(i)) {
            lbl_16_bss_B060[(s16)count++] = i;
        }
    }
    lbl_16_bss_B0B2 = count;
}

/* --- rel/profile/fn_16_B24.c --- */

struct fn_16_B24_lbl_16_bss_150 {
    u32 unk_0;
};
struct fn_16_B24_lbl_16_bss_B060 {
    u16 unk_0[41];
};
struct fn_16_B24_lbl_1_bss_8B614 {
    u8 pad_0[0xC];
    s16 unk_C;
    u8 pad_E[0x22];
    u16 unk_30;
    u8 pad_32[0x1A];
    u32 unk_4C;
    s16 unk_50;
    s16 unk_52;
    s16 unk_54;
    u8 pad_56[2];
    s16 unk_58;
};
struct fn_16_B24_lbl_1_bss_6EAD0 {
    u32 unk_0;
};

#include "rel/main_rel/__AXDSPTask.h"
extern struct fn_16_B24_lbl_1_bss_6EAD0 lbl_1_bss_6EAD0;
extern void fn_16_4E90(void *context);
extern u32 fn_1_A1588(u32, u32);
extern u32 lbl_16_bss_B0B4;

void fn_16_B24(void) {
    u32 v6;
    s32 t2;

    fn_1_435C(lbl_16_bss_150);
    fn_1_4A00(1, 15, lbl_16_bss_150);
    lbl_16_bss_B0B4 = 0;
    t2 = fn_1_3F8C("ProfileMenuDisp", fn_16_4E90, NULL, 8);
    lbl_16_data_82B00 = t2;
    lbl_16_bss_21C = -1;
    profile_list_pilots();
    if (lbl_1_bss_8B614.unk_C == -1) {
        lbl_1_bss_8B614.unk_C = 6;
    }
    lbl_1_bss_8B614.unk_4C = 0;
    lbl_1_bss_8B614.unk_4C |= 0x80000000;
    v6 = lbl_1_bss_6EAD0.unk_0;
    lbl_1_bss_8B614.unk_4C |= 0x10000000;
    lbl_1_bss_8B614.unk_50 = 1;
    lbl_1_bss_8B614.unk_52 = 0;
    lbl_1_bss_8B614.unk_54 = 15;
    lbl_1_bss_8B614.unk_30 = 0;
    fn_1_A1588(*(u32 *)(v6), 32);
}
/* fzgx:end fn_16_B24 */

/* fzgx:begin fn_16_CAC */
/* --- rel/profile/fn_16_CAC.c --- */
struct fn_16_CAC_lbl_16_bss_21C {
    s32 unk_0;
};
struct fn_16_CAC_lbl_1_bss_8B614 {
    u8 pad_0[0x4];
    u32 unk_4;
    u8 pad_8[0x44];
    u32 unk_4C;
};
struct fn_16_CAC_lbl_16_bss_150 {
    u32 unk_0;
};
extern s16 lbl_1_bss_96A;


void fn_16_CAC(void) {
    s16 temp_r3;
    u32 temp_r4;

    if (!profile_is_busy()) {
        if (lbl_16_bss_21C != -1) {
            temp_r4 = lbl_16_bss_21C;
            lbl_16_bss_21C = -1U;
            lbl_1_bss_96A = temp_r4;
            return;
        }
        temp_r3 = fn_16_E20();
        if (temp_r3 != 0) {
            fn_1_4A00(0, 0xF, lbl_16_bss_150);
            lbl_16_bss_B0B4 = 0;
        }
        if (temp_r3 == -1) {
            lbl_1_bss_8B614.unk_4 |= 0x80000000;
        }
        if (temp_r3 == 1) {
            lbl_16_bss_21C = PROFILE_MODE_DRIVER;
        }
    }
}
/* fzgx:end fn_16_CAC */

/* fzgx:begin fn_16_DC8 */
/* --- rel/profile/fn_16_DC8.c --- */



extern void fn_1_426C(u32);

void fn_16_DC8(void) {
    if (lbl_16_data_82B00 != -1) {
        fn_1_435C(lbl_16_bss_150);
        fn_1_426C(lbl_16_data_82B00);
        lbl_16_data_82B00 = -1;
    }
}
/* fzgx:end fn_16_DC8 */

/* fzgx:begin fn_16_E20 */
/* --- rel/profile/fn_16_E20.c --- */
#include "game/pad.h"

struct fn_16_E20_state {
    u8 pad_0[8];
    s16 unk_8;
    u16 unk_A;
    s16 unk_C;
    u8 pad_E[0x3E];
    u32 unk_4C;
    s16 unk_50;
    s16 unk_52;
    s16 unk_54;
    u8 pad_56[2];
    s16 unk_58;
};
extern GamePad lbl_1_bss_9F8[4];
extern void fn_1_A2D84(u32);

s16 fn_16_E20(void) {
    s16 idx;
    s16 v;
    s16 i;
    s16 found;
    s32 t;
    s32 max;

    idx = lbl_1_bss_8B614.unk_8;
    v = 0;
    if (PAD_BIT(lbl_1_bss_9F8[idx].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[idx].repeat.analog, 0)) {
        v = -1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[idx].repeat.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[idx].repeat.analog, 1)) {
        v++;
    }
    if (v != 0) {
        fn_1_A2D84(0xA9010000);
        if (v < 0) {
            lbl_1_bss_8B614.unk_4C = 0;
            lbl_1_bss_8B614.unk_4C |= 0x80000000;
            lbl_1_bss_8B614.unk_50 = v;
            lbl_1_bss_8B614.unk_4C |= 0x20000001;
            lbl_1_bss_8B614.unk_52 = 0;
            lbl_1_bss_8B614.unk_54 = v * 5;
        } else {
            lbl_1_bss_8B614.unk_4C = 0;
            lbl_1_bss_8B614.unk_4C |= 0x80000000;
            lbl_1_bss_8B614.unk_50 = v;
            lbl_1_bss_8B614.unk_4C |= 0x40000001;
            lbl_1_bss_8B614.unk_52 = 0;
            lbl_1_bss_8B614.unk_54 = v * 5;
        }
        for (i = 0; i < 41; i++) {
            if (lbl_16_bss_B060[i] == lbl_1_bss_8B614.unk_C) {
                found = i;
                break;
            }
        }
        do {
            max = lbl_16_bss_B0B2 - 1;
            t = found + v;
            found = (t > max) ? 0 : ((t < 0) ? max : t);
        } while (fn_1_F7BE4(lbl_16_bss_B060[found]) == 0);
        lbl_1_bss_8B614.unk_C = lbl_16_bss_B060[found];
    }
    if (PAD_BIT(lbl_1_bss_9F8[idx].pressed.buttons, 9)) {
        fn_1_A2D84(0xA9010200);
        return -1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[idx].pressed.buttons, 8)) {
        fn_1_A2D84(0xA9010100);
        return 1;
    }
    return 0;
}
/* fzgx:end fn_16_E20 */

/* fzgx:begin fn_16_1038 */
#include "rel/profile/profile_modes.h"
#include "types.h"
#include "rel/profile/data/lbl_16_bss_B0B8.h"
#include "rel/profile/profile_state.h"

struct Panel { u8 pad0[0xA8]; f32 depth; };


extern s16 lbl_1_bss_966;
extern s16 lbl_16_bss_860B8[4];
extern void fn_16_6508(void *context);
extern void fn_1_49410(void);
extern void fn_1_495B0(u32);
extern void fn_1_4965C(u8);
extern void fn_1_4955C(f32, f32);
extern void fn_1_49590(f32);
#if VERSION == VERSION_JPN
extern void fn_1_4D784(s32, s32, s32, char *, ...);
#else
extern void fn_1_4D784(s32, s32, s32, s32, char *, ...);
#endif
extern char *strcpy(char *, const char *);
extern s32 fn_1_4B16C(s32);
extern s32 fn_1_12CB04(s16);
extern void fn_1_46838(s16);
extern s16 fn_1_12C930(s16);
extern u8 *fn_1_12D254(s32, s32);
extern s32 fn_1_465D0(u8 *, s32);
extern s16 fn_1_12CCB0(s16, s16);
extern s16 fn_1_46B44(u32, u32);
#include "rel/main_rel/task_manager.h"
extern void fn_1_4A00(s32 enabled, u8 mode, void *value);
#include "rel/main_rel/__AXDSPTask.h"
extern s32 fn_1_80CC4(s32, s32, s32, void *);
extern void fn_80008BEC(void *, int, u32);
extern void fn_1_12AB38(void *);
extern void fn_1_80270(void *, void *);
extern void fn_800713E0(void *, u32);
extern void fn_1_8019C(void *);
extern void fn_1_47F74(s32);
extern u32 fn_1_A1964(u32);


/* WARNING: compiler-diff device, not original code. Layout stub for .rodata 0x4..0x2C: a zero word, 320/240
   (screen centre), 0.001, 0.01, 0.5, 480, 2.0 and the unsigned int-to-float bias. Nothing in retail reads them
   except 0.5 (fn_16_1038). customize.c and sel.c start with the same run (sel with 1e-5 and 1e-4), so the
   original was a static helper copied into each file; no module kept its code. Retail has no copy; the link
   strips this one (strip_allow.txt). */
static void profile_layout_rodata_4(f32 *o, u32 *w, u32 u) {
    static const u32 zero[1] = { 0 };
    w[0] = zero[0];
    o[0] = 320.0f;
    o[1] = 240.0f;
    o[2] = 0.001f;
    o[3] = 0.01f;
    o[4] = 0.5f;
    o[5] = 480.0f;
    o[6] = 2.0f;
    o[7] = (f32)u;
}

struct Screen {
    u8 a, b, c, d;
    s16 w, h;
    s16 x, y;
    f32 sx, sy;
    u8 e;
    u8 pad15;
    u8 f;
    s8 g;
    s16 i;
    u8 pad1A[2];
    u32 j;
};

extern u32 lbl_801A66B4;
extern struct Screen lbl_1_bss_58;

/* camera of the pilot page */
static void profileSetPilotView(void) {
    lbl_1_bss_8B614.unk_10 = 0.5f;
    lbl_1_bss_8B614.unk_14 = -4.5f;
    lbl_1_bss_8B614.unk_18 = -17.5f;
    lbl_1_bss_8B614.unk_1C = 0.5f;
    lbl_1_bss_8B614.unk_20 = 0.0f;
    lbl_1_bss_8B614.unk_24 = 0.0f;
    lbl_1_bss_8B614.unk_28 = 330;
    lbl_1_bss_8B614.unk_2A = 330;
    lbl_1_bss_8B614.unk_34 = 0.0f;
    lbl_1_bss_8B614.unk_38 = 0.5f;
    lbl_1_bss_8B614.unk_3C = -2.9f;
    lbl_1_bss_8B614.unk_40 = 0.0f;
    lbl_1_bss_8B614.unk_44 = 0.5f;
    lbl_1_bss_8B614.unk_48 = 0.0f;
    ((struct Panel *)lbl_16_bss_154)->depth = 30.0f;
}

/* camera of the machine page */
static void profileSetMachineView(void) {
    lbl_1_bss_8B614.unk_10 = 0.0f;
    lbl_1_bss_8B614.unk_14 = 0.87843137f;
    lbl_1_bss_8B614.unk_18 = -11.0f;
    lbl_1_bss_8B614.unk_1C = 0.0f;
    lbl_1_bss_8B614.unk_20 = 0.87843137f;
    lbl_1_bss_8B614.unk_24 = 0.0f;
    lbl_1_bss_8B614.unk_28 = 330;
    lbl_1_bss_8B614.unk_2A = 330;
}

/* Ending-movie path setup. Defined ahead of fn_16_1038 in the original: its three string
 * literals precede "DriverProfileDisp" in retail .data, and fn_16_14D4 inlines it. */
extern char lbl_1_bss_198[];
extern char *lbl_1_data_370[];
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
#define NEXT_INDEX(n) ((n) == 30 ? 0 : ((n) > 30 ? (n) : (n) + 1))
static void profile_ending_movie(struct ProfileState *state) {
    sprintf(lbl_1_bss_198, "BMP%02d_0300", NEXT_INDEX(state->unk_C));
    sprintf(lbl_1_bss_198 + 0x40, "movie/ending/%s", lbl_1_data_370[NEXT_INDEX(state->unk_C)]);
    strcpy(lbl_1_bss_198 + 0x80, "end");
    lbl_1_bss_58.a = lbl_801A66B4;
    lbl_1_bss_58.b = 1;
    lbl_1_bss_58.c = 0;
    lbl_1_bss_58.w = 640;
    lbl_1_bss_58.h = 336;
    lbl_1_bss_58.e = 7;
    lbl_1_bss_58.d = 0;
    lbl_1_bss_58.x = 0;
    lbl_1_bss_58.y = 0;
    lbl_1_bss_58.sx = 1.0f;
    lbl_1_bss_58.sy = 1.0f;
    lbl_1_bss_58.f = 0;
    lbl_1_bss_58.g = 0xFF;
    lbl_1_bss_58.i = -1;
    lbl_1_bss_58.j = 0;
    lbl_1_bss_58.w = 320;
    lbl_1_bss_58.h = 240;
    lbl_1_bss_58.e = 2;
    lbl_1_bss_58.c = 1;
}

/* frees the last pilot's portrait and machine pictures and starts loading those of pilot index */
static inline void profileLoadPictures(s16 index) {
    s32 count;
    s16 i;
    s16 j;

    count = fn_1_12CB04(index);
    if (lbl_1_bss_8B614.subs[0].id != -1) {
        fn_1_46838(lbl_1_bss_8B614.subs[0].id);
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_8B614.subs[i + 1].id != -1) {
            fn_1_46838(lbl_1_bss_8B614.subs[i + 1].id);
        }
    }
    if (lbl_1_bss_8B614.cursor != -1) {
        fn_1_46838(lbl_1_bss_8B614.cursor);
    }
    lbl_1_bss_8B614.busy = 0;
    lbl_1_bss_8B614.subs[0].id = fn_1_465D0(lbl_1_bss_8B614.subs[0].handle = fn_1_12D254(fn_1_12C930(index), lbl_1_bss_8B614.unk_5Cs), 1);
    for (j = 0; j < (s16)count; j++) {
        lbl_1_bss_8B614.subs[j + 1].handle = fn_1_12D254(fn_1_12CCB0(index, j), lbl_1_bss_8B614.unk_5Cs);
        lbl_1_bss_8B614.subs[j + 1].id = fn_1_465D0(lbl_1_bss_8B614.subs[j + 1].handle, 1);
    }
    lbl_1_bss_8B614.busy = 1;
    lbl_1_bss_8B614.cursor = fn_1_46B44(lbl_1_bss_8B614.unk_64u, lbl_1_bss_8B614.unk_68);
}

void fn_16_1038(void) {
    char buf[2048];

    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    fn_1_4955C(0.625f, 0.625f);
#if VERSION == VERSION_JPN
    /* language 5 is Japanese; this release has no word wrap argument */
    if (lbl_1_bss_8B614.unk_A == 5) {
        fn_1_4D784(0, 1, 0xE4, buf, lbl_16_bss_4[lbl_1_bss_8B614.unk_C] + (lbl_1_bss_8B614.unk_A << 11));
    } else {
        fn_1_4D784(1, 0, 0xE4, buf, lbl_16_bss_4[lbl_1_bss_8B614.unk_C] + (lbl_1_bss_8B614.unk_A << 11));
    }
#else
    switch (lbl_1_bss_8B614.unk_A) {
    case 0:
#if VERSION == VERSION_PAL
    default:
#endif
        fn_1_49590(0.5f);
        break;
    case 5:
        break;
    }
    if (lbl_1_bss_8B614.unk_A == 5) {
        fn_1_4D784(0, 0, 1, 0xE4, buf, lbl_16_bss_4[lbl_1_bss_8B614.unk_C] + (lbl_1_bss_8B614.unk_A << 11));
    } else {
        fn_1_4D784(1, 0, 1, 0xE4, buf, lbl_16_bss_4[lbl_1_bss_8B614.unk_C] + (lbl_1_bss_8B614.unk_A << 11));
    }
#endif
    strcpy(lbl_16_bss_B0B8.biographies[lbl_1_bss_8B614.unk_C][lbl_1_bss_8B614.unk_A], buf);
    lbl_1_bss_8B614.unk_E = 0;
    lbl_16_bss_860B8[0] = fn_1_4B16C((s32)lbl_16_bss_B0B8.biographies[lbl_1_bss_8B614.unk_C][lbl_1_bss_8B614.unk_A]);
    profileLoadPictures(lbl_1_bss_8B614.unk_C);

    fn_1_435C(lbl_16_bss_150);
    fn_1_4A00(1, 15, lbl_16_bss_150);
    lbl_16_bss_B0B4 = 0;
    lbl_16_data_82B00 = fn_1_3F8C("DriverProfileDisp", fn_16_6508, NULL, 8);
    lbl_16_bss_21C = -1;
    profileLoadMachine(lbl_1_bss_8B614.unk_C);
    fn_800713E0(lbl_16_bss_220[lbl_1_bss_8B614.unk_C].objects[lbl_1_bss_8B614.unk_5Cs][0], lbl_16_bss_220[lbl_1_bss_8B614.unk_C].items[lbl_1_bss_8B614.unk_30]);
    fn_1_8019C(lbl_16_bss_220[lbl_1_bss_8B614.unk_C].objects[lbl_1_bss_8B614.unk_5Cs][0]);
    fn_1_47F74(lbl_16_data_82B54[lbl_1_bss_8B614.unk_C]);
    profileSetPilotView();
    lbl_1_bss_8B614.unk_4C = 0;
    lbl_1_bss_8B614.unk_4C |= 0x80000000;
    lbl_1_bss_8B614.unk_4C |= 0x10000000;
    lbl_1_bss_8B614.unk_50 = 1;
    lbl_1_bss_8B614.unk_52 = 0;
    lbl_1_bss_8B614.unk_54 = 15;
    if (lbl_1_bss_966 != PROFILE_MODE_MACHINE) {
        fn_1_A1964((u8)lbl_1_bss_8B614.unk_C);
    }
}
/* fzgx:end fn_16_1038 */

/* fzgx:begin fn_16_14D4 */
#include "rel/profile/profile_modes.h"
#include "types.h"
#include "rel/profile/profile_modes.h"
#include "rel/profile/profile_state.h"


struct Bss0 {
    u8 pad0[0x14C];
    u32 handle14C;
    u32 handle150;
    u8 pad154[0x21C - 0x154];
    s32 next21C;
};

extern u32 lbl_801A66C0;
extern u32 lbl_801A66B4;
extern s16 lbl_1_bss_96A;
extern char lbl_1_bss_198[];
extern char *lbl_1_data_370[];
extern struct Screen lbl_1_bss_58;

extern s32 fn_16_1A24(void);
extern s16 fn_1_12C930(s16);
extern void fn_1_8F198(void *, s32, u32, u32);
extern int fn_1_41488(StringTable *, const char *);
extern void fn_1_933D8(void *, Slot *, u16);
#include "rel/main_rel/task_manager.h"
#include "rel/main_rel/__AXDSPTask.h"
extern void fn_1_8F62C(void *context);
extern s16 fn_1_12CCB0(s16, s16);
extern s32 fn_1_12CB04(s16);
extern s32 fn_1_4C10(void);
extern void fn_1_4A00(s32 enabled, u8 mode, void *value);
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);

#define NEXT_INDEX(n) ((n) == 30 ? 0 : ((n) > 30 ? (n) : (n) + 1))


static inline void profile_start_cars(s16 index, struct ProfileState *s2, int name) {
    s16 i;

    for (i = 0; i < (s16)fn_1_12CB04(index); i++) {
        fn_1_8F198(&(&lbl_1_bss_8B614.subs[1])[i].car, fn_1_12CCB0(index, i), s2->unk_5C, s2->unk_60);
        fn_1_933D8(&(&lbl_1_bss_8B614.subs[1])[i].car, &(&lbl_1_bss_8B614.subs[1])[i].car.slot, name);
        fn_1_435C(lbl_16_bss_14C);
        lbl_16_data_82B08[i] = fn_1_3F8C(lbl_16_data_82D34, fn_1_8F62C, &(&lbl_1_bss_8B614.subs[1])[i].car, 8);
    }
}

void fn_16_14D4(void) {
    struct ProfileState *state;
    s16 index;
    struct ProfileState *s2;
    int name;
    s32 res;

    
    
    state = (struct ProfileState *)&lbl_1_bss_8B614;
    index = state->unk_C;
    if (state->busy == 2 && lbl_801A66C0 >= 120) {
        s32 t = fn_1_12C930(index);
        Car *car;
        s2 = (struct ProfileState *)&lbl_1_bss_8B614;
        car = &s2->subs[0].car;
        fn_1_8F198(car, t, s2->unk_5C, s2->unk_60);
        name = fn_1_41488(lbl_1_bss_8B614.subs[0].car.slot.field_8->table, (char *)lbl_16_data_82B34[0]);
        fn_1_933D8(car, &lbl_1_bss_8B614.subs[0].car.slot, name);
        fn_1_435C(lbl_16_bss_14C);
        lbl_16_data_82B04 = fn_1_3F8C(lbl_16_data_82D34, fn_1_8F62C, car, 8);
        profile_start_cars(index, s2, name);
        state->busy = 4;
        lbl_1_bss_8B614.unk_4C = 0;
        lbl_1_bss_8B614.unk_4C |= 0x80000000;
        lbl_1_bss_8B614.unk_4C |= 0x04000001;
        lbl_1_bss_8B614.unk_50 = 1;
        lbl_1_bss_8B614.unk_52 = 0;
        lbl_1_bss_8B614.unk_54 = 120;
    }
    if (profile_is_busy()) {
        return;
    }
    if (lbl_16_bss_21C != -1) {
        s32 next = lbl_16_bss_21C;
        lbl_16_bss_21C = -1;
        lbl_1_bss_96A = next;
        return;
    }
    res = fn_16_1A24();
    if ((s16)res != 0) {
        fn_1_4A00(0, 15, lbl_16_bss_150);
        lbl_1_bss_8B614.unk_4C = 0;
        lbl_1_bss_8B614.unk_4C |= 0x80000000;
        lbl_16_bss_B0B4 = 0;
        lbl_1_bss_8B614.unk_4C |= 0x08000000;
        lbl_1_bss_8B614.unk_50 = 1;
        lbl_1_bss_8B614.unk_52 = 0;
        lbl_1_bss_8B614.unk_54 = 15;
    }
    if ((s16)res == -1) {
        lbl_16_bss_21C = PROFILE_MODE_MENU;
    }
    if ((s16)res == 1) {
        lbl_16_bss_21C = PROFILE_MODE_MACHINE;
    } else if ((s16)res == 2) {
        profile_ending_movie(state);
        lbl_1_bss_8B614.unk_4 |= 0x40000000;
    }
}
/* fzgx:end fn_16_14D4 */

/* fzgx:begin fn_16_18CC */
#include "types.h"
#include "game/pad.h"
#include "rel/profile/profile_state.h"

extern GamePad lbl_1_bss_9F8[4];
#include "rel/profile/data/task_managers.h"
#include "rel/profile/profile_modes.h"
extern const f32 lbl_16_rodata_0[22];
void fn_16_18CC(void);
s32 fn_16_1A24(void);
void fn_16_1D18(void);
void fn_16_1F1C(void);
void fn_16_2054(void);
s32 fn_16_20F4(void);
void fn_16_2328(void);
void fn_16_23A8(void);
void fn_16_24A4(void);
s32 fn_16_24FC(void);
void fn_16_2528(void);
#include "rel/main_rel/__AXDSPTask.h"
extern void fn_1_426C(u32);
extern void fn_1_4A00(s32 enabled, u8 mode, void *value);

/* --- rel/profile/fn_16_18CC.c --- */

typedef struct {
    s32 active;
    s32 entries[5];
} Sig_fn_1_8F494_Fn1_8F494_Object;

struct fn_16_18CC_Tbl {
    u32 unk_0[1];
};

/* save handles after the profile text data; retail addresses them off one base (data_0 + 0x80000) */
struct fn_16_18CC_ProfileHandles {
    u8 pad_0[0x2B00];
    s32 bioHandle;      /* 0x2B00 */
    s32 machineHandle;  /* 0x2B04 */
    s32 entryHandle[19];/* 0x2B08 */
    struct fn_16_18CC_Tbl tbl; /* 0x2B54 */
};


#include "rel/profile/data/task_managers.h"

#include "rel/main_rel/task_manager.h"
extern void fn_1_8F494(void *);
extern s32 fn_1_12CB04(s16);
extern void fn_1_48140(int);
extern void fn_1_80F1C(s32, void *);

/* frees the car models profile_start_cars loaded and removes their display tasks */
static inline void profile_stop_cars(s16 idx) {
    s16 i;

    if (lbl_1_bss_8B614.busy == 4) {
        fn_1_8F494(&lbl_1_bss_8B614.subs[0].car);
        if (lbl_16_data_82B04 != -1) {
            fn_1_435C(lbl_16_bss_14C);
            fn_1_426C(lbl_16_data_82B04);
            lbl_16_data_82B04 = -1;
        }
        for (i = 0; i < (s16)fn_1_12CB04(idx); i++) {
            fn_1_8F494(&(&lbl_1_bss_8B614.subs[1])[i].car);
            if (lbl_16_data_82B08[i] != -1) {
                fn_1_435C(lbl_16_bss_14C);
                fn_1_426C(lbl_16_data_82B08[i]);
                lbl_16_data_82B08[i] = -1;
            }
        }
        lbl_1_bss_8B614.busy = 0;
    }
}

void fn_16_18CC(void) {
    ProfileMachine *e;

    if (lbl_16_data_82B00 != -1) {
        fn_1_435C(lbl_16_bss_150);
        fn_1_426C(lbl_16_data_82B00);
        lbl_16_data_82B00 = -1;
    }
    profile_stop_cars(lbl_1_bss_8B614.unk_C);
    fn_1_48140(lbl_16_data_82B54[lbl_1_bss_8B614.unk_C]);
    e = &lbl_16_bss_220[lbl_1_bss_8B614.unk_C];
    fn_1_80F1C((s16)e->handle, e);
}
/* fzgx:end fn_16_18CC */

/* fzgx:begin fn_16_1A24 */
#include "game/pad.h"
#include "rel/profile/profile_state.h"
extern int fn_1_41488(StringTable *, const char *);
extern s16 lbl_16_bss_860B8[4];
extern s32 fn_1_95120(Slot *);
extern s32 fn_1_FA1A8(u32);
extern void fn_1_933D8(void *, Slot *, u16);
extern void fn_1_A2D84(u32);
extern GamePad lbl_1_bss_9F8[4];
extern char *lbl_16_data_82B34[8];
s32 fn_16_1A24(void) {
    s16 idx;
    s32 dir;
    s32 sel;
    s16 max;
    s16 prev;
    s32 i;
    s32 name;
    Car *car;
    struct ProfileState *state;

    idx = lbl_1_bss_8B614.unk_8;
    dir = 0;
    if (PAD_BIT(lbl_1_bss_9F8[idx].pressed.buttons, 9)) {
        fn_1_A2D84(0xA9010200);
        return -1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[idx].pressed.buttons, 10)) {
        fn_1_A2D84(0xA9010100);
        return 1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[idx].pressed.buttons, 11) && fn_1_FA1A8(lbl_1_bss_8B614.unk_C) == 1) {
        fn_1_A2D84(0xA9010100);
        return 2;
    }
    if (PAD_BIT(lbl_1_bss_9F8[idx].repeat.analog, 8)) {
        dir = 1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[idx].repeat.analog, 9)) {
        dir--;
    }
    sel = lbl_1_bss_8B614.unk_30 + (s16)dir;
    lbl_1_bss_8B614.unk_30 = (sel > 3) ? 0 : ((sel < 0) ? 3 : sel);
    if ((s16)dir != 0) {
        fn_1_A2D84(0xA9010000);
    }
    max = lbl_16_bss_860B8[0] - 10;
    prev = lbl_1_bss_8B614.unk_E;
    if (max > 0) {
        dir = 0;
        if (PAD_BIT(lbl_1_bss_9F8[idx].repeat.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[idx].repeat.analog, 2)) {
            dir = 1;
        }
        if (PAD_BIT(lbl_1_bss_9F8[idx].repeat.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[idx].repeat.analog, 3)) {
            dir--;
        }
        sel = lbl_1_bss_8B614.unk_E + (s16)dir;
        if (sel < 0) {
            sel = 0;
        } else if (sel > max) {
            sel = max;
        }
        lbl_1_bss_8B614.unk_E = sel;
    } else {
        lbl_1_bss_8B614.unk_E = 0;
    }
    if (prev != lbl_1_bss_8B614.unk_E) {
        if ((lbl_1_bss_8B614.unk_4C & 0x80000000) == 0) {
            lbl_1_bss_8B614.unk_50 = dir;
            lbl_1_bss_8B614.unk_4C = 0;
            lbl_1_bss_8B614.unk_4C |= 0x80000000;
            lbl_1_bss_8B614.unk_4C |= 0x02000001;
            lbl_1_bss_8B614.unk_52 = 0;
            lbl_1_bss_8B614.unk_54 = dir * 5;
        }
        fn_1_A2D84(0xA9010000);
    }
    if (lbl_1_bss_8B614.busy == 4) {
        car = &lbl_1_bss_8B614.subs[0].car;
        if (fn_1_95120(&car->slot) != 0) {
            name = fn_1_41488(car->slot.field_8->table, lbl_16_data_82B34[lbl_1_bss_8B614.unk_0]);
            fn_1_933D8(car, &car->slot, name);
            state = &lbl_1_bss_8B614;
            for (i = 0; (s16)i < (s16)fn_1_12CB04(state->unk_C); i++) {
                fn_1_933D8(&(&state->subs[1])[i].car, &(&state->subs[1])[i].car.slot, name);
            }
            lbl_1_bss_8B614.unk_0++;
            lbl_1_bss_8B614.unk_0 &= 7;
        }
    }
    return 0;
}
/* fzgx:end fn_16_1A24 */

/* fzgx:begin fn_16_1D18 */
#include "rel/profile/profile_modes.h"

/* --- rel/profile/fn_16_1D18.c --- */
extern u32 lbl_16_bss_B0B4;
extern s32 lbl_16_bss_21C;
extern void fn_16_6B24(void *context);
extern s32 fn_1_80CC4(s32,s32,s32,void *);
extern void fn_80008BEC(void *,int,u32);
extern void fn_1_12AB38(void *);
extern void fn_1_80270(void *,void *);
extern void fn_800713E0(void *,u32);
extern void fn_1_8019C(void *);
extern void fn_1_47F74(s32);

void fn_16_1D18(void) {
    struct ProfileState *state;

    fn_1_435C(lbl_16_bss_150);
    fn_1_4A00(1, 15, lbl_16_bss_150);
    lbl_16_bss_B0B4 = 0;
    lbl_16_data_82B00 = fn_1_3F8C("MachineProfileDisp", fn_16_6B24, NULL, 8);
    state = &lbl_1_bss_8B614;
    lbl_16_bss_21C = -1;
    profileSetMachineView();
    profileLoadMachine(state->unk_C);
    fn_800713E0(lbl_16_bss_220[state->unk_C].objects[lbl_1_bss_8B614.unk_5Cs][0], lbl_16_bss_220[state->unk_C].items[lbl_1_bss_8B614.unk_30]);
    fn_1_8019C(lbl_16_bss_220[state->unk_C].objects[lbl_1_bss_8B614.unk_5Cs][0]);
    fn_1_47F74(lbl_16_data_82B54[state->unk_C]);
    lbl_1_bss_8B614.unk_4C = 0;
    lbl_1_bss_8B614.unk_4C |= 0x80000000;
    lbl_1_bss_8B614.unk_4C |= 0x10000000;
    lbl_1_bss_8B614.unk_50u = 1;
    lbl_1_bss_8B614.unk_52u = 0;
    lbl_1_bss_8B614.unk_54u = 15;
    lbl_1_bss_8B614.unk_2C = 0;
}
/* fzgx:end fn_16_1D18 */

/* fzgx:begin fn_16_1F1C */
/* --- rel/profile/fn_16_1F1C.c --- */

extern s16 lbl_1_bss_96A;
extern s32 fn_1_4C10(void);

void fn_16_1F1C(void) {
    s32 v;
    u32 v2;

    if (!profile_is_busy()) {
        s32 *slot = &lbl_16_bss_21C;
        if ((s32)*slot != -1) {
            v2 = *slot;
            *slot = -1;
            lbl_1_bss_96A = v2;
        } else {
            v = fn_16_20F4();
            if ((s16)v != 0) {
                fn_1_4A00(0, 15, lbl_16_bss_150);
                lbl_1_bss_8B614.unk_4C = 0;
                lbl_1_bss_8B614.unk_4C |= 0x80000000;
                lbl_16_bss_B0B4 = 0;
                lbl_1_bss_8B614.unk_4C |= 0x08000000;
                lbl_1_bss_8B614.unk_50u = 1;
                lbl_1_bss_8B614.unk_52u = 0;
                lbl_1_bss_8B614.unk_54u = 15;
            }
            if ((s16)v == -1) {
                lbl_16_bss_21C = PROFILE_MODE_DRIVER;
            }
        }
    }
}
/* fzgx:end fn_16_1F1C */

/* fzgx:begin fn_16_2054 */
/* --- rel/profile/fn_16_2054.c --- */





void fn_16_2054(void) {
    ProfileMachine *temp_r4;

    if (lbl_16_data_82B00 != -1) {
        fn_1_435C(lbl_16_bss_150);
        fn_1_426C(lbl_16_data_82B00);
        lbl_16_data_82B00 = -1;
    }
    fn_1_48140(lbl_16_data_82B54[lbl_1_bss_8B614.unk_C]);
    temp_r4 = &lbl_16_bss_220[lbl_1_bss_8B614.unk_C];
    fn_1_80F1C((s16)temp_r4->handle, temp_r4);
}
/* fzgx:end fn_16_2054 */

/* fzgx:begin fn_16_20F4 */
/* --- rel/profile/fn_16_20F4.c --- */
#include "game/pad.h"
struct fn_16_20F4_9F8 {
    u16 unk_0;
    u8 pad_2[0x6];
    u16 unk_8;
    u16 unk_A;
    u8 pad_C[0x6];
    u16 unk_12;
};
struct fn_16_20F4_A48 {
    s8 unk_0;
    s8 unk_1;
    u8 pad_2[0xE];
};
struct fn_16_20F4_BF0 {
    u8 pad_0[0xC];
    f32 unk_C;
    u8 pad_10[0x10];
};
extern struct fn_16_20F4_A48 lbl_1_bss_A48[];
extern struct fn_16_20F4_BF0 lbl_1_bss_BF0[];
/* keeps v in 0..max, jumping to the other end when it leaves the range */
static inline s32 wrapIndex(s32 v, s32 max) {
    s32 r;

    if (v > max) {
        r = 0;
    } else {
        r = max;
        if (v >= 0) {
            r = v;
        }
    }
    return r;
}

static inline f32 clampRange(f32 v, f32 lo, f32 hi) {
    if (v < lo) {
        return lo;
    }
    if (v > hi) {
        return hi;
    }
    return v;
}

s32 fn_16_20F4(void) {
    s32 idx = lbl_1_bss_8B614.unk_8;
    s16 flag = 0;
    lbl_1_bss_8B614.unk_2A = wrapIndex(lbl_1_bss_8B614.unk_2A + lbl_1_bss_A48[idx].unk_0 / 20, 0x168);
    lbl_1_bss_8B614.unk_28 = wrapIndex(lbl_1_bss_8B614.unk_28 + lbl_1_bss_A48[idx].unk_1 / 20, 0x168);
    lbl_1_bss_8B614.unk_18 = clampRange(lbl_1_bss_8B614.unk_18 + lbl_1_bss_BF0[idx].unk_C / 2.0f, -30.0f, -6.0f);
    if (PAD_BIT(lbl_1_bss_9F8[idx].pressed.buttons, 4)) {
        fn_1_A2D84(0xA9010000);
        lbl_1_bss_8B614.unk_2C = lbl_1_bss_8B614.unk_2C != 1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[idx].repeat.analog, 8)) {
        flag = 1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[idx].repeat.analog, 9)) {
        flag--;
    }
    if (flag != 0) {
        lbl_1_bss_8B614.unk_30 = wrapIndex(lbl_1_bss_8B614.unk_30 + flag, 3);
        fn_1_A2D84(0xA9010000);
    }
    if (PAD_BIT(lbl_1_bss_9F8[idx].pressed.buttons, 9)) {
        fn_1_A2D84(0xA9010000 + 0x200);
        return -1;
    }
    return 0;
}
/* fzgx:end fn_16_20F4 */

/* fzgx:begin fn_16_2328 */
/* --- rel/profile/fn_16_2328.c --- */

extern void fn_16_6CD8(void *context);

struct fn_16_2328_lbl_16_bss_150 {
    u32 unk_0;
};

void fn_16_2328(void) {
    s32 t2;
    fn_1_435C(lbl_16_bss_150);
    fn_1_4A00(1, 15, lbl_16_bss_150);
    lbl_16_bss_B0B4 = 0;
    t2 = fn_1_3F8C("MovieProfileDisp", fn_16_6CD8, NULL, 8);
    lbl_16_data_82B00 = t2;
    lbl_16_bss_21C = -1;
}
/* fzgx:end fn_16_2328 */

/* fzgx:begin fn_16_23A8 */
/* --- rel/profile/fn_16_23A8.c --- */


void fn_16_23A8(void) {
    s32 r;

    if (!profile_is_busy()) {
        s32 *p = &lbl_16_bss_21C;
        if ((s32)*p != -1) {
            u32 t = *p;
            *p = -1;
            lbl_1_bss_96A = t;
        } else {
            r = fn_16_24FC();
            if ((s16)r != 0) {
                fn_1_4A00(0, 15, lbl_16_bss_150);
                lbl_16_bss_B0B4 = 0;
            }
            if ((s16)r == -1) {
                lbl_16_bss_21C = PROFILE_MODE_DRIVER;
            }
        }
    }
}
/* fzgx:end fn_16_23A8 */

/* fzgx:begin fn_16_24A4 */
/* --- rel/profile/fn_16_24A4.c --- */




void fn_16_24A4(void) {
    if (lbl_16_data_82B00 != -1) {
        fn_1_435C(lbl_16_bss_150);
        fn_1_426C(lbl_16_data_82B00);
        lbl_16_data_82B00 = -1;
    }
}
/* fzgx:end fn_16_24A4 */

/* fzgx:begin fn_16_24FC */
/* --- rel/profile/fn_16_24FC.c --- */


struct fn_16_24FC_lbl_1_bss_9F8_0_E20 {
    u8 pad_0[0x8];
    u16 unk_8;
    u8 pad_A[0xA];
};
struct fn_16_24FC_lbl_1_bss_9F8 {
    struct fn_16_24FC_lbl_1_bss_9F8_0_E20 unk_0[1];
};

s32 fn_16_24FC(void) {
    return (-((lbl_1_bss_9F8[lbl_1_bss_8B614.unk_8].pressed.buttons >> 9) & 0x1));
}
/* fzgx:end fn_16_24FC */

/* fzgx:begin fn_16_2528 */
/* --- rel/profile/fn_16_2528.c --- */

#include "rel/profile/data/lbl_16_bss_860C0.h"
extern void fn_80074188(u32 left, u32 top, u32 width, u32 height);

void fn_16_2528(void) {
    fn_80074188(lbl_16_bss_860C0.x, lbl_16_bss_860C0.y, lbl_16_bss_860C0.width, lbl_16_bss_860C0.height);
}
/* fzgx:end fn_16_2528 */
