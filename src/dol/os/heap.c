#include "types.h"
#include "dolphin/os/OSError.h"
#include "dolphin/os/OSAlloc.h"

/* A modified Dolphin SDK OSAlloc: the heap state can be switched between eight saved contexts. */

#define ALIGNMENT 32

#define InRange(cell, arenaStart, arenaEnd) ((uintptr_t)arenaStart <= (uintptr_t)cell) && ((uintptr_t)cell < (uintptr_t)arenaEnd)
#define OFFSET(n, a) (((uintptr_t)(n)) & ((a) - 1))

typedef struct Cell {
    struct Cell *prev;
    struct Cell *next;
    long size;
    u8 pad_C[0x14];
} Cell;

#define HEADERSIZE ((sizeof(Cell) + ALIGNMENT - 1) & ~(ALIGNMENT - 1))
#define MINOBJSIZE (HEADERSIZE + ALIGNMENT)

typedef struct HeapDesc {
    long size;
    Cell *free;
    Cell *allocated;
} HeapDesc;

typedef struct HeapContext {
    int currHeap;
    HeapDesc *heapArray;
    int numHeaps;
    void *arenaStart;
    void *arenaEnd;
} HeapContext;

volatile OSHeapHandle __OSCurrHeap = -1; /* __OSCurrHeap */
HeapContext HeapContexts[8]; /* saved heap contexts */
HeapContext DisplacedHeapContext;    /* the state a context switch displaced */
HeapDesc *HeapArray;
int NumHeaps;
void *ArenaStart;
void *ArenaEnd;
int sub_heap_active;
int HeapContextIndex;

#define CurrHeap __OSCurrHeap

void *OSAllocFromHeapFileLine(int heap, u32 size, const char *file, int line);
void OSFreeToHeapFileLine(int heap, void *ptr, const char *file, int line);
long OSResizeAllocFileLine(void *ptr, u32 size, const char *file, int line);
void OSInitHeapContexts(void *arena);
void OSEnterHeapContext(int heap);
void OSLeaveHeapContext(void);
int __OSCreateHeap(void *start, void *end);

void *OSAllocFromHeap(int heap, u32 size) {
    return OSAllocFromHeapFileLine(heap, size, "", 0);
}

void OSFreeToHeap(int heap, void *ptr) {
    OSFreeToHeapFileLine(heap, ptr, "", 0);
}

int OSSetCurrentHeap(int heap) {
    int prev;

    OSEnterHeapContext(heap);
    prev = CurrHeap;
    CurrHeap = heap;
    OSLeaveHeapContext();
    return prev;
}

void *OSInitAlloc(void *arenaStart, void *arenaEnd, int maxHeaps) {
    u32 arraySize;
    int i;
    HeapDesc *hd;
    u8 *end;
    void *start;

    arraySize = maxHeaps * sizeof(HeapDesc);
    HeapArray = arenaStart;
    NumHeaps = maxHeaps;
    for (i = 0; i < NumHeaps; i++) {
        hd = &HeapArray[i];
        hd->size = -1;
        hd->free = hd->allocated = NULL;
    }
    end = (u8 *)HeapArray + arraySize;
    ArenaEnd = (void *)((uintptr_t)arenaEnd & ~(ALIGNMENT - 1));
    CurrHeap = -1;
    start = (void *)(((uintptr_t)end + ALIGNMENT - 1) & ~(ALIGNMENT - 1));
    ArenaStart = start;
    OSInitHeapContexts(end);
    return start;
}

int OSCreateHeap(void *start, void *end) {
    sub_heap_active = 0;
    return __OSCreateHeap(start, end);
}

int OSCreateSubHeap(void *start, void *end) {
    sub_heap_active = 1;
    return __OSCreateHeap(start, end);
}

int __OSCreateHeap(void *start, void *end) {
    int heap;
    HeapDesc *hd;
    Cell *cell;

    OSEnterHeapContext((int)start);
    start = (void *)(((uintptr_t)start + ALIGNMENT - 1) & ~(ALIGNMENT - 1));
    end = (void *)((uintptr_t)end & ~(ALIGNMENT - 1));
    hd = HeapArray;
    heap = 0;
    while (heap < NumHeaps) {
        if (hd->size < 0) {
            hd->size = (u8 *)end - (u8 *)start;
            cell = (Cell *)start;
            cell->prev = NULL;
            cell->next = NULL;
            cell->size = hd->size;
            hd->free = cell;
            hd->allocated = NULL;
            OSLeaveHeapContext();
            return heap;
        }
        hd++;
        heap++;
    }
    OSLeaveHeapContext();
    return -1;
}

