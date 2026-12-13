/* MSL C alloc.c (Metrowerks runtime library): malloc and free over variable-size blocks, with six
 * pools of fixed-size blocks for requests of 68 bytes and less. The block functions follow zeldaret/tp
 * (CC0, state/sdkimports/licenses/tp.txt). */
#include "types.h"

typedef struct Block Block;
typedef struct SubBlock SubBlock;
typedef struct FixBlock FixBlock;
typedef struct FixSubBlock FixSubBlock;

struct Block {
    Block *prev;
    Block *next;
    unsigned long max_size;
    unsigned long size;
};

struct SubBlock {
    unsigned long size;
    Block *block;
    SubBlock *prev;
    SubBlock *next;
};

struct FixBlock {
    FixBlock *prev;
    FixBlock *next;
    unsigned long client_size;
    FixSubBlock *start;
    unsigned long n_allocated;
};

struct FixSubBlock {
    FixBlock *block;
    FixSubBlock *next;
};

typedef struct FixStart {
    FixBlock *tail;
    FixBlock *head;
} FixStart;

typedef struct MemPoolObj {
    Block *start;
    FixStart fix_start[6];
} MemPoolObj;

MemPoolObj lbl_801A3380 __attribute__((aligned(8))); /* protopool */
u8 lbl_801A6DD8 __attribute__((aligned(8)));         /* protopool initialized */

static const unsigned long fix_pool_sizes[] = {4, 12, 20, 36, 52, 68};

#define align8(size) (((size) + 7) & ~7)

#define Block_size(ths) ((ths)->size & ~7)
#define Block_start(ths)                                                                           \
    (*(SubBlock **)((char *)(ths) + Block_size(ths) - sizeof(unsigned long)))

#define SubBlock_size(ths) ((ths)->size & ~7)
#define SubBlock_block(ths) ((Block *)((unsigned long)(ths)->block & ~1))
#define SubBlock_is_free(ths) !((ths)->size & 2)
#define SubBlock_is_prev_allocated(ths) ((ths)->size & 4)

#define SubBlock_set_free(ths)                                                                     \
    unsigned long this_size = SubBlock_size(ths);                                                  \
    (ths)->size &= ~2;                                                                             \
    *(unsigned long *)((char *)(ths) + this_size) &= ~4;                                           \
    *(unsigned long *)((char *)(ths) + this_size - sizeof(unsigned long)) = this_size

#define SubBlock_set_allocated(ths)                                                                \
    unsigned long this_size = SubBlock_size(ths);                                                  \
    (ths)->size |= 2;                                                                              \
    *(unsigned long *)((char *)(ths) + this_size) |= 4

#define SubBlock_set_size(ths, sz)                                                                 \
    (ths)->size &= 7;                                                                              \
    (ths)->size |= (sz) & ~7;                                                                      \
    if (SubBlock_is_free(ths))                                                                     \
    *(unsigned long *)((char *)(ths) + (sz) - sizeof(unsigned long)) = (sz)

#define SubBlock_from_pointer(ptr) ((SubBlock *)((char *)(ptr) - 8))
#define FixSubBlock_from_pointer(ptr) ((FixSubBlock *)((char *)(ptr) - 4))

#define FixSubBlock_size(ths) ((ths)->block->client_size)
#define FixSubBlock_construct(ths, bp, np) ((ths)->block = (bp), (ths)->next = (np))

/* The word before a pointer is a Block with bit 0 set, or a FixBlock. */
#define classify(ptr) (*(unsigned long *)((char *)(ptr) - sizeof(unsigned long)) & 1)
#define msize_inline(ptr)                                                                          \
    (!classify(ptr) ? FixSubBlock_size(FixSubBlock_from_pointer(ptr))                              \
                    : SubBlock_size(SubBlock_from_pointer(ptr)) - 8)

void *memset(void *dst, int value, u32 size);
void __begin_critical_region(s32 region);
void __end_critical_region(s32 region);
Block *__sys_alloc(u32 size);
void __sys_free(Block *block);

static void Block_link(Block *ths, SubBlock *sb);
static void Block_unlink(Block *ths, SubBlock *sb);
static void SubBlock_construct(SubBlock *ths, unsigned long size, Block *bp, int prev_alloc,
                               int this_alloc);
static SubBlock *SubBlock_split(SubBlock *ths, unsigned long sz);
static SubBlock *SubBlock_merge_prev(SubBlock *ths, SubBlock **start);
static void SubBlock_merge_next(SubBlock *ths, SubBlock **start);

