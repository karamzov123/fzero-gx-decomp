#include "types.h"
#include "dol/adx_fs.h"

extern void ADXF_CloseAll(void);
extern void *memset(void *, int, u32);

/* GC/1.3.2 under -inline deferred lays these out in reverse definition order: the reference count
 * first, the handle table last. */
ADXFFile lbl_80186B68[16];
u32 lbl_80186768[256];
s32 lbl_80186764;
ADXFCommandRecord lbl_80186664[16];
u16 lbl_80186644[16];
s32 lbl_80186640;
s32 lbl_8018663C;
s32 lbl_80186638;
s32 lbl_80186634;
s32 lbl_80186630;

/* CRI build stamp: volatile keeps the pointer and its string in the image (ADXF_Init reads it). */
const char *const volatile lbl_80091250 = "\nADXF/GC Ver.7.07 Build:May  9 2003 17:10:05\n";

void ADXF_Init(void) {
    lbl_80091250;
    if (lbl_80186630 == 0) {
        memset(lbl_80186B68, 0, sizeof(lbl_80186B68));
        memset(lbl_80186768, 0, sizeof(lbl_80186768));
        memset(lbl_80186664, 0xff, sizeof(lbl_80186664));
        memset(lbl_80186644, 0, sizeof(lbl_80186644));
        lbl_80186640 = 0;
        lbl_80186764 = 0;
        lbl_8018663C = 0;
        lbl_80186638 = 0;
        lbl_80186634 = -1;
    }
    lbl_80186630++;
}

void ADXF_Finish(void) {
    if (--lbl_80186630 == 0) {
        ADXF_CloseAll();
        lbl_80186634 = -1;
        lbl_80186638 = 0;
        lbl_8018663C = 0;
        lbl_80186764 = 0;
        lbl_80186640 = 0;
        memset(lbl_80186644, 0, sizeof(lbl_80186644));
        memset(lbl_80186664, 0xff, sizeof(lbl_80186664));
        memset(lbl_80186768, 0, sizeof(lbl_80186768));
        memset(lbl_80186B68, 0, sizeof(lbl_80186B68));
    }
}
