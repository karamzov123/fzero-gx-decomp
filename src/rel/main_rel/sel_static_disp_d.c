/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "version.h"
#include "dolphin/types.h"
#include "ppc_intrinsics.h"
#include "game/vec3.h"
#include "game/main_rel/parts.h"
#include "rel/main_rel/archive_load.h"
#include "rel/main_rel/part_display.h"
#include "rel/main_rel/selection_text.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/game.h"

extern u32 lbl_801A63C0;
extern u32 lbl_1_bss_6D82C;
extern u8 __lower_map[];
extern int sprintf(char *s, const char *format, ...);
extern char *strcpy(char *dst, const char *src);
extern size_t strlen(const char *str);
extern char *strtok(char *string, const char *delimiters);
extern void qsort(void *arg0, u32 arg1, s32 arg2, void *callback);
extern void *bsearch(const void *key, const void *base, u32 count, u32 size, void *compare);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void fn_80071718(void *arg0);
extern void fn_800711A8(void *arg0);
extern void fn_80072558(void);
extern void lbl_8006DAEC(void);
extern void lbl_8006DBE4(void);
extern void lbl_8006DC20(void);
extern void lbl_8006E0A4(void *);
extern void *fn_1_36AD0(s16 arg0, u32 arg1);
extern s32 fn_1_465D0(char *path, s32 arg1);
extern void fn_1_55210(void *value);
extern void fn_1_556B8(void *value);
extern void fn_1_55FF0(f32 scale);
extern void fn_1_8019C(void *arg0);
extern void fn_1_12AB38(const char *arg0);
extern void fn_1_151C3C(s16 index, s16 row);
extern void fn_1_151C78(void);
extern void *fn_1_D3884(const char *name);

/* Which of the three parts of a machine a part is; part numbers 0-24, 25-49 and 50-74. */
enum { PART_BODY, PART_COCKPIT, PART_BOOSTER };
#define PART_KINDS 3u /* unsigned: retail compares the kind unsigned in every loop over the three */

/* One part on the customize list. The sort functions below and their names (default, points, performance, weight)
 * tell the fields. */
typedef struct {
    s16 id;
    s16 kind;
    f32 weight; /* 0 in the tables; fn_1_14E9E4 takes it from the part's figures */
    s16 performance;
    s16 points;
    u32 flags;
} PartInfo;

/* One machine's figures; those of a customized machine are the sum of its three parts' figures. */
typedef struct {
    u8 *name;
    f32 weight;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    f32 unk_30;
    f32 unk_34;
    f32 unk_38;
    f32 unk_3C;
    f32 unk_40;
    f32 unk_44;
    u8 unk_48;
    u8 unk_49;
    f32 unk_4C;
    f32 unk_50;
    Vec3 unk_54[4];
    Vec3 unk_84[4];
} PartParams;

/* The last 20 machine names made, with the part code and language of each. */
typedef struct {
    s16 language;
    u32 code;
    char name[0x40];
} NameCacheEntry;

typedef struct {
    s16 next;
    NameCacheEntry entries[20];
} NameCache;

u32 fn_1_14D6D8(s16 part);
void fn_1_14DEC8(CarPart *parts, void **cockpit, void **booster, s16 index, int arg4, f32 alpha);
void fn_1_14E09C(CarPart *parts, void *origin, s16 index, int arg3, f32 alpha);
void fn_1_14E1E0(CarPart *parts, void *origin, s16 index, int arg3, f32 alpha);
int fn_1_14E8A4(const PartInfo *a, const PartInfo *b);
int fn_1_14E8CC(const PartInfo *a, const PartInfo *b);
int fn_1_14E8F4(const PartInfo *a, const PartInfo *b);
int fn_1_14E91C(const PartInfo *a, const PartInfo *b);
int fn_1_14E944(const PartInfo *a, const PartInfo *b);
s32 fn_1_14E96C(const PartInfo *a, const PartInfo *b);
s32 fn_1_14E9A8(const PartInfo *a, const PartInfo *b);
s16 fn_1_14F01C(s16 kind);
s16 fn_1_14F090(s16 kind, s16 index);
s16 fn_1_14F344(s16 part);
PartParams *fn_1_14F608(s16 part);
PartParams *fn_1_14F6F8(s16 body, s16 cockpit, s16 booster, PartParams *out);
s32 fn_1_14FD6C(s32 *a, s32 *b);
void fn_1_14FD7C(u32 *codes, u32 count);
char *fn_1_14FDAC(char *text, char *delimiters, s16 index, char *out);
s32 fn_1_14FE48(char *text, char *delimiters);

s32 lbl_1_bss_8E6B0[77]; /* the part codes of the named machines, in rising order */
NameCache lbl_1_bss_8E7E4;

/* A name in the six languages: every one but Japanese uses the English name. */
#define NAME(english, japanese) { english, english, english, english, english, japanese }
#define NO_NAME(english, japanese) { english, "", "", "", "", japanese }

/* Names of the 77 machines that a set of three parts makes (Shift-JIS Japanese), in the order of their part codes. */
char *lbl_1_data_44818[77][6] = {
    NO_NAME("Gladiator", "\203\117\203\211\203\146\203\102\203\107\201\133\203\136\201\133"),
    NO_NAME("Jabberwock", "\203\127\203\203\203\157\203\105\203\110\203\142\203\116"),
    NO_NAME("Final Evolution", "\203\164\203\100\203\103\203\151\203\213\201\100\203\107\203\173\203\212\203\205\201\133\203\126\203\207\203\223"),
    NO_NAME("Super Nova", "\203\130\201\133\203\160\201\133\201\100\203\155\203\224\203\100"),
    NO_NAME("Satellite Orb", "\203\124\203\145\203\211\203\103\203\147 \203\111\201\133\203\165"),
    NO_NAME("Hard Banger", "\203\156\201\133\203\150\201\100\203\157\203\223\203\113\201\133"),
    NO_NAME("Big Ace", "\203\162\203\142\203\117\201\100\203\107\201\133\203\130"),
    NO_NAME("Hippopotamus", "\203\161\203\174\203\160\203\136\203\175\203\130"),
    NO_NAME("Don Quixote", "\203\150\203\223\201\100\203\114\203\172\201\133\203\145"),
    NO_NAME("Red Salamander", "\203\214\203\142\203\150\201\100\203\124\203\211\203\175\203\223\203\137\201\133"),
    NO_NAME("Queen Sapphire", "\203\116\203\103\201\133\203\223 \203\124\203\164\203\100\203\103\203\101"),
    NO_NAME("Centaurus", "\203\120\203\223\203\136\203\105\203\213\203\130"),
    NO_NAME("Grand Elephant", "\203\117\203\211\203\223\203\150 \203\107\203\214\203\164\203\100\203\223\203\147"),
    NO_NAME("Triumph", "\203\147\203\211\203\103\203\101\203\223\203\164"),
    NO_NAME("Scorcher", "\203\130\203\122\203\142\203\140\203\203\201\133"),
    NO_NAME("Blue Streak", "\203\165\203\213\201\133\203\130\201\100\203\147\203\212\201\133\203\116"),
    NO_NAME("White Sylph", "\203\172\203\217\203\103\203\147\201\100\203\126\203\213\203\164"),
    NO_NAME("Carbuncle", "\203\112\201\133\203\157\203\223\203\116\203\213"),
    NO_NAME("Pleiades", "\203\166\203\214\203\101\203\146\203\102\201\133\203\131"),
    NO_NAME("Chrono Symphony", "\203\116\203\215\203\155 \203\126\203\223\203\164\203\110\203\152\201\133"),
    NO_NAME("Icarus Wing", "\203\103\203\112\203\215\203\130 \203\105\203\103\203\223\203\117"),
    NO_NAME("Gargoyle", "\203\113\201\133\203\123\203\103\203\213"),
    NO_NAME("Out Rider", "\203\101\203\105\203\147\203\211\203\103\203\137\201\133"),
    NO_NAME("Liberator", "\203\212\203\170\203\214\203\103\203\136\201\133"),
    NO_NAME("Trickster", "\203\147\203\212\203\142\203\116\203\130\203\136\201\133"),
    NO_NAME("Savanna Buggy", "\203\124\203\157\203\223\203\151 \203\157\203\115\201\133"),
    NO_NAME("Blue Undine", "\203\165\203\213\201\133\201\100\203\105\203\223\203\146\203\102\201\133\203\154"),
    NO_NAME("Valkyrie", "\203\224\203\100\203\213\203\114\203\212\201\133"),
    NO_NAME("Fortissimo", "\203\164\203\110\203\213\203\145\203\102\203\142\203\126\203\202"),
    NO_NAME("Bird Of Paradise", "\203\157\201\133\203\150\201\100\203\111\203\165\201\100\203\160\203\211\203\137\203\103\203\130"),
    NO_NAME("Bahamut", "\203\157\203\156\203\200\201\133\203\147"),
    NO_NAME("Southern Cross", "\203\124\203\125\203\223\201\100\203\116\203\215\203\130"),
    NO_NAME("Sockdolager", "\203\134\203\142\203\116\203\150\203\214\203\103\203\113\201\133"),
    NO_NAME("High Roller", "\203\156\203\103 \203\215\201\133\203\211\201\133"),
    NO_NAME("Strong Gustav", "\203\130\203\147\203\215\203\223\203\117 \203\117\203\130\203\136\203\164"),
    NO_NAME("Desert Camel", "\203\146\203\125\201\133\203\147\201\100\203\114\203\203\203\201\203\213"),
    NO_NAME("Mammoth Impact", "\203\175\203\223\203\202\203\130\201\100\203\103\203\223\203\160\203\116\203\147"),
    NO_NAME("Curio Rider", "\203\116\203\212\203\111\201\100\203\211\203\103\203\137\201\133"),
    NO_NAME("Muscle Empress", "\203\175\203\142\203\130\203\213 \203\107\203\223\203\166\203\214\203\130"),
    NO_NAME("Nightmare", "\203\151\203\103\203\147\203\201\203\101"),
    NO_NAME("Almagest", "\203\101\203\213\203\175\203\121\203\130\203\147"),
    NO_NAME("King Neptune", "\203\114\203\223\203\117 \203\154\203\166\203\140\203\205\201\133\203\223"),
    NO_NAME("Bandersnatch", "\203\157\203\223\203\137\201\133\203\130\203\151\203\142\203\140"),
    NO_NAME("Beat The Beast", "\203\162\201\133\203\147 \203\125 \203\162\201\133\203\130\203\147"),
    NO_NAME("Liberty Triton", "\203\212\203\157\203\145\203\102 \203\147\203\212\203\147\203\223"),
    NO_NAME("Fire Ball", "\203\164\203\100\203\103\203\101\201\133\201\100\203\173\201\133\203\213"),
    NO_NAME("Poseidon", "\203\174\203\132\203\103\203\150\203\223"),
    NO_NAME("Leviathan", "\203\212\203\157\203\103\203\101\203\124\203\223"),
    NO_NAME("Final Revolution", "\203\164\203\100\203\103\203\151\203\213\201\100\203\214\203\173\203\212\203\205\201\133\203\126\203\207\203\223"),
    NO_NAME("Notorious Gear", "\203\155\201\133\203\147\203\212\203\101\203\130\201\100\203\115\203\101"),
    NO_NAME("Trailblazer", "\203\147\203\214\203\103\203\213\203\165\203\214\203\103\203\125\201\133"),
    NO_NAME("Enigma", "\203\107\203\152\203\117\203\175"),
    NO_NAME("Alexander", "\203\101\203\214\203\116\203\124\203\223\203\137\201\133"),
    NO_NAME("Excalibur", "\203\107\203\116\203\130\203\112\203\212\203\157\201\133"),
    NO_NAME("Hermes Star", "\203\167\203\213\203\201\203\130 \203\130\203\136\201\133"),
    NO_NAME("Thunder Storm", "\203\124\203\223\203\137\201\133\201\100\203\130\203\147\201\133\203\200"),
    NO_NAME("Crazy Minotaur", "\203\116\203\214\203\103\203\127\201\133\201\100\203\176\203\155\203\136\203\105\203\211\203\130"),
    NO_NAME("Kaleidoscope", "\203\112\203\214\203\103\203\150\203\130\203\122\201\133\203\166"),
    NO_NAME("Eliminator", "\203\107\203\212\203\176\203\154\203\103\203\136\201\133"),
    NO_NAME("Long Shot", "\203\215\203\223\203\117\201\100\203\126\203\207\203\142\203\147"),
    NO_NAME("Salvation", "\203\124\203\213\203\170\203\103\203\126\203\207\203\223"),
    NO_NAME("Sleipnir", "\203\130\203\214\203\103\203\166\203\152\203\213"),
    NO_NAME("Emerald Pegasus", "\203\107\203\201\203\211\203\213\203\150 \203\171\203\113\203\124\203\130"),
    NO_NAME("Master Work", "\203\175\203\130\203\136\201\133\201\100\203\217\201\133\203\116"),
    NO_NAME("Van Guard", "\203\224\203\100\203\223\201\100\203\113\201\133\203\150"),
    NO_NAME("Splash Mermaid", "\203\130\203\166\203\211\203\142\203\126\203\205 \203\175\201\133\203\201\203\103\203\150"),
    NO_NAME("Aqua Griffin", "\203\101\203\116\203\101\201\100\203\117\203\212\203\164\203\102\203\223"),
    NO_NAME("Turbulence", "\203\136\201\133\203\162\203\205\203\211\203\223\203\130"),
    NO_NAME("Hermit Crab", "\203\156\201\133\203\176\203\142\203\147 \203\116\203\211\203\165"),
    NO_NAME("Astro Scorpion", "\203\101\203\130\203\147\203\215\201\100\203\130\203\122\201\133\203\163\203\111\203\223"),
    NO_NAME("Prominence", "\203\166\203\215\203\176\203\154\203\223\203\130"),
    NO_NAME("El Dorado", "\203\107\203\213 \203\150\203\211\201\133\203\150"),
    NO_NAME("Paper Craft", "\203\171\201\133\203\160\201\133\201\100\203\116\203\211\203\164\203\147"),
    NO_NAME("Dragoon", "\203\150\203\211\203\117\201\133\203\223"),
    NO_NAME("Junk Rider", "\203\127\203\203\203\223\203\116\201\100\203\211\203\103\203\137\201\133"),
    NO_NAME("Ground Wave", "\203\117\203\211\203\223\203\150\201\100\203\105\203\106\203\103\203\165"),
    NO_NAME("Fantasista", "\203\164\203\100\203\223\203\136\203\127\203\130\203\136"),
};
u8 lbl_1_data_44F50[8] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }; /* Unknown retail object: nothing reads it. */

