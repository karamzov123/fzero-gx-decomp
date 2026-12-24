#include "types.h"

void AhxSynthWindowPos15(f32 *ring, f32 *window, s16 *out) {
    s32 n = 32;

    do {
        f32 acc = 0.0f;
        f32 v;

        acc += window[0] * ring[0x0 / 4];
        acc += window[1] * ring[-0xe80 / 4];
        acc += window[2] * ring[-0xe00 / 4];
        acc += window[3] * ring[-0xc80 / 4];
        acc += window[4] * ring[-0xc00 / 4];
        acc += window[5] * ring[-0xa80 / 4];
        acc += window[6] * ring[-0xa00 / 4];
        acc += window[7] * ring[-0x880 / 4];
        acc += window[8] * ring[-0x800 / 4];
        acc += window[9] * ring[-0x680 / 4];
        acc += window[10] * ring[-0x600 / 4];
        acc += window[11] * ring[-0x480 / 4];
        acc += window[12] * ring[-0x400 / 4];
        acc += window[13] * ring[-0x280 / 4];
        acc += window[14] * ring[-0x200 / 4];
        acc += window[15] * ring[-0x80 / 4];

        window += 16;
        ring++;

        if (acc > 2147483648.0f) {
            v = 2147483648.0f;
        } else if (acc < -2147483648.0f) {
            v = -2147483648.0f;
        } else {
            v = acc;
        }

        *out++ = (f32)((s32)v >> 16);
    } while (--n);
}

void AhxSynthWindowPos14(f32 *ring, f32 *window, s16 *out) {
    s32 n = 32;

    do {
        f32 acc = 0.0f;
        f32 v;

        acc += window[0] * ring[0x0 / 4];
        acc += window[1] * ring[0x180 / 4];
        acc += window[2] * ring[-0xe00 / 4];
        acc += window[3] * ring[-0xc80 / 4];
        acc += window[4] * ring[-0xc00 / 4];
        acc += window[5] * ring[-0xa80 / 4];
        acc += window[6] * ring[-0xa00 / 4];
        acc += window[7] * ring[-0x880 / 4];
        acc += window[8] * ring[-0x800 / 4];
        acc += window[9] * ring[-0x680 / 4];
        acc += window[10] * ring[-0x600 / 4];
        acc += window[11] * ring[-0x480 / 4];
        acc += window[12] * ring[-0x400 / 4];
        acc += window[13] * ring[-0x280 / 4];
        acc += window[14] * ring[-0x200 / 4];
        acc += window[15] * ring[-0x80 / 4];

        window += 16;
        ring++;

        if (acc > 2147483648.0f) {
            v = 2147483648.0f;
        } else if (acc < -2147483648.0f) {
            v = -2147483648.0f;
        } else {
            v = acc;
        }

        *out++ = (f32)((s32)v >> 16);
    } while (--n);
}

void AhxSynthWindowPos13(f32 *ring, f32 *window, s16 *out) {
    s32 n = 32;

    do {
        f32 acc = 0.0f;
        f32 v;

        acc += window[0] * ring[0x0 / 4];
        acc += window[1] * ring[0x180 / 4];
        acc += window[2] * ring[0x200 / 4];
        acc += window[3] * ring[-0xc80 / 4];
        acc += window[4] * ring[-0xc00 / 4];
        acc += window[5] * ring[-0xa80 / 4];
        acc += window[6] * ring[-0xa00 / 4];
        acc += window[7] * ring[-0x880 / 4];
        acc += window[8] * ring[-0x800 / 4];
        acc += window[9] * ring[-0x680 / 4];
        acc += window[10] * ring[-0x600 / 4];
        acc += window[11] * ring[-0x480 / 4];
        acc += window[12] * ring[-0x400 / 4];
        acc += window[13] * ring[-0x280 / 4];
        acc += window[14] * ring[-0x200 / 4];
        acc += window[15] * ring[-0x80 / 4];

        window += 16;
        ring++;

        if (acc > 2147483648.0f) {
            v = 2147483648.0f;
        } else if (acc < -2147483648.0f) {
            v = -2147483648.0f;
        } else {
            v = acc;
        }

        *out++ = (f32)((s32)v >> 16);
    } while (--n);
}

