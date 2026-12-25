#ifndef DOLPHIN_OS_OSFONT_H
#define DOLPHIN_OS_OSFONT_H

#include "types.h"

/* The header of the console's built-in font. */
typedef struct OSFontHeader {
    u16 fontType;
    u16 firstChar;
    u16 lastChar;
    u16 invalChar;
    u16 ascent;
    u16 descent;
    u16 width;
    u16 leading;
    u16 cellWidth;
    u16 cellHeight;
    u32 sheetSize;
    u16 sheetFormat;
    u16 sheetColumn;
    u16 sheetRow;
    u16 sheetWidth;
    u16 sheetHeight;
    u16 widthTable;
    u32 sheetImage;
    u32 sheetFullSize;
    u8 code0_intensity;
    u8 code1_intensity;
    u8 code2_intensity;
    u8 code3_intensity;
} OSFontHeader;

/* dol/os/OSFont.c */
u32 OSLoadFont(OSFontHeader *fontData, void *temp);

#endif