/* The runtime library's tolower. */
static inline int to_lower(int c) {
    return c == -1 ? -1 : __lower_map[c];
}

/* The archive names of the 75 parts. */
#define PART_FILES { \
    "BDY01", "BDY02", "BDY03", "BDY04", "BDY05", "BDY06", "BDY07", "BDY08", "BDY09", "BDY10", "BDY11", "BDY12", \
    "BDY13", "BDY14", "BDY15", "BDY16", "BDY17", "BDY18", "BDY19", "BDY20", "BDY21", "BDY22", "BDY23", "BDY24", \
    "BDY25", "CPT01", "CPT02", "CPT03", "CPT04", "CPT05", "CPT06", "CPT07", "CPT08", "CPT09", "CPT10", "CPT11", \
    "CPT12", "CPT13", "CPT14", "CPT15", "CPT16", "CPT17", "CPT18", "CPT19", "CPT20", "CPT21", "CPT22", "CPT23", \
    "CPT24", "CPT25", "BST01", "BST02", "BST03", "BST04", "BST05", "BST06", "BST07", "BST08", "BST09", "BST10", \
    "BST11", "BST12", "BST13", "BST14", "BST15", "BST16", "BST17", "BST18", "BST19", "BST20", "BST21", "BST22", \
    "BST23", "BST24", "BST25",                                                                                  \
}

