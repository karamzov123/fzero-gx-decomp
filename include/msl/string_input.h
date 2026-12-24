#ifndef MSL_STRING_INPUT_H
#define MSL_STRING_INPUT_H


/* Where the scanf family reads from when the input is a string. */
typedef struct __InStrCtrl {
    char *NextChar;
    int NullCharDetected;
} __InStrCtrl;

#endif