void OSDestroyHeap(int heap) {
    OSEnterHeapContext(heap);
    HeapArray[heap].size = -1;
    OSLeaveHeapContext();
}

#define CHECK(line, condition)                                          \
    if (!(condition)) {                                                 \
        OSReport("OSCheckHeap: Failed " #condition " in %d", line);     \
        OSLeaveHeapContext();                                                  \
        return -1;                                                      \
    }

long OSCheckHeap(int heap) {
    HeapDesc *hd;
    Cell *cell;
    long atotal = 0;
    long ftotal = 0;
    long free = 0;
    long total;

    OSEnterHeapContext(heap);
    CHECK(0x350, HeapArray);
    CHECK(0x351, 0 <= heap && heap < NumHeaps);

    hd = &HeapArray[heap];
    CHECK(0x354, 0 <= hd->size);

    CHECK(0x356, hd->allocated == NULL || hd->allocated->prev == NULL);

    for (cell = hd->allocated; cell; cell = cell->next) {
        CHECK(0x359, InRange(cell, ArenaStart, ArenaEnd));
        CHECK(0x35A, OFFSET(cell, ALIGNMENT) == 0);
        CHECK(0x35B, cell->next == NULL || cell->next->prev == cell);
        CHECK(0x35C, MINOBJSIZE <= cell->size);
        CHECK(0x35D, OFFSET(cell->size, ALIGNMENT) == 0);

        atotal += cell->size;
        CHECK(0x360, 0 < atotal && atotal <= hd->size);
    }

    CHECK(0x368, hd->free == NULL || hd->free->prev == NULL);

    for (cell = hd->free; cell; cell = cell->next) {
        CHECK(0x36B, InRange(cell, ArenaStart, ArenaEnd));
        CHECK(0x36C, OFFSET(cell, ALIGNMENT) == 0);
        CHECK(0x36D, cell->next == NULL || cell->next->prev == cell);
        CHECK(0x36E, MINOBJSIZE <= cell->size);
        CHECK(0x36F, OFFSET(cell->size, ALIGNMENT) == 0);
        CHECK(0x370, cell->next == NULL || (char*) cell + cell->size < (char*) cell->next);

        ftotal += cell->size;
        free += cell->size - sizeof(Cell);
        CHECK(0x374, 0 < ftotal && ftotal <= hd->size);
    }

    total = ftotal + atotal;
    CHECK(0x37C, total == hd->size);

    OSLeaveHeapContext();
    return free;
}

void OSInitHeapContexts(void *arena) {
    HeapContext *context;
    int i;

    for (i = 0, context = HeapContexts; i < 8; i++, context++) {
        context->currHeap = -1;
        context->heapArray = NULL;
        context->numHeaps = 0;
        context->arenaStart = NULL;
        context->arenaEnd = NULL;
    }
    HeapContextIndex = -1;
}

void OSEnterHeapContext(int heap) {
    if (HeapContextIndex != -1) {
        DisplacedHeapContext.currHeap = CurrHeap;
        DisplacedHeapContext.heapArray = HeapArray;
        DisplacedHeapContext.numHeaps = NumHeaps;
        DisplacedHeapContext.arenaStart = ArenaStart;
        DisplacedHeapContext.arenaEnd = ArenaEnd;
        CurrHeap = HeapContexts[HeapContextIndex].currHeap;
        HeapArray = HeapContexts[HeapContextIndex].heapArray;
        NumHeaps = HeapContexts[HeapContextIndex].numHeaps;
        ArenaStart = HeapContexts[HeapContextIndex].arenaStart;
        ArenaEnd = HeapContexts[HeapContextIndex].arenaEnd;
    }
}

void OSLeaveHeapContext(void) {
    if (HeapContextIndex != -1) {
        HeapContexts[HeapContextIndex].currHeap = CurrHeap;
        HeapContexts[HeapContextIndex].heapArray = HeapArray;
        HeapContexts[HeapContextIndex].numHeaps = NumHeaps;
        HeapContexts[HeapContextIndex].arenaStart = ArenaStart;
        HeapContexts[HeapContextIndex].arenaEnd = ArenaEnd;
        CurrHeap = DisplacedHeapContext.currHeap;
        HeapArray = DisplacedHeapContext.heapArray;
        NumHeaps = DisplacedHeapContext.numHeaps;
        ArenaStart = DisplacedHeapContext.arenaStart;
        ArenaEnd = DisplacedHeapContext.arenaEnd;
    }
}

HeapDesc *OSGetHeapDesc(int heap) {
    HeapDesc *hd;

    OSEnterHeapContext(heap);
    if (heap < 0 || heap >= NumHeaps) {
        OSLeaveHeapContext();
        return NULL;
    }
    hd = &HeapArray[heap];
    if (hd->size < 0) {
        OSLeaveHeapContext();
        return NULL;
    }
    OSLeaveHeapContext();
    return hd;
}

static inline Cell *DLAddFront(Cell *list, Cell *cell) {
    cell->next = list;
    cell->prev = NULL;
    if (list != NULL) {
        list->prev = cell;
    }
    return cell;
}

static inline Cell *DLExtract(Cell *list, Cell *cell) {
    if (cell->next != NULL) {
        cell->next->prev = cell->prev;
    }
    if (cell->prev == NULL) {
        list = cell->next;
    } else {
        cell->prev->next = cell->next;
    }
    return list;
}

static inline Cell *DLInsert(Cell *list, Cell *cell) {
    Cell *prev;
    Cell *next;

    for (next = list, prev = NULL; next != NULL; prev = next, next = next->next) {
        if (cell <= next) {
            break;
        }
    }
    cell->next = next;
    cell->prev = prev;
    if (next != NULL) {
        next->prev = cell;
        if ((u8 *)cell + cell->size == (u8 *)next) {
            cell->size += next->size;
            next = next->next;
            cell->next = next;
            if (next != NULL) {
                next->prev = cell;
            }
        }
    }
    if (prev != NULL) {
        prev->next = cell;
        if ((u8 *)prev + prev->size == (u8 *)cell) {
            prev->size += cell->size;
            prev->next = next;
            if (next != NULL) {
                next->prev = prev;
            }
        }
        return list;
    }
    return cell;
}

void *OSAllocFromHeapFileLine(int heap, u32 size, const char *file, int line) {
    HeapDesc *hd;
    Cell *cell;
    Cell *newCell;
    long allocSize;
    long leftoverSize;

    OSEnterHeapContext(heap);
    hd = &HeapArray[heap];
    allocSize = size + HEADERSIZE + ALIGNMENT - 1;
    allocSize &= ~(ALIGNMENT - 1);
    for (cell = hd->free; cell != NULL; cell = cell->next) {
        if (allocSize <= cell->size) {
            break;
        }
    }
    if (cell == NULL) {
        OSLeaveHeapContext();
        return NULL;
    }
    leftoverSize = cell->size - allocSize;
    if (leftoverSize < MINOBJSIZE) {
        hd->free = DLExtract(hd->free, cell);
    } else {
        cell->size = allocSize;
        newCell = (Cell *)((u8 *)cell + allocSize);
        newCell->size = leftoverSize;
        newCell->prev = cell->prev;
        newCell->next = cell->next;
        if (newCell->next != NULL) {
            newCell->next->prev = newCell;
        }
        if (newCell->prev != NULL) {
            newCell->prev->next = newCell;
        } else {
            hd->free = newCell;
        }
    }
    hd->allocated = DLAddFront(hd->allocated, cell);
    OSLeaveHeapContext();
    return (u8 *)cell + HEADERSIZE;
}

void OSFreeToHeapFileLine(int heap, void *ptr, const char *file, int line) {
    HeapDesc *hd;
    Cell *cell;

    OSEnterHeapContext(heap);
    cell = (Cell *)((u8 *)ptr - HEADERSIZE);
    hd = &HeapArray[heap];
    hd->allocated = DLExtract(hd->allocated, cell);
    hd->free = DLInsert(hd->free, cell);
    OSLeaveHeapContext();
}

long OSResizeAlloc(void *ptr, u32 size) {
    return OSResizeAllocFileLine(ptr, size, "", 0);
}

static inline u32 find_block(u32 link, uintptr_t address) {
    while (link) {
        if (link == address) return link;
        link = *(u32 *)(link + 4);
    }
    return 0;
}

long OSResizeAllocFileLine(void *ptr, u32 size, const char *file, int line) {
    uintptr_t address = (uintptr_t)ptr;
    u32 heap;
    u32 hdOffset, adjacentFree, allocHead, newAllocHead, allocNext, allocPrev, oldFreeHead, mergedNext, blockSize, mergedSize, restNext, restPrev, allocatedHead;
    uintptr_t freePrev, freeHead, cellSize, freeNext, newSize, rest, hd, cell, leftoverSize, blockEnd, cellEnd;
    heap = CurrHeap;
    OSEnterHeapContext(0);
    hdOffset = heap * 12;
    cell = address - 32;
    cellSize = *(u32 *)(cell + 8);
    hd = (u32)HeapArray + hdOffset;
    cellEnd = cell + cellSize;
    adjacentFree = find_block(*(u32 *)(hd + 4), cellEnd);
    if (!adjacentFree && cellSize <= size + 64) return 0;
    allocNext = *(u32 *)(cell + 4);
    allocHead = *(u32 *)(hd + 8);
    if (allocNext != 0) {
        *(u32 *)allocNext = *(u32 *)cell;
    }
    allocPrev = *(u32 *)cell;
    newAllocHead = allocHead;
    if (allocPrev == 0) {
        newAllocHead = *(u32 *)(cell + 4);
    } else {
        *(u32 *)(allocPrev + 4) = *(u32 *)(cell + 4);
    }
    *(u32 *)(hd + 8) = newAllocHead;
    freeHead = *(u32 *)(hd + 4);
    freeNext = freeHead;
    freePrev = 0;
    while (freeNext != 0) {
        if (cell <= freeNext) break;
        freePrev = freeNext;
        freeNext = *(u32 *)(freeNext + 4);
    }
    oldFreeHead = freeHead;
    *(u32 *)(cell + 4) = freeNext;
    *(u32 *)cell = freePrev;
    mergedNext = freeNext;
    if (freeNext != 0) {
        *(u32 *)mergedNext = cell;
        blockSize = *(u32 *)(cell + 8);
        blockEnd = cell + blockSize;
        if (blockEnd == mergedNext) {
            *(u32 *)(cell + 8) = blockSize + *(u32 *)(mergedNext + 8);
            mergedNext = *(u32 *)(mergedNext + 4);
            *(u32 *)(cell + 4) = mergedNext;
            if (mergedNext != 0) *(u32 *)mergedNext = cell;
        }
    }
    freeHead = oldFreeHead;
    if (freePrev != 0) {
        *(u32 *)(freePrev + 4) = cell;
        blockSize = *(u32 *)(freePrev + 8);
        blockEnd = freePrev + blockSize;
        if (blockEnd == cell) {
            *(u32 *)(freePrev + 8) = blockSize + *(u32 *)(cell + 8);
            *(u32 *)(freePrev + 4) = mergedNext;
            if (mergedNext != 0) *(u32 *)mergedNext = freePrev;
        }
    } else {
        freeHead = cell;
    }
    *(u32 *)(hd + 4) = freeHead;
    newSize = (size + 63) & ~31;
    rest = cell + newSize;
    leftoverSize = cellSize - newSize;
    mergedSize = *(u32 *)(cell + 8);
    *(u32 *)(cell + 8) = newSize;
    *(u32 *)(rest + 8) = mergedSize - newSize;
    *(u32 *)rest = *(u32 *)cell;
    *(u32 *)(rest + 4) = *(u32 *)(cell + 4);
    restNext = *(u32 *)(rest + 4);
    if (restNext != 0) *(u32 *)restNext = rest;
    restPrev = *(u32 *)rest;
    if (restPrev != 0) *(u32 *)(restPrev + 4) = rest;
    else *(u32 *)(hd + 4) = rest;
    allocatedHead = *(u32 *)(hd + 8);
    *(u32 *)(cell + 4) = allocatedHead;
    *(u32 *)cell = 0;
    if (allocatedHead != 0) *(u32 *)allocatedHead = cell;
    *(u32 *)(hd + 8) = cell;
    if (HeapContextIndex != -1) {
        HeapContexts[HeapContextIndex].currHeap = __OSCurrHeap;
        HeapContexts[HeapContextIndex].heapArray = HeapArray;
        HeapContexts[HeapContextIndex].numHeaps = NumHeaps;
        HeapContexts[HeapContextIndex].arenaStart = (void *)ArenaStart;
        HeapContexts[HeapContextIndex].arenaEnd = (void *)ArenaEnd;
        __OSCurrHeap = DisplacedHeapContext.currHeap;
        HeapArray = DisplacedHeapContext.heapArray;
        NumHeaps = DisplacedHeapContext.numHeaps;
        ArenaStart = DisplacedHeapContext.arenaStart;
        ArenaEnd = DisplacedHeapContext.arenaEnd;
    }
    return -leftoverSize;
}


long OSGetHeapSize(int heap) {
    return HeapArray[heap].size;
}

long OSGetAllocCellSize(void *ptr) {
    return ((Cell *)((u8 *)ptr - HEADERSIZE))->size;
}

/* Messages of functions the linker removed (OSDumpHeap and an allocation check). */
char os_heap_str_dump_heap_header[] = "\nOSDumpHeap(%d):\n";
char os_heap_str_inactive[] = "--------Inactive\n";
char os_heap_str_column_header[] = "addr\tsize\t\tend\tprev\tnext\n";
char os_heap_str_allocated[] = "--------Allocated\n";
char os_heap_str_cell_format[] = "%x\t%d\t%x\t%x\t%x\n";
char os_heap_str_free[] = "--------Free\n";
char os_heap_str_not_allocate_block[] = "Not allocate heap block.";