/* The parts' own names (Shift-JIS Japanese): two words for the full name, two for the short one. */
#define PART_NAMES { \
    NAME("Brave Eagle Strike Condor", "\203\165\203\214\203\103\203\165 \203\103\201\133\203\117\203\213 \203\130\203\147\203\211\203\103\203\116 \203\122\203\223\203\150\203\213"),\
    NAME("Galaxy Falcon Cosmo Tercel", "\203\115\203\203\203\211\203\116\203\126\201\133 \203\164\203\100\203\213\203\122\203\223 \203\122\203\130\203\202 \203\136\201\133\203\132\203\213"),\
    NAME("Giant Planet Cosmic Circle", "\203\127\203\203\203\103\203\101\203\223\203\147 \203\166\203\211\203\154\203\142\203\147 \203\122\203\131\203\176\203\142\203\116 \203\124\201\133\203\116\203\213"),\
    NAME("Megalo Cruiser Heavy Bruiser", "\203\201\203\113\203\215 \203\116\203\213\201\133\203\125\201\133 \203\167\203\162\201\133 \203\165\203\213\201\133\203\125\201\133"),\
    NAME("Splash Whale Flush Grampus", "\203\130\203\166\203\211\203\142\203\126\203\205 \203\172\203\107\201\133\203\213 \203\164\203\211\203\142\203\126\203\205 \203\117\203\211\203\223\203\160\203\130"),\
    NAME("Wild Chariot Strong Tank", "\203\217\203\103\203\213\203\150 \203\140\203\203\203\212\203\111\203\142\203\147 \203\130\203\147\203\215\203\223\203\117 \203\136\203\223\203\116"),\
    NAME("Valiant Jaguar Berserk Panther", "\203\157\203\212\203\101\203\223\203\147 \203\127\203\203\203\113\201\133 \203\157\201\133\203\124\203\116 \203\160\203\223\203\124\201\133"),\
    NAME("Holy Spider Sacred Glider", "\203\172\201\133\203\212\201\133 \203\130\203\160\203\103\203\137\201\133 \203\132\203\103\203\116\203\212\203\142\203\150 \203\117\203\211\203\103\203\137\201\133"),\
    NAME("Blood Raven Slash Crow", "\203\165\203\211\203\142\203\150 \203\214\203\103\203\165\203\223 \203\130\203\211\203\142\203\126\203\205 \203\116\203\215\203\105"),\
    NAME("Funny Swallow Pretty Pigeon", "\203\164\203\100\203\152\201\133 \203\130\203\217\203\215\201\133 \203\166\203\212\203\145\203\102\201\133 \203\163\203\127\203\207\203\223"),\
    NAME("Optical Wing Photon Blade", "\203\111\203\166\203\145\203\102\203\112\203\213 \203\105\203\102\203\223\203\117 \203\164\203\110\203\147\203\223 \203\165\203\214\201\133\203\150"),\
    NAME("Mad Bull Rowdy Beetle", "\203\175\203\142\203\150 \203\165\203\213 \203\211\203\105\203\146\203\102 \203\162\201\133\203\147\203\213"),\
    NAME("Big Tyrant Jumbo Emperor", "\203\162\203\142\203\117 \203\136\203\103\203\211\203\223\203\147 \203\127\203\203\203\223\203\173 \203\107\203\223\203\171\203\211\201\133"),\
    NAME("Grand Base Great General", "\203\117\203\211\203\223\203\150 \203\170\201\133\203\130 \203\117\203\214\201\133\203\147 \203\127\203\106\203\154\203\211\203\213"),\
    NAME("Fire Wolf Burning Coyote", "\203\164\203\100\203\103\203\204\201\133 \203\105\203\213\203\164 \203\157\201\133\203\152\203\223\203\117 \203\122\203\210\201\133\203\145"),\
    NAME("Dread Hammer Gallant Gantlet", "\203\150\203\214\203\142\203\150 \203\156\203\223\203\175\201\133 \203\113\201\133\203\211\203\223\203\147 \203\113\203\223\203\147\203\214\203\142\203\147"),\
    NAME("Silver Sword Arch Javelin", "\203\126\203\213\203\157\201\133 \203\134\201\133\203\150 \203\101\201\133\203\116 \203\127\203\203\203\170\203\212\203\223"),\
    NAME("Rage Knight Stormy Bouncer", "\203\214\203\103\203\127 \203\151\203\103\203\147 \203\130\203\147\201\133\203\176\201\133 \203\157\203\105\203\223\203\124\201\133"),\
    NAME("Rapid Barrel Shock Magnum", "\203\211\203\163\203\142\203\150 \203\157\203\214\203\213 \203\126\203\207\203\142\203\116 \203\175\203\117\203\151\203\200"),\
    NAME("Sky Horse Acro Mustang", "\203\130\203\112\203\103 \203\172\201\133\203\130 \203\101\203\116\203\215 \203\200\203\130\203\136\203\223\203\117"),\
    NAME("Aqua Goose Frost Drake", "\203\101\203\116\203\101 \203\117\201\133\203\130 \203\164\203\215\203\130\203\147 \203\150\203\214\203\103\203\116"),\
    NAME("Space Cancer Astro Crab", "\203\130\203\171\201\133\203\130 \203\114\203\203\203\223\203\124\201\133 \203\101\203\130\203\147\203\215 \203\116\203\211\203\165"),\
    NAME("Metal Shell Steel Turtle", "\203\201\203\136\203\213 \203\126\203\106\203\213 \203\130\203\145\203\102\201\133\203\213 \203\136\201\133\203\147\203\213"),\
    NAME("Speedy Dragon Quick Wyvern", "\203\130\203\163\201\133\203\146\203\102\201\133 \203\150\203\211\203\123\203\223 \203\116\203\103\203\142\203\116 \203\217\203\103\203\157\201\133\203\223"),\
    NAME("Liberty Manta Flying Squid", "\203\212\203\157\203\145\203\102 \203\175\203\223\203\136 \203\164\203\211\203\103\203\223\203\117 \203\130\203\116\203\103\203\150"),\
    NAME("Wonder Worm Miracle Insect", "\203\217\203\223\203\137\201\133 \203\217\201\133\203\200 \203\176\203\211\203\116\203\213 \203\103\203\223\203\132\203\116\203\147"),\
    NAME("Rush Cyclone Dash Twister", "\203\211\203\142\203\126\203\205 \203\124\203\103\203\116\203\215\203\223 \203\137\203\142\203\126\203\205 \203\143\203\103\203\130\203\136\201\133"),\
    NAME("Combat Cannon Tornado Master", "\203\122\203\223\203\157\203\142\203\147 \203\114\203\203\203\155\203\223 \203\147\203\213\203\154\201\133\203\150 \203\175\203\130\203\136\201\133"),\
    NAME("Muscle Gorilla Spicy Tusk", "\203\175\203\142\203\130\203\213 \203\123\203\212\203\211 \203\130\203\160\203\103\203\126\201\133 \203\136\203\130\203\116"),\
    NAME("Cyber Fox Jet Vixen", "\203\124\203\103\203\157\201\133 \203\164\203\110\203\142\203\116\203\130 \203\127\203\106\203\142\203\147 \203\162\203\116\203\132\203\223"),\
    NAME("Heat Snake Flame Lizard", "\203\161\201\133\203\147 \203\130\203\154\201\133\203\116 \203\164\203\214\203\103\203\200 \203\212\203\125\201\133\203\150"),\
    NAME("Rave Drifter Active Gambler", "\203\214\203\103\203\165 \203\150\203\212\203\164\203\136\201\133 \203\101\203\116\203\145\203\102\203\165 \203\115\203\203\203\223\203\165\203\211\201\133"),\
    NAME("Aerial Bullet Air Shot", "\203\107\203\101\203\212\203\101\203\213 \203\157\203\214\203\142\203\147 \203\107\203\101\201\133 \203\126\203\207\203\142\203\147"),\
    NAME("Spark Bird Plasma Kite", "\203\130\203\160\201\133\203\116 \203\157\201\133\203\150 \203\166\203\211\203\131\203\175 \203\112\203\103\203\147"),\
    NAME("Blast Camel Blaze Giraffe", "\203\165\203\211\203\130\203\147 \203\114\203\203\203\201\203\213 \203\165\203\214\203\103\203\131 \203\127\203\211\203\164"),\
    NAME("Dark Chaser Shadow Sniper", "\203\137\201\133\203\116 \203\140\203\106\203\103\203\124\201\133 \203\126\203\203\203\150\203\105 \203\130\203\151\203\103\203\160\201\133"),\
    NAME("Garnet Phantom Jewel Mirage", "\203\113\201\133\203\154\203\142\203\147 \203\164\203\100\203\223\203\147\203\200 \203\127\203\205\203\107\203\213 \203\176\203\211\201\133\203\127\203\205"),\
    NAME("Bright Spear Shining Lancer", "\203\165\203\211\203\103\203\147 \203\130\203\163\203\101\201\133 \203\126\203\203\203\103\203\152\203\223\203\117 \203\211\203\223\203\124\201\133"),\
    NAME("Hyper Stream Battle Vortex", "\203\156\203\103\203\160\201\133 \203\130\203\147\203\212\201\133\203\200 \203\157\203\147\203\213 \203\173\203\213\203\145\203\142\203\116\203\130"),\
    NAME("Super Lynx Ultra Legion", "\203\130\201\133\203\160\201\133 \203\212\203\223\203\116\203\130 \203\105\203\213\203\147\203\211 \203\214\203\115\203\111\203\223"),\
    NAME("Crystal Egg Royal Rider", "\203\116\203\212\203\130\203\136\203\213 \203\107\203\142\203\117 \203\215\203\103\203\204\203\213 \203\211\203\103\203\137\201\133"),\
    NAME("Windy Shark Slash Typhoon", "\203\105\203\103\203\223\203\146\203\102 \203\126\203\203\201\133\203\116 \203\130\203\211\203\142\203\126\203\205 \203\136\203\103\203\164\201\133\203\223"),\
    NAME("Red Rex Crimson King", "\203\214\203\142\203\150 \203\214\203\142\203\116\203\130 \203\116\203\212\203\200\203\135\203\223 \203\114\203\223\203\117"),\
    NAME("Sonic Soldier Highway Fighter", "\203\134\203\152\203\142\203\116 \203\134\203\213\203\127\203\203\201\133 \203\156\203\103\203\105\203\106\203\103 \203\164\203\100\203\103\203\136\201\133"),\
    NAME("Maximum Star Omega Wizard", "\203\175\203\114\203\126\203\175\203\200 \203\130\203\136\201\133 \203\111\203\201\203\113 \203\105\203\102\203\125\201\133\203\150"),\
    NAME("Moon Snail Lunar Lobster", "\203\200\201\133\203\223 \203\130\203\154\203\103\203\213 \203\213\203\151\201\133 \203\215\203\165\203\130\203\136\201\133"),\
    NAME("Crazy Buffalo Mighty Bison", "\203\116\203\214\203\103\203\127\201\133 \203\157\203\142\203\164\203\100\203\215\201\133 \203\175\203\103\203\145\203\102\201\133 \203\157\203\103\203\134\203\223"),\
    NAME("Scud Viper Misty Serpent", "\203\130\203\112\203\142\203\150 \203\157\203\103\203\160\201\133 \203\176\203\130\203\145\203\102 \203\124\201\133\203\171\203\223\203\147"),\
    NAME("Round Disk Flat Saucer", "\203\211\203\105\203\223\203\150 \203\146\203\102\203\130\203\116 \203\164\203\211\203\142\203\147 \203\134\201\133\203\124\201\133"),\
    NAME("Energy Crest Fever Unicorn", "\203\107\203\151\203\127\201\133 \203\116\203\214\203\130\203\147 \203\164\203\102\201\133\203\157\201\133 \203\206\203\152\203\122\201\133\203\223"),\
    NAME("Euros -01", "\203\107\203\105\203\215\203\130-01"),                                                   \
    NAME("Triangle -GT -GT", "\203\147\203\211\203\103\203\101\203\223\203\117\203\213 GT GT"),                 \
    NAME("Velocity -J -J", "\203\170\203\215\203\126\203\145\203\102 J J"),                                     \
    NAME("Sunrise 140", "\203\124\203\223\203\211\203\103\203\131 140"),                                        \
    NAME("Saturn -SG", "\203\124\203\136\201\133\203\223 SG"),                                                  \
    NAME("Bluster -X -X", "\203\165\203\211\203\130\203\136\201\133 X X"),                                      \
    NAME("Devilfish -RX -RX", "\203\146\203\162\203\213\203\164\203\102\203\142\203\126\203\205 RX RX"),        \
    NAME("Mars -EX -EX", "\203\175\201\133\203\131 EX EX"),                                                     \
    NAME("Titan -G4 -G4", "\203\136\203\103\203\136\203\223 G4 G4"),                                            \
    NAME("Extreme -ZZ -ZZ", "\203\107\203\116\203\130\203\147\203\212\201\133\203\200 ZZ ZZ"),                  \
    NAME("Thunderbolt -V2 -V2", "\203\124\203\223\203\137\201\133\203\173\203\213\203\147 V2 V2"),              \
    NAME("Boxer -2C", "\203\173\203\116\203\124\201\133 2C"),                                                   \
    NAME("Shuttle -M2 -M2", "\203\126\203\203\203\147\203\213 M2 M2"),                                          \
    NAME("Punisher -4X -4X", "\203\160\203\152\203\126\203\203\201\133 4X 4X"),                                 \
    NAME("Scorpion -R -R", "\203\130\203\122\201\133\203\163\203\111\203\223 R R"),                             \
    NAME("Raiden -88 -88", "\203\211\203\103\203\146\203\223 88 88"),                                           \
    NAME("Impulse 220", "\203\103\203\223\203\160\203\213\203\130 220"),                                        \
    NAME("Bazooka -YS", "\203\157\203\131\201\133\203\112 YS"),                                                 \
    NAME("Meteor -RR -RR", "\203\201\203\145\203\111 RR RR"),                                                   \
    NAME("Tiger -RZ", "\203\136\203\103\203\113\201\133 RZ"),                                                   \
    NAME("Hornet -FX -FX", "\203\172\201\133\203\154\203\142\203\147 FX FX"),                                   \
    NAME("Jupiter -Q", "\203\127\203\205\203\163\203\136\201\133 Q"),                                           \
    NAME("Comet -V -V", "\203\122\203\201\203\142\203\147 V V"),                                                \
    NAME("Crown -77 -77", "\203\116\203\211\203\105\203\223 77 77"),                                            \
    NAME("Triple -Z -Z", "\203\147\203\212\203\166\203\213 Z Z"),                                               \
}

/* The parts by number. The functions that use this list read the kinds only; its last column is not the points that
 * fn_1_14E9E4's list has there. */