void AhxSynthWindowPos12(f32 *ring, f32 *window, s16 *out) {
    s32 n = 32;

    do {
        f32 acc = 0.0f;
        f32 v;

        acc += window[0] * ring[0x0 / 4];
        acc += window[1] * ring[0x180 / 4];
        acc += window[2] * ring[0x200 / 4];
        acc += window[3] * ring[0x380 / 4];
        acc += window[4] * ring[-0xc00 / 4];
        acc += window[5] * ring[-0xa80 / 4];
        acc += window[6] * ring[-0xa00 / 4];
        acc += window[7] * ring[-0x880 / 4];
        acc += window[8] * ring[-0x800 / 4];
        acc += window[9] * ring[-0x680 / 4];
        acc += window[10] * ring[-0x600 / 4];
        acc += window[11] * ring[-0x480 / 4];
        acc += window[12] * ring[-0x400 / 4];
        acc += window[13] * ring[-0x280 / 4];
        acc += window[14] * ring[-0x200 / 4];
        acc += window[15] * ring[-0x80 / 4];

        window += 16;
        ring++;

        if (acc > 2147483648.0f) {
            v = 2147483648.0f;
        } else if (acc < -2147483648.0f) {
            v = -2147483648.0f;
        } else {
            v = acc;
        }

        *out++ = (f32)((s32)v >> 16);
    } while (--n);
}

void AhxSynthWindowPos11(f32 *ring, f32 *window, s16 *out) {
    s32 n = 32;

    do {
        f32 acc = 0.0f;
        f32 v;

        acc += window[0] * ring[0x0 / 4];
        acc += window[1] * ring[0x180 / 4];
        acc += window[2] * ring[0x200 / 4];
        acc += window[3] * ring[0x380 / 4];
        acc += window[4] * ring[0x400 / 4];
        acc += window[5] * ring[-0xa80 / 4];
        acc += window[6] * ring[-0xa00 / 4];
        acc += window[7] * ring[-0x880 / 4];
        acc += window[8] * ring[-0x800 / 4];
        acc += window[9] * ring[-0x680 / 4];
        acc += window[10] * ring[-0x600 / 4];
        acc += window[11] * ring[-0x480 / 4];
        acc += window[12] * ring[-0x400 / 4];
        acc += window[13] * ring[-0x280 / 4];
        acc += window[14] * ring[-0x200 / 4];
        acc += window[15] * ring[-0x80 / 4];

        window += 16;
        ring++;

        if (acc > 2147483648.0f) {
            v = 2147483648.0f;
        } else if (acc < -2147483648.0f) {
            v = -2147483648.0f;
        } else {
            v = acc;
        }

        *out++ = (f32)((s32)v >> 16);
    } while (--n);
}

void AhxSynthWindowPos10(f32 *ring, f32 *window, s16 *out) {
    s32 n = 32;

    do {
        f32 acc = 0.0f;
        f32 v;

        acc += window[0] * ring[0x0 / 4];
        acc += window[1] * ring[0x180 / 4];
        acc += window[2] * ring[0x200 / 4];
        acc += window[3] * ring[0x380 / 4];
        acc += window[4] * ring[0x400 / 4];
        acc += window[5] * ring[0x580 / 4];
        acc += window[6] * ring[-0xa00 / 4];
        acc += window[7] * ring[-0x880 / 4];
        acc += window[8] * ring[-0x800 / 4];
        acc += window[9] * ring[-0x680 / 4];
        acc += window[10] * ring[-0x600 / 4];
        acc += window[11] * ring[-0x480 / 4];
        acc += window[12] * ring[-0x400 / 4];
        acc += window[13] * ring[-0x280 / 4];
        acc += window[14] * ring[-0x200 / 4];
        acc += window[15] * ring[-0x80 / 4];

        window += 16;
        ring++;

        if (acc > 2147483648.0f) {
            v = 2147483648.0f;
        } else if (acc < -2147483648.0f) {
            v = -2147483648.0f;
        } else {
            v = acc;
        }

        *out++ = (f32)((s32)v >> 16);
    } while (--n);
}

