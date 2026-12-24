#ifndef MSL_DOUBLE_WORDS_H
#define MSL_DOUBLE_WORDS_H

/* The two words of a double, as MSL's math code addresses them: the high word comes first on the GameCube and
 * second on a little-endian machine. */
#if defined(__MWERKS__) || __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#define DOUBLE_HI_INDEX 0
#define DOUBLE_LO_INDEX 1
#define DOUBLE_HI(type, x) (*(type *)&(x))
#define DOUBLE_LO(type, x) (*(1 + (type *)&(x)))
#define DOUBLE_WORDS(hi_type, lo_type) struct { hi_type hi; lo_type lo; }
#else
#define DOUBLE_HI_INDEX 1
#define DOUBLE_LO_INDEX 0
#define DOUBLE_HI(type, x) (*(1 + (type *)&(x)))
#define DOUBLE_LO(type, x) (*(type *)&(x))
#define DOUBLE_WORDS(hi_type, lo_type) struct { lo_type lo; hi_type hi; }
#endif

#endif
