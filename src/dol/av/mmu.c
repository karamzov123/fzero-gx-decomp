#include "dol/av_system_flags.h"
#include "types.h"
#include "dolphin/os/OSArena.h"
#include "msl/string.h"
#include "dolphin/os/OSError.h"
#include "dol/av.h"

typedef struct PTE {
    u32 valid : 1;
    u32 vsid : 24;
    u32 h : 1;
    u32 api : 6;
    u32 rpn : 20;
    u32 reserved_after_rpn : 3;
    u32 r : 1;
    u32 c : 1;
    u32 w : 1;
    u32 i : 1;
    u32 m : 1;
    u32 g : 1;
    u32 reserved_before_pp : 1;
    u32 pp : 2;
} PTE;

void mmu_set_pte(PTE *pte, u32 ea, u32 pa);

extern uintptr_t mmu_alloc_pte(u32);
extern uintptr_t mmu_find_pte(uintptr_t);
u16 mmu_cleared_u16;
u16 mmu_unread_u16_ffff;
u32 mmu_cleared_u32;
u32 mmu_pteg_count;
u32 mmu_page_table_size;
u32 mmu_initialized;
u32 mmu_page_table;

typedef struct Entry {
    u32 valid : 1;
    u32 vsid : 24;
    u32 h_ : 1;
    u32 api : 6;
    u8 pad[3];
    u8 c : 1;
    u8 w : 1;
    u8 i : 1;
    u8 m_g_and_reserved : 3;
    u8 pp : 2;
} Entry;

void mmu_flush_pte(Entry *pte, uintptr_t ea);
u32 mmu_get_vsid(uintptr_t ea);

void mmu_map_page(u32 ea, u32 pa, u32 w, u32 i, u32 pp);

/* Original VM initialization routine: C arena/page-table setup wrapping SDR1/SR/DBAT asm. */
void mmu_init(void) {
    uintptr_t arena;
    u32 i;

    mmu_initialized = 1;
    arena = (uintptr_t)OSGetArenaHi();
    arena -= 0x40000;
    arena &= ~0x3FFFF;
    OSSetArenaHi((void *)arena);
    mmu_pteg_count = 0x1000;
    if (av_system_flags & AV_SYSTEM_DEV_CONSOLE) {
        arena = av_system_extra_mem_top;
        mmu_pteg_count *= 4;
        mmu_page_table_size = mmu_pteg_count * 0x40;
        arena -= mmu_page_table_size;
        arena &= ~(mmu_page_table_size - 1);
        av_system_extra_mem_top = arena;
    } else {
        mmu_page_table_size = mmu_pteg_count * 0x40;
    }
    mmu_page_table = (arena & 0x0FFFFFFF) | 0xC0000000;  /* fzgx-allow: A1 OS_BASE_UNCACHED virtual address base */
    memset((void *)mmu_page_table, 0, mmu_page_table_size);

    {
        register u32 sdr1;
        register u32 msr;
        register u32 mask = ~0x18;
        sdr1 = (arena & 0x0FFF0000) | ((mmu_page_table_size - 1) >> 16);
#ifdef __MWERKS__
        asm {
            mfmsr msr
            and msr, msr, mask
            nor mask, mask, mask
            mtmsr msr
            isync
            sync
            mtsdr1 sdr1
            or msr, msr, mask
            mtmsr msr
            isync
            sync
        }
#endif
    }

    for (i = 0; i < 16; i++) {
        register u32 sr = (mmu_pteg_count >> 4) * ((i + 8) & 0xF);
        register u32 sr_ea = i << 28;
#ifdef __MWERKS__
        asm {
            mtsrin sr, sr_ea
        }
#endif
    }

#ifdef __MWERKS__
    asm {
        isync
        sync
        tlbsync
        sync
    }
#endif

    if (av_system_flags & AV_SYSTEM_DEV_CONSOLE) {
        for (i = 0; i < 0x3000; i++) {
            mmu_map_page(0x80000000 + i * 0x1000, i * 0x1000, 0, 0, 0);
        }
        {
            register u32 zero = 0;
            register u32 dbatu;
            register u32 bl = 0x3F;
#ifdef __MWERKS__
            asm {
                isync
                sync
                nop
                mfdbatu dbatu, 0
                rlwimi dbatu, bl, 0, 16, 31
                mtdbatu 0, dbatu
                mtdbatu 2, zero
                mtdbatl 2, zero
                nop
                isync
                sync
            }
#endif
        }
    }

    mmu_cleared_u16 = 0;
    mmu_unread_u16_ffff = 0xFFFF;
    mmu_cleared_u32 = 0;
}