void AhxSynthWindowPos9(f32 *ring, f32 *window, s16 *out) {
    s32 n = 32;

    do {
        f32 acc = 0.0f;
        f32 v;

        acc += window[0] * ring[0x0 / 4];
        acc += window[1] * ring[0x180 / 4];
        acc += window[2] * ring[0x200 / 4];
        acc += window[3] * ring[0x380 / 4];
        acc += window[4] * ring[0x400 / 4];
        acc += window[5] * ring[0x580 / 4];
        acc += window[6] * ring[0x600 / 4];
        acc += window[7] * ring[-0x880 / 4];
        acc += window[8] * ring[-0x800 / 4];
        acc += window[9] * ring[-0x680 / 4];
        acc += window[10] * ring[-0x600 / 4];
        acc += window[11] * ring[-0x480 / 4];
        acc += window[12] * ring[-0x400 / 4];
        acc += window[13] * ring[-0x280 / 4];
        acc += window[14] * ring[-0x200 / 4];
        acc += window[15] * ring[-0x80 / 4];

        window += 16;
        ring++;

        if (acc > 2147483648.0f) {
            v = 2147483648.0f;
        } else if (acc < -2147483648.0f) {
            v = -2147483648.0f;
        } else {
            v = acc;
        }

        *out++ = (f32)((s32)v >> 16);
    } while (--n);
}

void AhxSynthWindowPos8(f32 *ring, f32 *window, s16 *out) {
    s32 n = 32;

    do {
        f32 acc = 0.0f;
        f32 v;

        acc += window[0] * ring[0x0 / 4];
        acc += window[1] * ring[0x180 / 4];
        acc += window[2] * ring[0x200 / 4];
        acc += window[3] * ring[0x380 / 4];
        acc += window[4] * ring[0x400 / 4];
        acc += window[5] * ring[0x580 / 4];
        acc += window[6] * ring[0x600 / 4];
        acc += window[7] * ring[0x780 / 4];
        acc += window[8] * ring[-0x800 / 4];
        acc += window[9] * ring[-0x680 / 4];
        acc += window[10] * ring[-0x600 / 4];
        acc += window[11] * ring[-0x480 / 4];
        acc += window[12] * ring[-0x400 / 4];
        acc += window[13] * ring[-0x280 / 4];
        acc += window[14] * ring[-0x200 / 4];
        acc += window[15] * ring[-0x80 / 4];

        window += 16;
        ring++;

        if (acc > 2147483648.0f) {
            v = 2147483648.0f;
        } else if (acc < -2147483648.0f) {
            v = -2147483648.0f;
        } else {
            v = acc;
        }

        *out++ = (f32)((s32)v >> 16);
    } while (--n);
}

void AhxSynthWindowPos7(f32 *ring, f32 *window, s16 *out) {
    s32 n = 32;

    do {
        f32 acc = 0.0f;
        f32 v;

        acc += window[0] * ring[0x0 / 4];
        acc += window[1] * ring[0x180 / 4];
        acc += window[2] * ring[0x200 / 4];
        acc += window[3] * ring[0x380 / 4];
        acc += window[4] * ring[0x400 / 4];
        acc += window[5] * ring[0x580 / 4];
        acc += window[6] * ring[0x600 / 4];
        acc += window[7] * ring[0x780 / 4];
        acc += window[8] * ring[0x800 / 4];
        acc += window[9] * ring[-0x680 / 4];
        acc += window[10] * ring[-0x600 / 4];
        acc += window[11] * ring[-0x480 / 4];
        acc += window[12] * ring[-0x400 / 4];
        acc += window[13] * ring[-0x280 / 4];
        acc += window[14] * ring[-0x200 / 4];
        acc += window[15] * ring[-0x80 / 4];

        window += 16;
        ring++;

        if (acc > 2147483648.0f) {
            v = 2147483648.0f;
        } else if (acc < -2147483648.0f) {
            v = -2147483648.0f;
        } else {
            v = acc;
        }

        *out++ = (f32)((s32)v >> 16);
    } while (--n);
}

void AhxSynthWindowPos6(f32 *ring, f32 *window, s16 *out) {
    s32 n = 32;

    do {
        f32 acc = 0.0f;
        f32 v;

        acc += window[0] * ring[0x0 / 4];
        acc += window[1] * ring[0x180 / 4];
        acc += window[2] * ring[0x200 / 4];
        acc += window[3] * ring[0x380 / 4];
        acc += window[4] * ring[0x400 / 4];
        acc += window[5] * ring[0x580 / 4];
        acc += window[6] * ring[0x600 / 4];
        acc += window[7] * ring[0x780 / 4];
        acc += window[8] * ring[0x800 / 4];
        acc += window[9] * ring[0x980 / 4];
        acc += window[10] * ring[-0x600 / 4];
        acc += window[11] * ring[-0x480 / 4];
        acc += window[12] * ring[-0x400 / 4];
        acc += window[13] * ring[-0x280 / 4];
        acc += window[14] * ring[-0x200 / 4];
        acc += window[15] * ring[-0x80 / 4];

        window += 16;
        ring++;

        if (acc > 2147483648.0f) {
            v = 2147483648.0f;
        } else if (acc < -2147483648.0f) {
            v = -2147483648.0f;
        } else {
            v = acc;
        }

        *out++ = (f32)((s32)v >> 16);
    } while (--n);
}