#define PART_INFO { \
    { 0, 0, 0.0f, 7, 0 }, { 1, 0, 0.0f, 9, 0 }, { 2, 0, 0.0f, 3, 0 }, { 3, 0, 0.0f, 1, 0 },                     \
    { 4, 0, 0.0f, 9, 0 }, { 5, 0, 0.0f, 3, 0 }, { 6, 0, 0.0f, 3, 0 }, { 7, 0, 0.0f, 5, 0 },                     \
    { 8, 0, 0.0f, 5, 0 }, { 9, 0, 0.0f, 7, 0 }, { 10, 0, 0.0f, 7, 0 }, { 11, 0, 0.0f, 3, 0 },                   \
    { 12, 0, 0.0f, 1, 0 }, { 13, 0, 0.0f, 1, 0 }, { 14, 0, 0.0f, 3, 0 }, { 15, 0, 0.0f, 1, 0 },                 \
    { 16, 0, 0.0f, 5, 0 }, { 17, 0, 0.0f, 7, 0 }, { 18, 0, 0.0f, 5, 0 }, { 19, 0, 0.0f, 5, 0 },                 \
    { 20, 0, 0.0f, 5, 0 }, { 21, 0, 0.0f, 5, 0 }, { 22, 0, 0.0f, 3, 0 }, { 23, 0, 0.0f, 9, 0 },                 \
    { 24, 0, 0.0f, 7, 0 }, { 25, 1, 0.0f, 7, 0 }, { 26, 1, 0.0f, 7, 0 }, { 27, 1, 0.0f, 1, 0 },                 \
    { 28, 1, 0.0f, 5, 0 }, { 29, 1, 0.0f, 5, 0 }, { 30, 1, 0.0f, 3, 0 }, { 31, 1, 0.0f, 9, 0 },                 \
    { 32, 1, 0.0f, 9, 0 }, { 33, 1, 0.0f, 3, 0 }, { 34, 1, 0.0f, 7, 0 }, { 35, 1, 0.0f, 9, 0 },                 \
    { 36, 1, 0.0f, 1, 0 }, { 37, 1, 0.0f, 5, 0 }, { 38, 1, 0.0f, 3, 0 }, { 39, 1, 0.0f, 3, 0 },                 \
    { 40, 1, 0.0f, 7, 0 }, { 41, 1, 0.0f, 9, 0 }, { 42, 1, 0.0f, 5, 0 }, { 43, 1, 0.0f, 5, 0 },                 \
    { 44, 1, 0.0f, 1, 0 }, { 45, 1, 0.0f, 7, 0 }, { 46, 1, 0.0f, 1, 0 }, { 47, 1, 0.0f, 5, 0 },                 \
    { 48, 1, 0.0f, 5, 0 }, { 49, 1, 0.0f, 3, 0 }, { 50, 2, 0.0f, 9, 9 }, { 51, 2, 0.0f, 5, 26 },                \
    { 52, 2, 0.0f, 5, 2 }, { 53, 2, 0.0f, 9, 1 }, { 54, 2, 0.0f, 7, 24 }, { 55, 2, 0.0f, 5, 10 },               \
    { 56, 2, 0.0f, 1, 2 }, { 57, 2, 0.0f, 7, 3 }, { 58, 2, 0.0f, 3, 10 }, { 59, 2, 0.0f, 3, 11 },               \
    { 60, 2, 0.0f, 1, 27 }, { 61, 2, 0.0f, 5, 16 }, { 62, 2, 0.0f, 3, 2 }, { 63, 2, 0.0f, 3, 19 },              \
    { 64, 2, 0.0f, 5, 26 }, { 65, 2, 0.0f, 3, 11 }, { 66, 2, 0.0f, 7, 25 }, { 67, 2, 0.0f, 7, 0 },              \
    { 68, 2, 0.0f, 3, 27 }, { 69, 2, 0.0f, 5, 17 }, { 70, 2, 0.0f, 1, 18 }, { 71, 2, 0.0f, 7, 8 },              \
    { 72, 2, 0.0f, 5, 18 }, { 73, 2, 0.0f, 7, 3 }, { 74, 2, 0.0f, 1, 3 },                                       \
}

/* fzgx:begin fn_1_14D5CC */
// Keep sampling candidates until one satisfies the required and forbidden flags.
s16 fn_1_14D5CC(s16 arg0, u32 required_mask, u32 forbidden_mask) {
    s16 candidate_index;
    s32 random_value;

    do {
        lbl_801A63C0 = lbl_801A63C0 * 0x676a4b6b + 0x33cb;
        random_value = (lbl_801A63C0 >> 16) & 0x7fff;
        candidate_index =
            fn_1_14F090(arg0, (random_value % fn_1_14F01C(arg0)));
        random_value = fn_1_14D6D8(candidate_index);
    } while ((required_mask & random_value) == 0 ||
             (forbidden_mask & fn_1_14D6D8(candidate_index)) != 0);

    return candidate_index;
}
/* fzgx:end fn_1_14D5CC */

/* fzgx:begin fn_1_14D670 */
s16 fn_1_14D670(void) {
    u32 value;
    s32 sample;
    s16 result;

    do {
        value = lbl_801A63C0 * 0x676a4b6b + 0x33cb;
        lbl_801A63C0 = value;
        sample = (value >> 16) & 0x7fff;
        result = sample % 30;
    } while (result == 2 || (u16)(result - 4) <= 2);

    return result;
}
/* fzgx:end fn_1_14D670 */

/* fzgx:begin fn_1_14D6D8 */
/* A part's flags: which game rewards it, and how its name goes into a machine's. */
u32 fn_1_14D6D8(s16 index) {
    u32 flags[75] = {
        0x80000000, 0x10000000, 0x80000000, 0x80000000, 0x80000000, 0x80000000, 0x00000000, 0x80000000, 0x10000000,  /* fzgx-allow: A1 flag words, not addresses */
        0x60000000, 0x80000000, 0x90000000, 0x00000000, 0x20000000, 0x20000000, 0x80000000, 0x80000000, 0x10000000,  /* fzgx-allow: A1 flag words, not addresses */
        0x00000000, 0x20000000, 0x20000000, 0x80000000, 0x90000000, 0x00000000, 0x00000000, 0x80000000, 0x10000000,  /* fzgx-allow: A1 flag words, not addresses */
        0x80000000, 0x00000000, 0x80000000, 0x80000000, 0x80000000, 0x20000000, 0x80000000, 0x60000000, 0x80000000,  /* fzgx-allow: A1 flag words, not addresses */
        0x00000000, 0x20000000, 0x10000000, 0x00000000, 0x80000000, 0x00000000, 0x80000000, 0x80000000, 0x10000000,  /* fzgx-allow: A1 flag words, not addresses */
        0x20000000, 0x90000000, 0x00000000, 0x90000000, 0x20000000, 0x80000009, 0x8000001A, 0x10000002, 0x60000001,  /* fzgx-allow: A1 flag words, not addresses */
        0x00000018, 0x8000000A, 0x80000002, 0x90000003, 0x0000000A, 0x8000000B, 0x0000001B, 0x20000010, 0x90000002,  /* fzgx-allow: A1 flag words, not addresses */
        0x80000013, 0x2000001A, 0x0000000B, 0x80000019, 0x20000000, 0x8000001B, 0x20000011, 0x10000012, 0x80000008,  /* fzgx-allow: A1 flag words, not addresses */
        0x80000012, 0x10000003, 0x00000003,  /* fzgx-allow: A1 flag words, not addresses */
    };

    return flags[index];
}
/* fzgx:end fn_1_14D6D8 */

/* fzgx:begin fn_1_14D728 */
void fn_1_14D728(PartSelection *source, CarPart *displays) {
    char *names[75] = PART_FILES;
    s16 kind;
    s16 lod;
    s16 i;
    s16 part;
    u8 c;
    void *model;
    char gma[0x20];
    char fmi[0x20];

    for (kind = 0; kind < PART_KINDS; kind++) {
        part = source->indices[kind];
        displays[kind].index = part;
        if (part == -1) {
            continue;
        }
        for (i = 0; i < strlen(names[part]); i++) {
            c = names[part][i];
            names[part][i] = to_lower(c);
        }
        for (lod = 0; lod < 4; lod++) {
            if (displays[kind].unk_344[lod] == NULL && (source->lod_mask & (1 << lod)) != 0) {
                if (lod == 0) {
                    sprintf(gma, "parts_%s.gma", names[part], lod);
                } else {
                    sprintf(gma, "parts_%s_0%d.gma", names[part], lod + 1);
                }
                model = fn_1_12ADA0(gma, displays[kind].unk_340);
                displays[kind].unk_344[lod] = model;
                fn_1_8019C(displays[kind].unk_344[lod]);
            }
        }
        sprintf(fmi, "parts_%s.fmi", names[part]);
        fn_1_12A7C4(fmi, displays[kind].data, sizeof(displays[kind].data));
    }
}
/* fzgx:end fn_1_14D728 */

/* fzgx:begin fn_1_14D8DC */
/* The texture that every part shares.
 * REVIEW NOTE: inferred helper. fn_1_14D8DC and, through it, fn_1_14D994 have this code at their start. */
static inline void load_texture(void) {
    if (lbl_1_bss_6D82C == 0) {
        fn_1_12AB38("vehicle/");
        lbl_1_bss_6D82C = (u32)fn_1_D3884("carcmntex.tpl");
        fn_1_12AB38("..");
    }
}

void fn_1_14D8DC(PartSelection *selections, CarPart *parts, s16 count) {
    s16 i;

    load_texture();
    fn_1_12AB38("vehicle_parts/");
    for (i = 0; i < count; i++) {
        fn_1_14D728(&selections[i], ((CarPart (*)[PART_KINDS])parts)[i]);
    }
    fn_1_12AB38("..");
}
/* fzgx:end fn_1_14D8DC */

/* fzgx:begin fn_1_14D994 */
/* Parts 0-24 are bodies, 25-49 cockpits and 50-74 boosters: one of each makes a car.
 * REVIEW NOTE: inferred helper. Retail works the three numbers out from the 32-bit value of the loop's s16 counter. */