void mmu_map_page(u32 ea, u32 pa, u32 w, u32 i, u32 pp) {
    Entry *pte;
    u32 vsid;

    pte = (Entry *)mmu_alloc_pte(ea);
    if (pte == 0) {
        OSPanic("mmu.c", 461, "MMU: can't allocate PTE.\n");
    }
    vsid = mmu_get_vsid(ea);
    pte->vsid = vsid;
    pte->api = ea >> 22;
    pte->w = w;
    pte->i = i;
    pte->pp = pp;
    mmu_set_pte((PTE *)pte, ea, pa);
}

void mmu_map_range(u32 ea, uintptr_t pa, u32 size, u32 write_through, u32 cache_inhibit, u32 pp) {
    u32 pp_bits;
    u32 i_bit;
    u32 w_bit;
    Entry *pte;
    u32 page_ea;
    u32 page_pa;
    u32 i;
    u32 n;

    w_bit = write_through & 0xFF;
    i_bit = cache_inhibit & 0xFF;
    pp_bits = pp & 0xFF;
    page_ea = ea;
    page_pa = pa;
    n = (((0xFFF) + ((size) + ((pa & 0xFFF))))) >> 12;
    for (i = 0; i < n; i++) {
        pte = (Entry *)mmu_alloc_pte(page_ea);
        if (pte == 0) {
            OSPanic("mmu.c", 461, "MMU: can't allocate PTE.\n");
        }
        pte->vsid = mmu_get_vsid(page_ea);
        pte->api = (u32)(page_ea) >> 22;
        pte->w = w_bit;
        pte->i = i_bit;
        pte->pp = pp_bits;
        mmu_set_pte((PTE *)pte, page_ea, page_pa);
        page_ea += 0x1000;
        page_pa += 0x1000;
    }
}

void mmu_set_write_protect(uintptr_t start_ea, u32 size, u32 protect) {
    u8 flags;
    uintptr_t base;
    uintptr_t ea;
    u32 i;
    u32 n;
    Entry *entry;

    base = start_ea & ~(uintptr_t)0xFFF;
    ea = base;
    n = (size + (base & 0xFFF) + 0xFFF) >> 12;
    flags = protect ? 3 : 0;
    for (i = 0; i < n; i++) {
        entry = (Entry *)mmu_find_pte(ea);
        if (entry != 0) {
            entry->pp = flags;
            mmu_flush_pte(entry, ea);
        }
        ea += 0x1000;
    }
}

/* The segment-register read, TLB/cache invalidation and SDR1 hash-table lookup are
 * CodeWarrior asm functions in the original (mfsrin, tlbie/tlbsync, mfsdr1; no compiler frame). */
/* Original assembly (the routines below): segment, page table and TLB instructions that C cannot express. */
#ifdef __MWERKS__
asm u32 mmu_get_vsid(register u32 ea) {
    nofralloc
    clrrwi r3, r3, 28
    mfsrin r3, r3
    clrlwi r3, r3, 8
    blr
}
#else
u32 mmu_get_vsid(uintptr_t ea) { (void)ea; return 0; }
#endif