void AhxSynthWindowPos5(f32 *ring, f32 *window, s16 *out) {
    s32 n = 32;

    do {
        f32 acc = 0.0f;
        f32 v;

        acc += window[0] * ring[0x0 / 4];
        acc += window[1] * ring[0x180 / 4];
        acc += window[2] * ring[0x200 / 4];
        acc += window[3] * ring[0x380 / 4];
        acc += window[4] * ring[0x400 / 4];
        acc += window[5] * ring[0x580 / 4];
        acc += window[6] * ring[0x600 / 4];
        acc += window[7] * ring[0x780 / 4];
        acc += window[8] * ring[0x800 / 4];
        acc += window[9] * ring[0x980 / 4];
        acc += window[10] * ring[0xa00 / 4];
        acc += window[11] * ring[-0x480 / 4];
        acc += window[12] * ring[-0x400 / 4];
        acc += window[13] * ring[-0x280 / 4];
        acc += window[14] * ring[-0x200 / 4];
        acc += window[15] * ring[-0x80 / 4];

        window += 16;
        ring++;

        if (acc > 2147483648.0f) {
            v = 2147483648.0f;
        } else if (acc < -2147483648.0f) {
            v = -2147483648.0f;
        } else {
            v = acc;
        }

        *out++ = (f32)((s32)v >> 16);
    } while (--n);
}

void AhxSynthWindowPos4(f32 *ring, f32 *window, s16 *out) {
    s32 n = 32;

    do {
        f32 acc = 0.0f;
        f32 v;

        acc += window[0] * ring[0x0 / 4];
        acc += window[1] * ring[0x180 / 4];
        acc += window[2] * ring[0x200 / 4];
        acc += window[3] * ring[0x380 / 4];
        acc += window[4] * ring[0x400 / 4];
        acc += window[5] * ring[0x580 / 4];
        acc += window[6] * ring[0x600 / 4];
        acc += window[7] * ring[0x780 / 4];
        acc += window[8] * ring[0x800 / 4];
        acc += window[9] * ring[0x980 / 4];
        acc += window[10] * ring[0xa00 / 4];
        acc += window[11] * ring[0xb80 / 4];
        acc += window[12] * ring[-0x400 / 4];
        acc += window[13] * ring[-0x280 / 4];
        acc += window[14] * ring[-0x200 / 4];
        acc += window[15] * ring[-0x80 / 4];

        window += 16;
        ring++;

        if (acc > 2147483648.0f) {
            v = 2147483648.0f;
        } else if (acc < -2147483648.0f) {
            v = -2147483648.0f;
        } else {
            v = acc;
        }

        *out++ = (f32)((s32)v >> 16);
    } while (--n);
}

void AhxSynthWindowPos3(f32 *ring, f32 *window, s16 *out) {
    s32 n = 32;

    do {
        f32 acc = 0.0f;
        f32 v;

        acc += window[0] * ring[0x0 / 4];
        acc += window[1] * ring[0x180 / 4];
        acc += window[2] * ring[0x200 / 4];
        acc += window[3] * ring[0x380 / 4];
        acc += window[4] * ring[0x400 / 4];
        acc += window[5] * ring[0x580 / 4];
        acc += window[6] * ring[0x600 / 4];
        acc += window[7] * ring[0x780 / 4];
        acc += window[8] * ring[0x800 / 4];
        acc += window[9] * ring[0x980 / 4];
        acc += window[10] * ring[0xa00 / 4];
        acc += window[11] * ring[0xb80 / 4];
        acc += window[12] * ring[0xc00 / 4];
        acc += window[13] * ring[-0x280 / 4];
        acc += window[14] * ring[-0x200 / 4];
        acc += window[15] * ring[-0x80 / 4];

        window += 16;
        ring++;

        if (acc > 2147483648.0f) {
            v = 2147483648.0f;
        } else if (acc < -2147483648.0f) {
            v = -2147483648.0f;
        } else {
            v = acc;
        }

        *out++ = (f32)((s32)v >> 16);
    } while (--n);
}