static inline void select_car(PartSelection *selection, s32 car, u32 lod_mask) {
    selection->lod_mask = lod_mask;
    selection->indices[PART_BODY] = car;
    selection->indices[PART_COCKPIT] = car + 25;
    selection->indices[PART_BOOSTER] = car + 50;
}

void fn_1_14D994(CarPart *parts, u32 lod_mask, int flag) {
    PartSelection selections[25];
    s16 i;

    for (i = 0; i < 25; i++) {
        select_car(&selections[i], i, lod_mask);
    }
    if (flag) {
        fn_1_14D8DC(selections, parts, 25);
    } else {
        fn_1_12AB38("vehicle_parts/");
        for (i = 0; i < 25; i++) {
            fn_1_14D728(&selections[i], ((CarPart (*)[PART_KINDS])parts)[i]);
        }
        fn_1_12AB38("..");
    }
}
/* fzgx:end fn_1_14D994 */

/* fzgx:begin fn_1_14DB48 */
void fn_1_14DB48(u32 *state, CarPart *parts, u32 lod_mask) {
    PartSelection selection;
    u8 *data = (u8 *)state;

    if ((*state & (1u << 31)) == 0 || (*state & (1u << 30)) == 0) {
        return;
    }
    selection.lod_mask = lod_mask;
    selection.indices[0] = data[0x81A4];
    selection.indices[1] = data[0x81AC];
    selection.indices[2] = data[0x81B4];
    fn_1_12AB38("vehicle_parts/");
    fn_1_14D728(&selection, parts);
    fn_1_12AB38("..");
}
/* fzgx:end fn_1_14DB48 */

/* fzgx:begin fn_1_14DBCC */
void fn_1_14DBCC(CarPart *parts) {
    s16 i;
    s16 j;

    for (i = 0; i < PART_KINDS; i++) {
        for (j = 0; j < 4; j++) {
            if (parts[i].unk_344[j] != NULL) {
                fn_800711A8(parts[i].unk_344[j]);
                parts[i].unk_344[j] = NULL;
            }
        }
        if (parts[i].unk_340 != NULL) {
            fn_80071718(parts[i].unk_340);
            parts[i].unk_340 = NULL;
        }
    }
}
/* fzgx:end fn_1_14DBCC */

/* fzgx:begin fn_1_14DC68 */
void fn_1_14DC68(CarPart *parts, s16 count) {
    s16 i;

    if (lbl_1_bss_6D82C != 0) {
        fn_80071718((void *)lbl_1_bss_6D82C);
        lbl_1_bss_6D82C = 0;
    }
    fn_1_12AB38("vehicle_parts/");
    for (i = 0; i < count; i++) {
        fn_1_14DBCC(((CarPart (*)[PART_KINDS])parts)[i]);
    }
    fn_1_12AB38("..");
}
/* fzgx:end fn_1_14DC68 */

/* fzgx:begin fn_1_14DD68 */
/* A part's record of the body: where the cockpit and the booster go.
 * REVIEW NOTE: inferred helper. The two functions below are the same but for the offset. */
static inline void *find_point(CarPart *parts, int offset) {
    void *found = NULL;
    s16 i;

    for (i = 0; i < PART_KINDS; i++) {
        if (fn_1_14F344(parts[i].index) == PART_BODY) {
            found = (u8 *)&parts[i] + offset;
            break;
        }
    }
    return found;
}

void *fn_1_14DD68(CarPart *parts) {
    return find_point(parts, 0x23C);
}
/* fzgx:end fn_1_14DD68 */

/* fzgx:begin fn_1_14DDF4 */
void *fn_1_14DDF4(CarPart *parts) {
    return find_point(parts, 0x228);
}
/* fzgx:end fn_1_14DDF4 */

/* fzgx:begin fn_1_14DE80 */
void fn_1_14DE80(void *arg0, void **arg1, void **arg2, s16 arg3, f32 alpha) {
    fn_1_14DEC8(arg0, arg1, arg2, arg3, 0, alpha);
}
/* fzgx:end fn_1_14DE80 */

/* fzgx:begin fn_1_14DEA4 */
void fn_1_14DEA4(void *arg0, void **arg1, void **arg2, s16 arg3, f32 alpha) {
    fn_1_14DEC8(arg0, arg1, arg2, arg3, 1, alpha);
}
/* fzgx:end fn_1_14DEA4 */

/* fzgx:begin fn_1_14DEC8 */
void fn_1_14DEC8(CarPart *parts, void **cockpit, void **booster, s16 lod, int arg4, f32 alpha) {
    s16 i;
    int same;
    void *value;

    same = alpha == 1.0f;
    if (!same) {
        fn_1_55FF0(alpha);
    }
    for (i = 0; i < PART_KINDS; i++) {
        if (fn_1_14F344(parts[i].index) == PART_BODY) {
            value = *parts[i].unk_344[lod]->unk_8;
            if (value != NULL) {
                fn_80072558();
                fn_1_151C3C(PART_BODY, parts[i].index);
                if (same || arg4 != 0) {
                    fn_1_556B8(value);
                } else {
                    fn_1_55210(value);
                }
                fn_1_151C78();
                *cockpit = fn_1_14DD68(parts);
                *booster = fn_1_14DDF4(parts);
                break;
            }
        }
    }
}
/* fzgx:end fn_1_14DEC8 */

/* fzgx:begin fn_1_14E054 */
void fn_1_14E054(void *arg0, void *arg1, s16 arg2, f32 alpha) {
    fn_1_14E09C(arg0, arg1, arg2, 0, alpha);
}
/* fzgx:end fn_1_14E054 */

/* fzgx:begin fn_1_14E078 */
void fn_1_14E078(void *arg0, void *arg1, s16 arg2, f32 alpha) {
    fn_1_14E09C(arg0, arg1, arg2, 1, alpha);
}
/* fzgx:end fn_1_14E078 */

/* fzgx:begin fn_1_14E09C */
void fn_1_14E09C(CarPart *parts, void *origin, s16 lod, int arg3, f32 alpha) {
    s16 i;
    int same;
    void *value;

    same = alpha == 1.0f;
    if (origin != NULL) {
        if (!same) {
            fn_1_55FF0(alpha);
        }
        for (i = 0; i < PART_KINDS; i++) {
            if (fn_1_14F344(parts[i].index) == PART_COCKPIT) {
                value = *parts[i].unk_344[lod]->unk_8;
                if (value != NULL) {
                    lbl_8006E0A4(origin);
                    fn_80072558();
                    fn_1_151C3C(PART_COCKPIT, parts[i].index);
                    if (same || arg3 != 0) {
                        fn_1_556B8(value);
                    } else {
                        fn_1_55210(value);
                    }
                    fn_1_151C78();
                }
            }
        }
    }
}
/* fzgx:end fn_1_14E09C */

/* fzgx:begin fn_1_14E198 */
void fn_1_14E198(void *arg0, void *arg1, s16 arg2, f32 alpha) {
    fn_1_14E1E0(arg0, arg1, arg2, 0, alpha);
}
/* fzgx:end fn_1_14E198 */

/* fzgx:begin fn_1_14E1BC */
void fn_1_14E1BC(void *arg0, void *arg1, s16 arg2, f32 alpha) {
    fn_1_14E1E0(arg0, arg1, arg2, 1, alpha);
}
/* fzgx:end fn_1_14E1BC */

/* fzgx:begin fn_1_14E1E0 */
void fn_1_14E1E0(CarPart *parts, void *origin, s16 lod, int arg3, f32 alpha) {
    s16 i;
    int same;
    void *value;

    same = alpha == 1.0f;
    if (origin != NULL) {
        if (!same) {
            fn_1_55FF0(alpha);
        }
        for (i = 0; i < PART_KINDS; i++) {
            if (fn_1_14F344(parts[i].index) == PART_BOOSTER) {
                value = *parts[i].unk_344[lod]->unk_8;
                if (value != NULL) {
                    lbl_8006E0A4(origin);
                    fn_80072558();
                    fn_1_151C3C(PART_BOOSTER, parts[i].index);
                    if (same || arg3 != 0) {
                        fn_1_556B8(value);
                    } else {
                        fn_1_55210(value);
                    }
                    fn_1_151C78();
                }
            }
        }
    }
}
/* fzgx:end fn_1_14E1E0 */

/* fzgx:begin fn_1_14E2DC */
void fn_1_14E2DC(CarPart *parts, s16 lod, f32 alpha) {
    void *cockpit = NULL;
    void *booster = NULL;

    fn_1_14DEC8(parts, &cockpit, &booster, lod, 0, alpha);
    lbl_8006DAEC();
    fn_1_14E09C(parts, cockpit, lod, 0, alpha);
    lbl_8006DBE4();
    fn_1_14E1E0(parts, booster, lod, 0, alpha);
    lbl_8006DC20();
}
/* fzgx:end fn_1_14E2DC */

/* fzgx:begin fn_1_14E5E4 */
void fn_1_14E5E4(CarPart *parts, s16 lod, f32 alpha) {
    void *cockpit = NULL;
    void *booster = NULL;

    fn_1_14DEC8(parts, &cockpit, &booster, lod, 1, alpha);
    lbl_8006DAEC();
    fn_1_14E09C(parts, cockpit, lod, 1, alpha);
    lbl_8006DBE4();
    fn_1_14E1E0(parts, booster, lod, 1, alpha);
    lbl_8006DC20();
}
/* fzgx:end fn_1_14E5E4 */

/* fzgx:begin fn_1_14E8A4 */
/* The seven orders of the parts list, and their names. Nothing reads either table; each of the other name tables
 * belongs to a function, so a function of this file probably used them that the link left out. */
void *lbl_1_data_45214[7] = {
    fn_1_14E8A4, fn_1_14E8CC, fn_1_14E8F4, fn_1_14E91C, fn_1_14E944, fn_1_14E96C, fn_1_14E9A8,
};
char *const lbl_1_rodata_9C34[7][6] = {
    NAME("C", "\203\146\203\164\203\110\203\213\203\147\217\207"),
    NAME("P", "\203\174\203\103\203\223\203\147\217\207"),
    NAME("RP", "\203\174\203\103\203\223\203\147\213\164\217\207"),
    NAME("P", "\220\253\224\134\217\207"),
    NAME("RP", "\220\253\224\134\213\164\217\207"),
    NAME("W", "\203\105\203\107\203\103\203\147\217\207"),
    NAME("RW", "\203\105\203\107\203\103\203\147\213\164\217\207"),
};

