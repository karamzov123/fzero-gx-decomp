#include "types.h"
#include "rel/main_rel/globals.h"

typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 pad_3;
    s16 unk_4;
    s16 unk_6;
    s16 unk_8;
    u8 pad_A[2];
    char *name;
} PrintEntry;

typedef struct {
    u8 pad_0[4];
    u8 unk_4;
    u8 unk_5;
    u8 pad_6[0x32];
} FontEntry;

extern FontEntry lbl_1_data_1AEA8[];
extern void fn_1_49410(void);
extern void fn_1_494DC(s16);
extern void fn_1_49514(u32 *);
extern void fn_1_49680(f32, f32);
extern void fn_1_49714(f32, f32, f32);
extern void fn_1_4A0D8(const char *);
extern void fn_1_52088(void);
extern void fn_1_520A0(void);
extern void fn_1_520CC(void);
extern void OSReport(const char *, ...);
extern char *strcpy(char *, const char *);
extern size_t strlen(const char *);
extern char *strchr(const char *, int);
extern char *strrchr(const char *, int);
extern void fn_1_A93C4(u32 arg0);

/* .data 0x35990..0x359D8 (string literals from fn_1_A948C follow at 0x359A0..0x359D8) */
u32 lbl_1_data_35990[3] = { 3, 3, 0 };
s32 lbl_1_data_3599C = 1;

/* .bss 0x6F648..0x71670 (emitted in natural first-access order) */
PrintEntry lbl_1_bss_6F648;
char print_str_buf[0x1000];
PrintEntry lbl_1_bss_70658[0x100];
s32 lbl_1_bss_71658;
s32 print_all_str_warned;
s32 print_ps_comm_warned;
s32 print_bss_pad[3];

void fn_1_A8FA0(void) {
    s32 dup[0x100];
    s32 i;
    s32 n;
    size_t len;
    char *name;
    s32 j;

    lbl_1_bss_6F648.name = print_str_buf;
    n = 0;
    for (i = 0; i < lbl_1_bss_71658; i++) {
        if (lbl_1_bss_70658[i].unk_2 & 1) {
            name = lbl_1_bss_70658[i].name;
            len = strlen(name);
            if (i != 0) {
                lbl_1_bss_70658[n] = lbl_1_bss_70658[i];
                strcpy(lbl_1_bss_6F648.name, name);
            }
            lbl_1_bss_70658[n].name = lbl_1_bss_6F648.name;
            n++;
            lbl_1_bss_6F648.name += len + 1;
        }
    }
    lbl_1_bss_71658 = n;

    for (i = n - 1; i >= 0; i--) {
        dup[i] = 0;
    }

    for (i = n - 1; i >= 1; i--) {
        if (dup[i] == 0) {
            for (j = i - 1; j >= 0; j--) {
                if (lbl_1_bss_70658[i].unk_4 == lbl_1_bss_70658[j].unk_4 &&
                    lbl_1_bss_70658[i].unk_6 == lbl_1_bss_70658[j].unk_6 &&
                    lbl_1_bss_70658[i].unk_2 == lbl_1_bss_70658[j].unk_2 &&
                    lbl_1_bss_70658[i].unk_0 == lbl_1_bss_70658[j].unk_0) {
                    dup[j] = 1;
                }
            }
        }
    }

    lbl_1_bss_6F648.name = print_str_buf;
    n = 0;
    for (i = 0; i < lbl_1_bss_71658; i++) {
        if (dup[i] == 0) {
            len = strlen(lbl_1_bss_70658[i].name);
            name = lbl_1_bss_70658[i].name;
            if (i != 0) {
                lbl_1_bss_70658[n] = lbl_1_bss_70658[i];
                strcpy(lbl_1_bss_6F648.name, name);
            }
            lbl_1_bss_70658[n].name = lbl_1_bss_6F648.name;
            n++;
            lbl_1_bss_6F648.name += len + 1;
        }
    }
    lbl_1_bss_71658 = n;
}

void fn_1_A9250(int arg) {
    int i;

    fn_1_49410();
    fn_1_494DC((((u32 *)&lbl_1_data_35990))[(u8)arg]);
    fn_1_520A0();
    fn_1_52088();

    for (i = 0; i < (int)lbl_1_bss_71658; i++) {
        if ((u8)arg == lbl_1_bss_70658[i].unk_0) {
            if (((lbl_1_bss_70658[i].unk_2 >> 1) & 1) != 0) {
                fn_1_49714(
                    (lbl_1_bss_70658[i].unk_4 + lbl_1_bss_70658[i].unk_8),
                    lbl_1_bss_70658[i].unk_6,
                    lbl_1_bss_70658[i].unk_4);
            } else {
                fn_1_49680(
                    (lbl_1_bss_70658[i].unk_4 + lbl_1_bss_70658[i].unk_8),
                    lbl_1_bss_70658[i].unk_6);
            }
            fn_1_A93C4(lbl_1_bss_70658[i].unk_1);
            fn_1_4A0D8( (const char *)(const u8 *)((lbl_1_bss_70658[i].name)));
        }
    }

    fn_1_49410();
    fn_1_520CC();
}