void AhxSynthWindowPos2(f32 *ring, f32 *window, s16 *out) {
    s32 n = 32;

    do {
        f32 acc = 0.0f;
        f32 v;

        acc += window[0] * ring[0x0 / 4];
        acc += window[1] * ring[0x180 / 4];
        acc += window[2] * ring[0x200 / 4];
        acc += window[3] * ring[0x380 / 4];
        acc += window[4] * ring[0x400 / 4];
        acc += window[5] * ring[0x580 / 4];
        acc += window[6] * ring[0x600 / 4];
        acc += window[7] * ring[0x780 / 4];
        acc += window[8] * ring[0x800 / 4];
        acc += window[9] * ring[0x980 / 4];
        acc += window[10] * ring[0xa00 / 4];
        acc += window[11] * ring[0xb80 / 4];
        acc += window[12] * ring[0xc00 / 4];
        acc += window[13] * ring[0xd80 / 4];
        acc += window[14] * ring[-0x200 / 4];
        acc += window[15] * ring[-0x80 / 4];

        window += 16;
        ring++;

        if (acc > 2147483648.0f) {
            v = 2147483648.0f;
        } else if (acc < -2147483648.0f) {
            v = -2147483648.0f;
        } else {
            v = acc;
        }

        *out++ = (f32)((s32)v >> 16);
    } while (--n);
}

void AhxSynthWindowPos1(f32 *ring, f32 *window, s16 *out) {
    s32 n = 32;

    do {
        f32 acc = 0.0f;
        f32 v;

        acc += window[0] * ring[0x0 / 4];
        acc += window[1] * ring[0x180 / 4];
        acc += window[2] * ring[0x200 / 4];
        acc += window[3] * ring[0x380 / 4];
        acc += window[4] * ring[0x400 / 4];
        acc += window[5] * ring[0x580 / 4];
        acc += window[6] * ring[0x600 / 4];
        acc += window[7] * ring[0x780 / 4];
        acc += window[8] * ring[0x800 / 4];
        acc += window[9] * ring[0x980 / 4];
        acc += window[10] * ring[0xa00 / 4];
        acc += window[11] * ring[0xb80 / 4];
        acc += window[12] * ring[0xc00 / 4];
        acc += window[13] * ring[0xd80 / 4];
        acc += window[14] * ring[0xe00 / 4];
        acc += window[15] * ring[-0x80 / 4];

        window += 16;
        ring++;

        if (acc > 2147483648.0f) {
            v = 2147483648.0f;
        } else if (acc < -2147483648.0f) {
            v = -2147483648.0f;
        } else {
            v = acc;
        }

        *out++ = (f32)((s32)v >> 16);
    } while (--n);
}

void AhxSynthWindowPos0(f32 *ring, f32 *window, s16 *out) {
    s32 n = 32;

    do {
        f32 acc = 0.0f;
        f32 v;

        acc += window[0] * ring[0x0 / 4];
        acc += window[1] * ring[0x180 / 4];
        acc += window[2] * ring[0x200 / 4];
        acc += window[3] * ring[0x380 / 4];
        acc += window[4] * ring[0x400 / 4];
        acc += window[5] * ring[0x580 / 4];
        acc += window[6] * ring[0x600 / 4];
        acc += window[7] * ring[0x780 / 4];
        acc += window[8] * ring[0x800 / 4];
        acc += window[9] * ring[0x980 / 4];
        acc += window[10] * ring[0xa00 / 4];
        acc += window[11] * ring[0xb80 / 4];
        acc += window[12] * ring[0xc00 / 4];
        acc += window[13] * ring[0xd80 / 4];
        acc += window[14] * ring[0xe00 / 4];
        acc += window[15] * ring[0xf80 / 4];

        window += 16;
        ring++;

        if (acc > 2147483648.0f) {
            v = 2147483648.0f;
        } else if (acc < -2147483648.0f) {
            v = -2147483648.0f;
        } else {
            v = acc;
        }

        *out++ = (f32)((s32)v >> 16);
    } while (--n);
}

// AhxGetTimeStub: returns a constant.
int AhxGetTimeStub(void) {
    return 0;
}