int fn_1_14E8A4(const PartInfo *a, const PartInfo *b) {
    if (a->kind == b->kind) {
        return a->id - b->id;
    }
    return a->kind - b->kind;
}
/* fzgx:end fn_1_14E8A4 */

/* fzgx:begin fn_1_14E8CC */
int fn_1_14E8CC(const PartInfo *a, const PartInfo *b) {
    if (a->points == b->points) {
        return a->id - b->id;
    }
    return a->points - b->points;
}
/* fzgx:end fn_1_14E8CC */

/* fzgx:begin fn_1_14E8F4 */
int fn_1_14E8F4(const PartInfo *a, const PartInfo *b) {
    if (a->points == b->points) {
        return a->id - b->id;
    }
    return b->points - a->points;
}
/* fzgx:end fn_1_14E8F4 */

/* fzgx:begin fn_1_14E91C */
int fn_1_14E91C(const PartInfo *a, const PartInfo *b) {
    if (a->performance == b->performance) {
        return a->id - b->id;
    }
    return a->performance - b->performance;
}
/* fzgx:end fn_1_14E91C */

/* fzgx:begin fn_1_14E944 */
int fn_1_14E944(const PartInfo *a, const PartInfo *b) {
    if (a->performance == b->performance) {
        return a->id - b->id;
    }
    return b->performance - a->performance;
}
/* fzgx:end fn_1_14E944 */

/* fzgx:begin fn_1_14E96C */
s32 fn_1_14E96C(const PartInfo *a, const PartInfo *b) {
    if (a->weight == b->weight) {
        return a->id - b->id;
    }
    return a->weight - b->weight;
}
/* fzgx:end fn_1_14E96C */

/* fzgx:begin fn_1_14E9A8 */
s32 fn_1_14E9A8(const PartInfo *a, const PartInfo *b) {
    if (a->weight == b->weight) {
        return a->id - b->id;
    }
    return b->weight - a->weight;
}
/* fzgx:end fn_1_14E9A8 */

/* fzgx:begin fn_1_14E9E4 */
void fn_1_14E9E4(s16 part, PartInfo *out) {
    PartInfo info[75] = {
        { 0, 0, 0.0f, 7, 8, 0x80000000 }, { 1, 0, 0.0f, 9, 15, 0x10000000 }, { 2, 0, 0.0f, 3, 8, 0x80000000 },  /* fzgx-allow: A1 flag words, not addresses */
        { 3, 0, 0.0f, 1, 8, 0x80000000 }, { 4, 0, 0.0f, 9, 8, 0x80000000 }, { 5, 0, 0.0f, 3, 8, 0x80000000 },  /* fzgx-allow: A1 flag words, not addresses */
        { 6, 0, 0.0f, 3, 4, 0x00000000 }, { 7, 0, 0.0f, 5, 8, 0x80000000 }, { 8, 0, 0.0f, 5, 15, 0x10000000 },  /* fzgx-allow: A1 flag words, not addresses */
        { 9, 0, 0.0f, 7, 99, 0x60000000 }, { 10, 0, 0.0f, 7, 8, 0x80000000 }, { 11, 0, 0.0f, 3, 15, 0x90000000 },  /* fzgx-allow: A1 flag words, not addresses */
        { 12, 0, 0.0f, 1, 5, 0x00000000 }, { 13, 0, 0.0f, 1, 5, 0x20000000 }, { 14, 0, 0.0f, 3, 3, 0x20000000 },
        { 15, 0, 0.0f, 1, 8, 0x80000000 }, { 16, 0, 0.0f, 5, 8, 0x80000000 }, { 17, 0, 0.0f, 7, 15, 0x10000000 },  /* fzgx-allow: A1 flag words, not addresses */
        { 18, 0, 0.0f, 5, 5, 0x00000000 }, { 19, 0, 0.0f, 5, 4, 0x20000000 }, { 20, 0, 0.0f, 5, 4, 0x20000000 },
        { 21, 0, 0.0f, 5, 8, 0x80000000 }, { 22, 0, 0.0f, 3, 15, 0x90000000 }, { 23, 0, 0.0f, 9, 10, 0x00000000 },  /* fzgx-allow: A1 flag words, not addresses */
        { 24, 0, 0.0f, 7, 7, 0x00000000 }, { 25, 1, 0.0f, 7, 8, 0x80000000 }, { 26, 1, 0.0f, 7, 15, 0x10000000 },  /* fzgx-allow: A1 flag words, not addresses */
        { 27, 1, 0.0f, 1, 8, 0x80000000 }, { 28, 1, 0.0f, 5, 4, 0x00000000 }, { 29, 1, 0.0f, 5, 8, 0x80000000 },  /* fzgx-allow: A1 flag words, not addresses */
        { 30, 1, 0.0f, 3, 8, 0x80000000 }, { 31, 1, 0.0f, 9, 8, 0x80000000 }, { 32, 1, 0.0f, 9, 3, 0x20000000 },  /* fzgx-allow: A1 flag words, not addresses */
        { 33, 1, 0.0f, 3, 8, 0x80000000 }, { 34, 1, 0.0f, 7, 99, 0x60000000 }, { 35, 1, 0.0f, 9, 8, 0x80000000 },  /* fzgx-allow: A1 flag words, not addresses */
        { 36, 1, 0.0f, 1, 10, 0x00000000 }, { 37, 1, 0.0f, 5, 4, 0x20000000 }, { 38, 1, 0.0f, 3, 15, 0x10000000 },
        { 39, 1, 0.0f, 3, 5, 0x00000000 }, { 40, 1, 0.0f, 7, 8, 0x80000000 }, { 41, 1, 0.0f, 9, 5, 0x00000000 },  /* fzgx-allow: A1 flag words, not addresses */
        { 42, 1, 0.0f, 5, 8, 0x80000000 }, { 43, 1, 0.0f, 5, 8, 0x80000000 }, { 44, 1, 0.0f, 1, 15, 0x10000000 },  /* fzgx-allow: A1 flag words, not addresses */
        { 45, 1, 0.0f, 7, 4, 0x20000000 }, { 46, 1, 0.0f, 1, 15, 0x90000000 }, { 47, 1, 0.0f, 5, 7, 0x00000000 },
        { 48, 1, 0.0f, 5, 15, 0x90000000 }, { 49, 1, 0.0f, 3, 5, 0x20000000 }, { 50, 2, 0.0f, 9, 8, 0x80000009 },  /* fzgx-allow: A1 flag words, not addresses */
        { 51, 2, 0.0f, 5, 8, 0x8000001A }, { 52, 2, 0.0f, 5, 15, 0x10000002 }, { 53, 2, 0.0f, 9, 99, 0x60000001 },  /* fzgx-allow: A1 flag words, not addresses */
        { 54, 2, 0.0f, 7, 4, 0x00000018 }, { 55, 2, 0.0f, 5, 8, 0x8000000A }, { 56, 2, 0.0f, 1, 8, 0x80000002 },  /* fzgx-allow: A1 flag words, not addresses */
        { 57, 2, 0.0f, 7, 15, 0x90000003 }, { 58, 2, 0.0f, 3, 5, 0x0000000A }, { 59, 2, 0.0f, 3, 8, 0x8000000B },  /* fzgx-allow: A1 flag words, not addresses */
        { 60, 2, 0.0f, 1, 10, 0x0000001B }, { 61, 2, 0.0f, 5, 5, 0x20000010 }, { 62, 2, 0.0f, 3, 15, 0x90000002 },
        { 63, 2, 0.0f, 3, 8, 0x80000013 }, { 64, 2, 0.0f, 5, 4, 0x2000001A }, { 65, 2, 0.0f, 3, 5, 0x0000000B },  /* fzgx-allow: A1 flag words, not addresses */
        { 66, 2, 0.0f, 7, 8, 0x80000019 }, { 67, 2, 0.0f, 7, 3, 0x20000000 }, { 68, 2, 0.0f, 3, 8, 0x8000001B },  /* fzgx-allow: A1 flag words, not addresses */
        { 69, 2, 0.0f, 5, 4, 0x20000011 }, { 70, 2, 0.0f, 1, 15, 0x10000012 }, { 71, 2, 0.0f, 7, 8, 0x80000008 },  /* fzgx-allow: A1 flag words, not addresses */
        { 72, 2, 0.0f, 5, 8, 0x80000012 }, { 73, 2, 0.0f, 7, 15, 0x10000003 }, { 74, 2, 0.0f, 1, 7, 0x00000003 },  /* fzgx-allow: A1 flag words, not addresses */
    };

    info[part].weight = fn_1_14F608(part)->weight;
    fn_80008BA8(out, &info[part], sizeof(PartInfo));
}
/* fzgx:end fn_1_14E9E4 */

/* fzgx:begin fn_1_14EA74 */
char *fn_1_14EA74(s16 part, char *out, s16 language) {
    char first[0x40];
    char second[0x40];
    char *names[75][6] = PART_NAMES;

    if ((s16)fn_1_14FE48(names[part][language], " ") < 2) {
        sprintf(out, "%s", fn_1_14FDAC(names[part][language], " ", 0, first));
    } else {
        if (fn_1_14F344(part) == PART_BODY) {
            fn_1_14FDAC(names[part][language], " ", 0, first);
            fn_1_14FDAC(names[part][language], " ", 1, second);
            if ((u8)second[0] == '-') {
                sprintf(out, "%s%s", first, second);
            } else {
                sprintf(out, "%s %s", first, second);
            }
        }
        sprintf(out, "%s %s", fn_1_14FDAC(names[part][language], " ", 0, first),
                fn_1_14FDAC(names[part][language], " ", 1, second));
    }
    return out;
}
/* fzgx:end fn_1_14EA74 */

/* fzgx:begin fn_1_14EBF8 */
char *fn_1_14EBF8(s16 part, char *out, s16 language) {
    char *names[75][6] = PART_NAMES;
    char first[0x40];
    char second[0x40];

    if ((s16)fn_1_14FE48(names[part][language], " ") < 2) {
        sprintf(out, "%s", fn_1_14FDAC(names[part][language], " ", 0, first));
    } else {
        sprintf(out, "%s %s", fn_1_14FDAC(names[part][language], " ", 2, first),
                fn_1_14FDAC(names[part][language], " ", 3, second));
    }
    return out;
}
/* fzgx:end fn_1_14EBF8 */