void Block_construct(Block *ths, unsigned long size) {
    SubBlock *sb;

    ths->size = size | 2 | 1;
    *(unsigned long *)((char *)ths + size - 2 * sizeof(unsigned long)) = ths->size;
    sb = (SubBlock *)((char *)ths + sizeof(Block));
    SubBlock_construct(sb, size - sizeof(Block) - 8, ths, 0, 0);
    ths->max_size = size - sizeof(Block) - 8;
    Block_start(ths) = 0;
    Block_link(ths, sb);
}

SubBlock *Block_subBlock(Block *ths, unsigned long size) {
    SubBlock *st;
    SubBlock *sb;
    unsigned long sb_size;
    unsigned long max_found;

    st = Block_start(ths);
    if (st == 0) {
        ths->max_size = 0;
        return 0;
    }

    sb = st;
    sb_size = SubBlock_size(sb);
    max_found = sb_size;

    while (sb_size < size) {
        sb = sb->next;
        sb_size = SubBlock_size(sb);
        if (max_found < sb_size) {
            max_found = sb_size;
        }
        if (sb == st) {
            ths->max_size = max_found;
            return 0;
        }
    }

    if (sb_size - size >= 80) {
        SubBlock_split(sb, size);
    }

    Block_start(ths) = sb->next;
    Block_unlink(ths, sb);
    return sb;
}

static void Block_link(Block *ths, SubBlock *sb) {
    SubBlock **st;
    SubBlock_set_free(sb);

    st = &Block_start(ths);
    if (*st != 0) {
        sb->prev = (*st)->prev;
        sb->prev->next = sb;
        sb->next = *st;
        (*st)->prev = sb;
        *st = sb;
        *st = SubBlock_merge_prev(*st, st);
        SubBlock_merge_next(*st, st);
    } else {
        *st = sb;
        sb->prev = sb;
        sb->next = sb;
    }

    if (ths->max_size < SubBlock_size(*st)) {
        ths->max_size = SubBlock_size(*st);
    }
}

static void Block_unlink(Block *ths, SubBlock *sb) {
    SubBlock **st;
    SubBlock_set_allocated(sb);

    st = &Block_start(ths);
    if (*st == sb) {
        *st = sb->next;
    }
    if (*st == sb) {
        *st = 0;
        ths->max_size = 0;
    } else {
        sb->next->prev = sb->prev;
        sb->prev->next = sb->next;
    }
}

static void SubBlock_construct(SubBlock *ths, unsigned long size, Block *bp, int prev_alloc,
                               int this_alloc) {
    ths->block = (Block *)((unsigned long)bp | 1);
    ths->size = size;

    if (prev_alloc) {
        ths->size |= 4;
    }

    if (this_alloc) {
        ths->size |= 2;
        *(unsigned long *)((char *)ths + size) |= 4;
    } else {
        *(unsigned long *)((char *)ths + size - sizeof(unsigned long)) = size;
    }
}

static SubBlock *SubBlock_split(SubBlock *ths, unsigned long sz) {
    unsigned long origsize = SubBlock_size(ths);
    int isfree = SubBlock_is_free(ths);
    int isprevalloced = SubBlock_is_prev_allocated(ths);
    SubBlock *np = (SubBlock *)((char *)ths + sz);
    Block *bp = SubBlock_block(ths);

    SubBlock_construct(ths, sz, bp, isprevalloced, !isfree);
    SubBlock_construct(np, origsize - sz, bp, !isfree, !isfree);

    if (isfree) {
        np->next = ths->next;
        np->next->prev = np;
        np->prev = ths;
        ths->next = np;
    }

    return np;
}

static SubBlock *SubBlock_merge_prev(SubBlock *ths, SubBlock **start) {
    unsigned long prevsz;
    SubBlock *p;

    if (!SubBlock_is_prev_allocated(ths)) {
        prevsz = *(unsigned long *)((char *)ths - sizeof(unsigned long));
        if (prevsz & 2) {
            return ths;
        }

        p = (SubBlock *)((char *)ths - prevsz);
        SubBlock_set_size(p, prevsz + SubBlock_size(ths));

        if (*start == ths) {
            *start = (*start)->next;
        }

        ths->next->prev = ths->prev;
        ths->next->prev->next = ths->next;
        return p;
    }

    return ths;
}

static void SubBlock_merge_next(SubBlock *ths, SubBlock **start) {
    SubBlock *next;
    unsigned long this_size;

    next = (SubBlock *)((char *)ths + SubBlock_size(ths));

    if (SubBlock_is_free(next)) {
        this_size = SubBlock_size(ths) + SubBlock_size(next);
        SubBlock_set_size(ths, this_size);

        if (SubBlock_is_free(ths)) {
            *(unsigned long *)((char *)ths + this_size) &= ~4;
        } else {
            *(unsigned long *)((char *)ths + this_size) |= 4;
        }

        if (*start == next) {
            *start = (*start)->next;
        }
        if (*start == next) {
            *start = 0;
        }

        next->next->prev = next->prev;
        next->prev->next = next->next;
    }
}