/* Original VM PTE update routine: C bitfield updates wrapping TLB/cache invalidation asm. */
void mmu_set_pte(register PTE *pte, register u32 ea, u32 pa) {
    pte->reserved_after_rpn = 0;
    pte->reserved_before_pp = 0;
    pte->rpn = (pa >> 12) & 0xFFFF;
    pte->r = 0;
    pte->c = 0;
    pte->m = 0;
    pte->g = 0;
#ifdef __MWERKS__
    asm {
        sync
        tlbie ea
        sync
        tlbsync
        sync
    }
#endif
    pte->valid = 1;
#ifdef __MWERKS__
    asm {
        dcbf 0, pte
        sync
        tlbie ea
        sync
        tlbsync
        sync
    }
#endif
}

#ifdef __MWERKS__
asm void mmu_flush_pte(register Entry *pte, register u32 ea) {
    nofralloc
    sync
    tlbie r4
    sync
    tlbsync
    sync
    dcbf r0, r3
    sync
    tlbie r4
    sync
    tlbsync
    sync
    blr
}
#else
void mmu_flush_pte(Entry *pte, uintptr_t ea) { (void)pte; (void)ea; }
#endif

extern u32 mmu_primary_hash(uintptr_t);
extern u32 mmu_secondary_hash(uintptr_t);
extern u8 *mmu_get_pteg_addr(u32);

uintptr_t mmu_alloc_pte(u32 ea) {
    u32 values[2];
    u32 i;
    u8 *p;
    u32 j;
    u8 *pteg;

    values[0] = mmu_primary_hash(ea);
    values[1] = mmu_secondary_hash(ea);
    for (i = 0; i < 2; i++) {
        pteg = mmu_get_pteg_addr(values[i]);
        p = pteg;
        for (j = 0; j < 8; j++) {
            if (((p[0] >> 7) & 1) == 0) {
                pteg[j * 8 + 3] = (pteg[j * 8 + 3] & ~0x40) | ((i << 6) & 0x40);
                return (uintptr_t)(pteg + j * 8);
            }
            p += 8;
        }
    }
    return 0;
}


uintptr_t mmu_find_pte(uintptr_t key) {
    u32 tab[2];
    u32 vsid;
    u32 api;
    u32 i;
    u8 *base;
    u8 *p;
    u32 j;

    vsid = mmu_get_vsid(key);
    api = (key >> 22) & 0x3F;
    tab[0] = mmu_primary_hash(key);
    tab[1] = mmu_secondary_hash(key);
    for (i = 0; i < 2; i++) {
        base = mmu_get_pteg_addr(tab[i]);
        p = base;
        for (j = 0; j < 8; j++) {
            if (((p[0] >> 7) & 1) && i == ((p[3] >> 6) & 1) && api == (p[3] & 0x3F) && vsid == ((*(u32 *)p >> 7) & 0xFFFFFF)) {
                return (uintptr_t)(base + j * 8);
            }
            p += 8;
        }
    }
    return 0;
}

#ifdef __MWERKS__
asm u8 *mmu_get_pteg_addr(register u32 hash) {
    nofralloc
    mfsdr1 r4
    slwi r0, r4, 16
    clrrwi r4, r4, 16
    ori r0, r0, 0xffff
    and r0, r0, r3
    oris r0, r0, 0x8000
    or r4, r4, r0
    mr r3, r4
    blr
}
#else
u8 *mmu_get_pteg_addr(u32 hash) { (void)hash; return 0; }
#endif

u32 mmu_primary_hash(uintptr_t ea) {
    u32 vsid;
    vsid = mmu_get_vsid(ea);
    return ((((ea >> 12) & 0xFFFF) ^ (vsid & 0x7FFFF)) << 6);
}


u32 mmu_secondary_hash(uintptr_t value) {
    s32 result;

    result = mmu_get_vsid(value);
    result = ((((value >> 12) & 0xffff) ^ (result & 0x7ffff)) << 6);
    return (result ^ 0x01ff0000) ^ 0xffc0;
}