void fn_1_A93C4(u32 arg0) {
    u32 v0;
    u32 v1;
    u32 v2;
    s8 loc_8[8];
    v0 = ((arg0 & 0xC0) | 63);
    v1 = (((arg0 << 2) & 0xC0) | 63);
    v2 = (((arg0 << 4) & 0xC0) | 63);
    loc_8[4] = v0;
    loc_8[5] = v1;
    loc_8[6] = v2;
    loc_8[7] = (((arg0 & 0x3) << 6) | 63);
    *(u32 *)&loc_8[0] = *(u32 *)&loc_8[4];
    fn_1_49514((u32 *)loc_8);
}

// Stores the current value in the driver's status byte.
void fn_1_A9420(u8 value) {
    lbl_1_bss_6F648.unk_0 = value;
}

// Stores the value in the driver's secondary byte-sized state field.
void fn_1_A942C(u8 value) {
    lbl_1_bss_6F648.unk_1 = value;
}

struct fn_1_A943C_lbl_1_bss_6F648 {
    u8 pad_0[0x2];
    u8 unk_2;
    u8 pad_3[0x1];
    u16 unk_4;
    u16 unk_6;
    u16 unk_8;
};

void fn_1_A943C(u32 arg0, u32 arg1) {
    u8 v0;
    v0 = (*((struct fn_1_A943C_lbl_1_bss_6F648 *)&lbl_1_bss_6F648)).unk_2;
    (*((struct fn_1_A943C_lbl_1_bss_6F648 *)&lbl_1_bss_6F648)).unk_4 = arg0;
    (*((struct fn_1_A943C_lbl_1_bss_6F648 *)&lbl_1_bss_6F648)).unk_6 = arg1;
    (*((struct fn_1_A943C_lbl_1_bss_6F648 *)&lbl_1_bss_6F648)).unk_8 = 0;
    (*((struct fn_1_A943C_lbl_1_bss_6F648 *)&lbl_1_bss_6F648)).unk_2 = (v0 & 0xFFFFFFFD);
}

// Set the two values and mark the shared state as ready.
void fn_1_A9464(u16 arg0, u16 arg1) {
    u8 flags;

    flags = lbl_1_bss_6F648.unk_2;
    lbl_1_bss_6F648.unk_4 = arg0;
    lbl_1_bss_6F648.unk_6 = arg1;
    lbl_1_bss_6F648.unk_8 = 0;
    lbl_1_bss_6F648.unk_2 = flags | 2;
}


/* opt_lifetimes off keeps end one variable across both assignments, so the size and the end pointer share
 * a register as in retail (addi r28,r3,1; add r28,r5,r28) */
#pragma opt_lifetimes off
int fn_1_A948C(const char *str) {
    char *end = (char *)strlen(str) + 1;
    char *dst = lbl_1_bss_6F648.name;
    s32 scale_x;
    s32 scale_y;
    s32 lines;
    PrintEntry *p;

    end = dst + (u32)end;

    if (lbl_1_data_3599C == 0) {
        return 0;
    }
    if (end >= print_str_buf + sizeof(print_str_buf)) {
        if (print_all_str_warned == 0) {
            OSReport("[ERROR] print.c : all_str\n");
            print_all_str_warned = 1;
        }
        return 0;
    }
    if (lbl_1_bss_71658 + 1 >= 0x100) {
        if (print_ps_comm_warned == 0) {
            OSReport("[ERROR] print.c : ps_comm\n");
            print_ps_comm_warned = 1;
        }
        return 0;
    }
    lbl_1_bss_70658[lbl_1_bss_71658] = lbl_1_bss_6F648;
    strcpy(dst, str);
    p = &lbl_1_bss_6F648;
    lbl_1_bss_71658++;
    lbl_1_bss_6F648.name = end;
    if ((p->unk_2 >> 1) & 1) {
        scale_x = lbl_1_data_1AEA8[lbl_1_data_35990[lbl_1_bss_6F648.unk_0]].unk_4;
    } else {
        scale_x = 1;
    }
    if ((p->unk_2 >> 1) & 1) {
        scale_y = lbl_1_data_1AEA8[lbl_1_data_35990[lbl_1_bss_6F648.unk_0]].unk_5;
    } else {
        scale_y = 1;
    }
    if (strrchr(str, '\n') != NULL) {
        lbl_1_bss_6F648.unk_8 = scale_x * (strlen(strrchr(str, '\n')) - 1);
    } else {
        lbl_1_bss_6F648.unk_8 += scale_x * strlen(str);
    }
    for (lines = 0; strchr(str, '\n') != NULL; lines++) {
        str = strchr(str, '\n') + 1;
    }
    lbl_1_bss_6F648.unk_6 += lines * scale_y;
    return 1;
}
#pragma opt_lifetimes reset


void fn_1_A96BC(void) {
    lbl_1_bss_71658 = 0;
    lbl_1_bss_6F648.name = print_str_buf;
}

void fn_1_A96DC(void) {
    lbl_1_data_3599C = 1;
}

// Clear the driver's first state field.
void fn_1_A96EC(void) {
    lbl_1_data_3599C = 0;
}