static void link_block(MemPoolObj *pool, Block *bp) {
    if (pool->start != 0) {
        bp->prev = pool->start->prev;
        bp->prev->next = bp;
        bp->next = pool->start;
        pool->start->prev = bp;
        pool->start = bp;
    } else {
        pool->start = bp;
        bp->prev = bp;
        bp->next = bp;
    }
}

static Block *unlink_block(MemPoolObj *pool, Block *bp) {
    Block *result = bp->next;

    if (result == bp) {
        result = 0;
    }

    if (pool->start == bp) {
        pool->start = result;
    }

    if (result != 0) {
        result->prev = bp->prev;
        result->prev->next = result;
    }

    bp->next = 0;
    bp->prev = 0;
    return result;
}

Block *link_new_block(MemPoolObj *pool, unsigned long size) {
    Block *bp;

    size += sizeof(Block) + 8;
    size = align8(size);
    if (size < 0x10000) {
        size = 0x10000;
    }

    bp = __sys_alloc(size);
    if (bp == 0) {
        return 0;
    }

    Block_construct(bp, size);
    link_block(pool, bp);
    return bp;
}

void *allocate_from_var_pools(MemPoolObj *pool, unsigned long size) {
    Block *bp;
    SubBlock *ptr;

    size += 8;
    size = align8(size);
    if (size < 80) {
        size = 80;
    }

    bp = pool->start != 0 ? pool->start : link_new_block(pool, size);
    if (bp == 0) {
        return 0;
    }

    while (1) {
        if (size <= bp->max_size) {
            ptr = Block_subBlock(bp, size);
            if (ptr != 0) {
                pool->start = bp;
                break;
            }
        }

        bp = bp->next;
        if (bp == pool->start) {
            bp = link_new_block(pool, size);
            if (bp == 0) {
                return 0;
            }
            ptr = Block_subBlock(bp, size);
            break;
        }
    }

    return (char *)ptr + 8;
}

void *soft_allocate_from_var_pools(MemPoolObj *pool, unsigned long size, unsigned long *max_available) {
    Block *bp;
    SubBlock *ptr;

    size += 8;
    size = align8(size);
    if (size < 80) {
        size = 80;
    }

    *max_available = 0;
    bp = pool->start;
    if (bp == 0) {
        return 0;
    }

    while (1) {
        if (size <= bp->max_size) {
            ptr = Block_subBlock(bp, size);
            if (ptr != 0) {
                pool->start = bp;
                break;
            }
        }

        if (bp->max_size > 8 && *max_available < bp->max_size - 8) {
            *max_available = bp->max_size - 8;
        }

        bp = bp->next;
        if (bp == pool->start) {
            return 0;
        }
    }

    return (char *)ptr + 8;
}

#define Block_empty(ths)                                                                           \
    (_sb = (SubBlock *)((char *)(ths) + sizeof(Block))),                                           \
        SubBlock_is_free(_sb) && SubBlock_size(_sb) == Block_size(ths) - sizeof(Block) - 8

void deallocate_from_var_pools(MemPoolObj *pool, void *ptr) {
    SubBlock *sb = SubBlock_from_pointer(ptr);
    SubBlock *_sb;
    Block *bp = SubBlock_block(sb);

    Block_link(bp, sb);

    if (Block_empty(bp)) {
        unlink_block(pool, bp);
        __sys_free(bp);
    }
}

static void FixBlock_construct(FixBlock *ths, FixBlock *prev, FixBlock *next, unsigned long index,
                               FixSubBlock *chunk, unsigned long chunk_size) {
    unsigned long fix_sub_size;
    unsigned long n;
    char *p;
    unsigned long i;
    char *np;

    ths->prev = prev;
    ths->next = next;
    prev->next = ths;
    next->prev = ths;
    ths->client_size = fix_pool_sizes[index];

    fix_sub_size = fix_pool_sizes[index] + 4;
    n = chunk_size / fix_sub_size;
    p = (char *)chunk;

    for (i = 0; i < n - 1; i++) {
        np = p + fix_sub_size;
        FixSubBlock_construct((FixSubBlock *)p, ths, (FixSubBlock *)np);
        p = np;
    }

    FixSubBlock_construct((FixSubBlock *)p, ths, 0);
    ths->start = chunk;
    ths->n_allocated = 0;
}

static void init_pool_obj(MemPoolObj *pool) {
    memset(pool, 0, sizeof(MemPoolObj));
}

static MemPoolObj *get_malloc_pool(void) {
    if (!lbl_801A6DD8) {
        init_pool_obj(&lbl_801A3380);
        lbl_801A6DD8 = 1;
    }

    return &lbl_801A3380;
}