/* fzgx:begin fn_1_14ED00 */
char *fn_1_14ED00(s16 part, char *out, s16 language) {
    char buffer[0x40];
    char *names[75][6] = PART_NAMES;

    if ((s16)fn_1_14FE48(names[part][language], " ") < 2) {
        sprintf(out, "%s", fn_1_14FDAC(names[part][language], " ", 0, buffer));
    } else {
        sprintf(out, "%s", fn_1_14FDAC(names[part][language], " ", 2, buffer));
    }
    return out;
}
/* fzgx:end fn_1_14ED00 */

/* fzgx:begin fn_1_14EE00 */
#define GRADE(text) { text, text, text, text, text, text }
#define GRADE_NAMES { \
    GRADE("A+"),                                                                                                \
    GRADE("A"),                                                                                                 \
    GRADE("B+"),                                                                                                \
    GRADE("B"),                                                                                                 \
    GRADE("C+"),                                                                                                \
    GRADE("C"),                                                                                                 \
    GRADE("D+"),                                                                                                \
    GRADE("D"),                                                                                                 \
    GRADE("E+"),                                                                                                \
    GRADE("E"),                                                                                                 \
}
char *const lbl_1_rodata_B6A4[10][6] = GRADE_NAMES; /* Unknown retail object: nothing reads this copy. */

char *fn_1_14EE00(s16 grade, char *out, s16 language) {
    char *names[10][6] = GRADE_NAMES;

    switch (grade) {
    case 0:
        grade = 1;
        break;
    case 2:
        grade = 3;
        break;
    case 4:
        grade = 5;
        break;
    case 6:
        grade = 7;
        break;
    case 8:
        grade = 9;
        break;
    default:
        break;
    }
    strcpy(out, names[grade][language]);
    return out;
}
/* fzgx:end fn_1_14EE00 */

/* fzgx:begin fn_1_14EEC4 */
char *fn_1_14EEC4(s16 kind, char *out, s16 language) {
    char *names[PART_KINDS][6] = {
#if VERSION == VERSION_PAL
        { "Body", "Panzerung", "Carrosserie", "Armaz\363n", "Scocca", "\203\173\203\146\203\102" },
        { "CockPit", "Cockpit", "Cockpit", "Cabina", "Abitacolo", "\203\122\203\142\203\116\203\163\203\142\203\147" },
        { "Boost", "Turbo", "Boost", "Turbo", "Turbo", "\203\165\201\133\203\130\203\147" },
#else
        NAME("Body", "\203\173\203\146\203\102"),
        NAME("CockPit", "\203\122\203\142\203\116\203\163\203\142\203\147"),
        NAME("Boost", "\203\165\201\133\203\130\203\147"),
#endif
    };

    strcpy(out, names[kind][language]);
    return out;
}
/* fzgx:end fn_1_14EEC4 */

/* fzgx:begin fn_1_14EF40 */
s16 fn_1_14EF40(s16 body, s16 cockpit, s16 booster) {
    PartInfo info;
    s16 total;

    fn_1_14E9E4(body, &info);
    total = info.weight;
    fn_1_14E9E4(cockpit, &info);
    total += info.weight;
    fn_1_14E9E4(booster, &info);
    total += info.weight;
    return total;
}
/* fzgx:end fn_1_14EF40 */

/* fzgx:begin fn_1_14F014 */
// fn_1_14F014: returns a constant.
int fn_1_14F014(void) {
    return 75;
}
/* fzgx:end fn_1_14F014 */

/* fzgx:begin fn_1_14F01C */
// Count the parts of one kind.
s16 fn_1_14F01C(s16 kind) {
    PartInfo info[75] = PART_INFO;
    s16 count;
    s16 i;

    for (i = 0, count = 0; i < 75; i++) {
        if (info[i].kind == kind) {
            count++;
        }
    }
    return count;
}
/* fzgx:end fn_1_14F01C */

/* fzgx:begin fn_1_14F090 */
// Find the part number of the index-th part of one kind.
s16 fn_1_14F090(s16 kind, s16 index) {
    PartInfo info[75] = PART_INFO;
    s16 i;
    s16 count;

    for (i = 0, count = 0; i < 75; i++) {
        if (info[i].kind == kind) {
            if (count == index) {
                return i;
            }
            count++;
        }
    }
    return -1;
}
/* fzgx:end fn_1_14F090 */

/* fzgx:begin fn_1_14F118 */
const PartInfo lbl_1_rodata_C238[75] = PART_INFO; /* Unknown retail object: nothing reads this copy. */

// Returns the index of the first table entry matching the requested value.
s16 fn_1_14F118(s16 value, s16 table) {
    s16 index;

    for (index = 0; index < fn_1_14F01C(table); index++) {
        if (fn_1_14F090(table, index) == value) {
            return index;
        }
    }
    return -1;
}
/* fzgx:end fn_1_14F118 */

/* fzgx:begin fn_1_14F19C */
// Returns the ordinal among enabled entries for the requested value, or -1 if absent.
s16 fn_1_14F19C(s16 wanted, s16 kind, u32 mask) {
    s16 i;
    s16 count;
    s16 part;

    for (i = 0, count = 0; i < fn_1_14F01C(kind); i++) {
        part = fn_1_14F090(kind, i);
        if (mask & fn_1_14D6D8(part)) {
            if (part == wanted) {
                return count;
            }
            count++;
        }
    }
    return -1;
}
/* fzgx:end fn_1_14F19C */

/* fzgx:begin fn_1_14F270 */
s16 fn_1_14F270(s16 wanted, s16 kind, u32 mask) {
    s16 i;
    s16 count;
    s16 part;

    for (i = 0, count = 0; i < fn_1_14F01C(kind); i++) {
        part = fn_1_14F090(kind, i);
        if (mask & fn_1_14D6D8(part)) {
            if (count == wanted) {
                return part;
            }
            count++;
        }
    }
    return -1;
}
/* fzgx:end fn_1_14F270 */

/* fzgx:begin fn_1_14F344 */
s16 fn_1_14F344(s16 part) {
    PartInfo info[75] = PART_INFO;

    return info[part].kind;
}
/* fzgx:end fn_1_14F344 */

/* fzgx:begin fn_1_14F38C */
typedef struct {
    u8 unk0[2];
    s16 unk2;
    u8 unk4[8];
    u32 flags;
    s16 parts[PART_KINDS];
} fn_1_14F38C_StaticDisp;

void fn_1_14F38C(fn_1_14F38C_StaticDisp *disp, u8 *table) {
    s16 i;

    if (disp->unk2 > 0x28) {
        for (i = 0; i < PART_KINDS; i++) {
            disp->parts[i] = table[0x81a4 + i * 8];
            if (fn_1_14F118(disp->parts[i], i) == -1) {
                disp->parts[i] = fn_1_14F090(i, 0);
            }
        }
        disp->flags |= 0x04000000;
    }
}
/* fzgx:end fn_1_14F38C */

/* fzgx:begin fn_1_14F46C */
void fn_1_14F46C(PartSelection *selection) {
    char *names[75] = PART_FILES;
    s16 i;
    s16 k;
    s16 j;
    s16 part;
    u8 c;
    char gma[0x20];
    char tpl[0x20];
    char fmi[0x20];

    for (i = 0; i < PART_KINDS; i++) {
        part = selection->indices[i];
        for (j = 0; j < strlen(names[part]); j++) {
            c = names[part][j];
            names[part][j] = to_lower(c);
        }
        sprintf(tpl, "parts_%s.tpl", names[part]);
        fn_1_465D0(tpl, 1);
        for (k = 0; k < 4; k++) {
            if (selection->lod_mask & (1 << k)) {
                if (k == 0) {
                    sprintf(gma, "parts_%s.gma", names[part]);
                } else {
                    sprintf(gma, "parts_%s_0%d.gma", names[part], k + 1);
                }
                fn_1_465D0(gma, 1);
            }
        }
        sprintf(fmi, "parts_%s.fmi", names[part]);
        fn_1_465D0(fmi, 1);
    }
}
/* fzgx:end fn_1_14F46C */

/* fzgx:begin fn_1_14F608 */
PartParams *fn_1_14F608(s16 part) {
    PartParams *base;
    s16 kind = fn_1_14F344(part);

    switch (kind) {
    case PART_BODY:
        base = (PartParams *)0x23801F04; /* fzgx-allow: A2 table base literal matches retail */
        break;
    case PART_COCKPIT:
        base = (PartParams *)0x23803098; /* fzgx-allow: A2 table base literal matches retail */
        break;
    case PART_BOOSTER:
        base = (PartParams *)0x2380422C; /* fzgx-allow: A2 table base literal matches retail */
        break;
    default:
        base = (PartParams *)0x23801F04; /* fzgx-allow: A2 table base literal matches retail */
        break;
    }
    return &base[fn_1_14F118(part, kind)];
}
/* fzgx:end fn_1_14F608 */

/* fzgx:begin fn_1_14F6F8 */
// Blends three static display entries into one output record.
PartParams *fn_1_14F6F8(s16 body, s16 cockpit, s16 booster, PartParams *out) {
    PartParams *x = fn_1_14F608(body);
    PartParams *y = fn_1_14F608(cockpit);
    PartParams *z = fn_1_14F608(booster);
    f32 blend;
    f32 rate;
    s32 i;

    rate = x->name[3] - y->name[3];
    rate /= 8.0f;

    out->name = (u8 *)"Customize";
    out->weight = x->weight + y->weight + z->weight;
    blend = out->weight;
    blend -= 1200.0f;
    if (blend > 0.0f) {
        blend *= 0.00022222222469281405f;
    } else {
        blend *= 0.0002142857265425846f;
    }
    blend += 1.0f;
    out->unk_8 = x->unk_8 + y->unk_8 + z->unk_8;
    out->unk_C = x->unk_C + y->unk_C + z->unk_C;
    out->unk_1C = x->unk_1C + y->unk_1C + z->unk_1C;
    out->unk_18 = x->unk_18 + y->unk_18 + z->unk_18;
    out->unk_18 += 0.3f * out->unk_18 * rate;
    out->unk_20 = x->unk_20 + y->unk_20 + z->unk_20;
    out->unk_20 -= 0.3f * out->unk_20 * rate;
    out->unk_24 = x->unk_24 + y->unk_24 + z->unk_24;
    out->unk_28 = x->unk_28 + y->unk_28 + z->unk_28;
    out->unk_2C = x->unk_2C + y->unk_2C + z->unk_2C;
    out->unk_30 = x->unk_30 + y->unk_30 + z->unk_30;
    out->unk_34 = (x->unk_34 + y->unk_34 + z->unk_34) * blend;
    out->unk_38 = x->unk_38 + y->unk_38 + z->unk_38;
    out->unk_3C = x->unk_3C + y->unk_3C + z->unk_3C;
    out->unk_40 = x->unk_40 + y->unk_40 + z->unk_40;
    out->unk_44 = x->unk_44 * y->unk_44;
    out->unk_48 = x->unk_48 + y->unk_48 + z->unk_48;
    out->unk_10 = x->unk_10 + x->unk_10 * rate;
    out->unk_14 = x->unk_14 + x->unk_14 * rate;
    out->unk_4C = y->unk_4C;
    out->unk_50 = y->unk_50;
    out->unk_49 = x->unk_49 | y->unk_49 | z->unk_49;
    for (i = 0; i < 4; i++) {
        out->unk_54[i] = x->unk_54[i];
        out->unk_84[i] = x->unk_84[i];
    }
    return out;
}
/* fzgx:end fn_1_14F6F8 */