void *allocate_from_fixed_pools(MemPoolObj *pool, unsigned long size) {
    unsigned long i = 0;
    FixStart *fs;
    FixSubBlock *p;

    while (size > fix_pool_sizes[i]) {
        ++i;
    }

    fs = &pool->fix_start[i];

    if (fs->head == 0 || fs->head->start == 0) {
        char *b;
        unsigned long n;
        unsigned long nsave;
        unsigned long size_requested = 0x1000;
        unsigned long size_received;
        unsigned long msize;

        n = (size_requested - sizeof(FixBlock)) / (fix_pool_sizes[i] + 4);
        if (n > 256) {
            n = 256;
        }
        nsave = n;

        while (n >= 10) {
            size_requested = n * (fix_pool_sizes[i] + 4) + sizeof(FixBlock);
            b = soft_allocate_from_var_pools(pool, size_requested, &size_received);
            if (b != 0) {
                break;
            }
            if (size_received > sizeof(FixBlock)) {
                n = (size_received - sizeof(FixBlock)) / (fix_pool_sizes[i] + 4);
            } else {
                n = 0;
            }
        }

        if (b == 0 && n < nsave) {
            n = nsave;
            size_requested = n * (fix_pool_sizes[i] + 4) + sizeof(FixBlock);
            b = allocate_from_var_pools(pool, size_requested);
            if (b == 0) {
                return 0;
            }
        }

        msize = msize_inline(b);
        if (fs->head == 0) {
            fs->head = (FixBlock *)b;
            fs->tail = (FixBlock *)b;
        }

        FixBlock_construct((FixBlock *)b, fs->tail, fs->head, i,
                           (FixSubBlock *)(b + sizeof(FixBlock)), msize - sizeof(FixBlock));
        fs->head = (FixBlock *)b;
    }

    p = fs->head->start;
    fs->head->start = p->next;
    ++fs->head->n_allocated;

    if (fs->head->start == 0) {
        fs->head = fs->head->next;
        fs->tail = fs->tail->next;
    }

    return (char *)p + 4;
}

void deallocate_from_fixed_pools(MemPoolObj *pool, void *ptr, unsigned long size) {
    unsigned long i = 0;
    FixSubBlock *p;
    FixBlock *b;
    FixStart *fs;

    while (size > fix_pool_sizes[i]) {
        ++i;
    }

    fs = &pool->fix_start[i];
    p = FixSubBlock_from_pointer(ptr);
    b = p->block;

    if (b->start == 0 && fs->head != b) {
        if (fs->tail == b) {
            fs->head = fs->head->prev;
            fs->tail = fs->tail->prev;
        } else {
            b->prev->next = b->next;
            b->next->prev = b->prev;
            b->next = fs->head;
            b->prev = b->next->prev;
            b->prev->next = b;
            b->next->prev = b;
            fs->head = b;
        }
    }

    p->next = b->start;
    b->start = p;

    if (--b->n_allocated == 0) {
        if (fs->head == b) {
            fs->head = b->next;
        }
        if (fs->tail == b) {
            fs->tail = b->prev;
        }

        b->prev->next = b->next;
        b->next->prev = b->prev;

        if (fs->head == b) {
            fs->head = 0;
        }
        if (fs->tail == b) {
            fs->tail = 0;
        }

        deallocate_from_var_pools(pool, b);
    }
}

void *__pool_alloc(MemPoolObj *pool, unsigned long size) {
    void *ptr;
    MemPoolObj *pool_obj;

    if (size == 0) {
        return 0;
    }

    if (size > 0xFFFFFFFF - 48) {
        return 0;
    }

    pool_obj = pool;
    if (size <= 68) {
        ptr = allocate_from_fixed_pools(pool_obj, size);
    } else {
        ptr = allocate_from_var_pools(pool_obj, size);
    }

    return ptr;
}

void __pool_free(MemPoolObj *pool, void *ptr) {
    MemPoolObj *pool_obj;
    unsigned long size;

    if (ptr == 0) {
        return;
    }

    pool_obj = pool;
    size = msize_inline(ptr);

    if (size <= 68) {
        deallocate_from_fixed_pools(pool_obj, ptr, size);
    } else {
        deallocate_from_var_pools(pool_obj, ptr);
    }
}

void *malloc(unsigned long size) {
    void *ptr;

    __begin_critical_region(1);
    ptr = __pool_alloc(get_malloc_pool(), size);
    __end_critical_region(1);
    return ptr;
}

void free(void *ptr) {
    __begin_critical_region(1);
    __pool_free(get_malloc_pool(), ptr);
    __end_critical_region(1);
}