/* fzgx:begin fn_1_14FC80 */
void fn_1_14FC80(s16 index, PartParams *out) {
    u8 *data = (u8 *)fn_1_36AD0(index, (u32)out) + index * 0x81C0;

    fn_1_14F6F8(data[0x81A4], data[0x81AC], data[0x81B4], out);
}
/* fzgx:end fn_1_14FC80 */

/* fzgx:begin fn_1_14FCE4 */
/* Fill in the part codes of the named machines. */
void fn_1_14FCE4(u32 *out, s16 count) {
    u32 codes[77] = {
        0x0434, 0x05C9, 0x06AC, 0x08C5, 0x0AED, 0x0C4A, 0x0CD2, 0x0DE4, 0x0F15, 0x10A1, 0x11F6, 0x1500, 0x18C9,
        0x1900, 0x1963, 0x1C01, 0x1C23, 0x1CA0, 0x1E75, 0x2277, 0x2544, 0x258B, 0x2611, 0x26C5, 0x2890, 0x28A0,
        0x28CC, 0x2975, 0x2A35, 0x2A90, 0x2EA7, 0x2EF4, 0x306B, 0x30D1, 0x3122, 0x3131, 0x31A3, 0x3271, 0x32F7,
        0x34EA, 0x3509, 0x35C8, 0x3652, 0x3868, 0x38B0, 0x396B, 0x3CD2, 0x3D43, 0x3EAD, 0x3EB0, 0x3F03, 0x4001,
        0x418D, 0x426D, 0x4423, 0x45A2, 0x46B7, 0x4824, 0x4846, 0x48EE, 0x492F, 0x4C25, 0x4D10, 0x4E88, 0x504A,
        0x5090, 0x5246, 0x5317, 0x54D2, 0x554E, 0x59A7, 0x5AEC, 0x5D60, 0x5D8F, 0x5E71, 0x6255, 0x62D8,
    };

    fn_1_14FD7C(codes, 77);
    fn_80008BA8(out, codes, count << 2);
}
/* fzgx:end fn_1_14FCE4 */

/* fzgx:begin fn_1_14FD6C */
s32 fn_1_14FD6C(s32 *a, s32 *b) {
    return *a - *b;
}
/* fzgx:end fn_1_14FD6C */

/* fzgx:begin fn_1_14FD7C */
void fn_1_14FD7C(u32 *codes, u32 count) {
    s16 n = count;
    void *compare = fn_1_14FD6C;

    qsort(codes, n, 4, compare);
}
/* fzgx:end fn_1_14FD7C */

/* fzgx:begin fn_1_14FDAC */
/* The index-th word of a text, or all of it if it has fewer. */
char *fn_1_14FDAC(char *text, char *delimiters, s16 index, char *out) {
    char copy[0x40];
    char *cursor;
    s16 i;
    char *word;

    strcpy(copy, text);
    cursor = copy;
    for (i = 0; (word = strtok(cursor, delimiters)) != NULL; i++) {
        if (i == index) {
            strcpy(out, word);
            return out;
        }
        cursor = NULL;
    }
    strcpy(out, text);
    return out;
}
/* fzgx:end fn_1_14FDAC */

/* fzgx:begin fn_1_14FE48 */
/* The number of words in a text. */
s32 fn_1_14FE48(char *text, char *delimiters) {
    char copy[0x40];
    char *cursor;
    s32 count;

    strcpy(copy, text);
    cursor = copy;
    for (count = 0; strtok(cursor, delimiters) != NULL; count++) {
        cursor = NULL;
    }
    return count;
}
/* fzgx:end fn_1_14FE48 */

/* fzgx:begin fn_1_14FEAC */
/* The name of a machine made of three parts. */
char *fn_1_14FEAC(s16 body, s16 cockpit, s16 booster, char *out, s16 language) {
    NameCache *cache;
    s16 i;
    s16 k;
    char *w0;
    char *w1;
    char *w2;
    u32 code;
    u32 flags;
    char *grade;
    char *second;
    char *first;
    s32 *found;
    s16 index;
    char word2[2][0x20];
    char word1[2][0x20];
    char word0[2][0x20];
    char name2[0x40];
    char name1[0x40];
    char name0[0x40];
    s32 key;
    s32 next;

    code = (body << 10) | ((cockpit - 25) << 5) | (booster - 50);
    key = (s16)code;
    found = bsearch(&key, lbl_1_bss_8E6B0, 77, 4, fn_1_14FD6C);
    if (found == NULL) {
        index = -1;
    } else {
        index = ((s32)found - (s32)lbl_1_bss_8E6B0) / 4;
    }
    if (index != -1) {
        strcpy(out, lbl_1_data_44818[index][language]);
    } else {
        cache = &lbl_1_bss_8E7E4;
        for (i = 0; i < 20; i++) {
            if (cache->entries[i].code == code && language == cache->entries[i].language) {
                strcpy(out, cache->entries[i].name);
                return out;
            }
        }
        grade = NULL;
        flags = fn_1_14D6D8(booster);
        if (flags & 8) {
            fn_1_14EBF8(body, name0, language);
        } else {
            fn_1_14EA74(body, name0, language);
        }
        if (flags & 4) {
            fn_1_14EBF8(booster, name2, language);
        } else {
            fn_1_14EA74(booster, name2, language);
        }
        if (flags & 0x10) {
            fn_1_14EBF8(cockpit, name1, language);
        } else {
            fn_1_14EA74(cockpit, name1, language);
        }
        w0 = word0[0];
        w1 = word1[0];
        w2 = word2[0];
        for (k = 0; k < 2; k++) {
            fn_1_14FDAC(name0, " ", k, w0);
            fn_1_14FDAC(name1, " ", k, w1);
            fn_1_14FDAC(name2, " ", k, w2);
            w0 += 0x20;
            w1 += 0x20;
            w2 += 0x20;
        }
        first = word0[0];
        second = word1[1];
        if (flags & 1) {
            first = word1[0];
            second = word0[1];
        }
        if (flags & 2) {
            grade = fn_1_14ED00(booster, name2, language);
        }
        sprintf(out, "%s %s%s", first, second, grade);
        strcpy(cache->entries[cache->next].name, out);
        cache->entries[cache->next].code = code;
        cache->entries[cache->next].language = language;
        next = cache->next + 1;
        cache->next = (next > 19) ? 0 : ((next < 0) ? 19 : next);
    }
    return out;
}
/* fzgx:end fn_1_14FEAC */

/* fzgx:begin fn_1_1502BC */
typedef struct {
    void *model;
    void *texture;
} PartEmblem;

typedef PartEmblem PartEmblems[PART_KINDS][6];

/* REVIEW NOTE: inferred helpers, this one and free_emblems. Each call site passes one part's row and the code of the
 * row has registers and a name table of its own. */
static void load_emblems(PartEmblem *emblems, s16 part, s16 mask) {
    s16 i;
    s16 j;
    char *names[75] = PART_FILES;
    char buffer[0x40];
    u8 c;

    for (i = 0; i < strlen(names[part]); i++) {
        c = names[part][i];
        names[part][i] = to_lower(c);
    }
    for (j = 0; j < 3; j++) {
        if ((mask & (1 << j)) != 0 && emblems[j].model == NULL) {
            if (j != 0) {
                sprintf(buffer, "parts_%s_0%demb.gma", names[part], j + 1);
            } else {
                sprintf(buffer, "parts_%s_emb.gma", names[part]);
            }
            emblems[j].texture = NULL;
            emblems[j].model = fn_1_12ADA0(buffer, emblems[j].texture);
            fn_1_8019C(emblems[j].model);
        }
    }
}

PartEmblem (*fn_1_1502BC(PartEmblem (*emblems)[6], s16 *parts, s16 mask))[6] {
    s16 i;

    fn_1_12AB38("vehicle_parts/");
    for (i = 0; i < 3; i++) {
        load_emblems(emblems[i], parts[i], mask);
    }
    fn_1_12AB38("..");
    return emblems;
}
/* fzgx:end fn_1_1502BC */

/* fzgx:begin fn_1_150464 */
static inline void free_emblems(PartEmblem *emblems) {
    s16 i;

    for (i = 0; i < 3; i++) {
        if (emblems[i].model != NULL) {
            fn_800711A8(emblems[i].model);
            emblems[i].model = NULL;
        }
        if (emblems[i].texture != NULL) {
            fn_80071718(emblems[i].texture);
            emblems[i].texture = NULL;
        }
    }
}

void fn_1_150464(PartEmblem (*emblems)[6]) {
    s16 i;

    for (i = 0; i < 3; i++) {
        free_emblems(emblems[i]);
    }
}

/* Unknown retail objects: the formats of a printout of part numbers that nothing calls. */
char lbl_1_data_46388[] = "P[%d]: %s , %s , %s\n";
char lbl_1_data_463A0[] = "P[%d] Invalid ...\n";
char lbl_1_data_463B4[] = "%3d ";
char lbl_1_data_463BC[] = "%3d\n";
/* fzgx:end fn_1_150464 */
