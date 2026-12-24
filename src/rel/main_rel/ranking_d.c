#include "types.h"
#include "game/save_data.h"
#include "rel/main_rel/load_api.h"
#include "dol/mem_util.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/ranking.h"

extern void background_draw_common(void);
extern void bitmap_cache_setup(int index, int flag);
extern void background_update_common(void);


extern s16 bitmap_cache_touch(s16 value, BitmapCache *entry);
extern void bitmap_free_keep_heap(s32 value);
extern void bitmap_load_to_heap(s32 index, u32 heap_id);
extern void background_init_common(void);

extern s32 bitmap_cache_of_ctgr[0xBC];



s32 bitmap_cache_of_ctgr[0xBC] __attribute__((aligned(8)));

// ids of the images in bmp_cardt.arc
const u16 bitmap_cache_cardt_image_ids[44] = {
    0x0021U, 0x002BU, 0x000FU, 0x0015U, 0x000EU, 0x002CU, 0x0006U, 0x000CU, 0x0011U, 0x0017U, 0x001BU, 0x0027U, 0x000AU, 0x0004U, 0x0007U, 0x0026U, 0x0010U, 0x0014U, 0x0023U, 0x0016U, 0x001FU, 0x0029U, 0x001CU, 0x002AU, 0x0013U, 0x002DU, 0x001AU, 0x0019U, 0x0008U, 0x0005U, 0x000BU, 0x000DU, 0x0024U, 0x001DU, 0x0018U, 0x0028U, 0x0025U, 0x001EU, 0x0012U, 0x0022U, 0x0020U, 0x0009U, 0xFFFFU, 0x0000U
};
const u16 bitmap_cache_carname_image_ids[42] = {
    0x004AU, 0x0054U, 0x0038U, 0x003EU, 0x0037U, 0x0055U, 0x0030U, 0x0035U, 0x003AU, 0x0040U, 0x0044U, 0x0050U, 0x0033U, 0x002EU, 0x0031U, 0x004FU, 0x0039U, 0x003DU, 0x004CU, 0x003FU, 0x0048U, 0x0052U, 0x0045U, 0x0053U, 0x003CU, 0x0056U, 0x0043U, 0x0042U, 0x0032U, 0x002FU, 0x0034U, 0x0036U, 0x004DU, 0x0046U, 0x0041U, 0x0051U, 0x004EU, 0x0047U, 0x003BU, 0x004BU, 0x0049U, 0xFFFFU
};
const u16 bitmap_cache_stg_image_ids[14] = {
    0x00B5U, 0x00B6U, 0x00ADU, 0x00B3U, 0x00B8U, 0x00B2U, 0x00B1U, 0x00AEU, 0x00B4U, 0x00B9U, 0x00B0U, 0x00AFU, 0x00B7U, 0xFFFFU
};

BitmapCache bitmap_caches[4] = {
    { NULL, NULL, {0}, 0, 0, 0, {0}, 0, 0, 0 },
    { "/bmp/bmp_cardt.arc", (s16 *)bitmap_cache_cardt_image_ids, {0}, 0, 0, 1, {0}, 2, 0, 0 },
    { "/bmp/bmp_carname.arc", (s16 *)bitmap_cache_carname_image_ids, {0}, 0, 0, 4, {0}, 2, 0, 0 },
    { "/bmp/bmp_stg.arc", (s16 *)bitmap_cache_stg_image_ids, {0}, 0, 0, 1, {0}, 2, 0, 0 },
};

void bitmap_cache_open(int index, int flag) {
    BitmapCache *entry;

    entry = &bitmap_caches[index];
    entry->heap_id = entry->default_heap_id;
    bitmap_cache_setup(index, flag);
}

void bitmap_cache_open_in_heap(int index, int flag, int heap_id) {
    BitmapCache *entry;

    entry = &bitmap_caches[index];
    entry->heap_id = heap_id;
    bitmap_cache_setup(index, flag);
}

void bitmap_cache_setup(int index, int flag) {
    BitmapCache *entry;
    s16 value;
    int i;

    entry = &bitmap_caches[index];
    if (entry->limit >= 0x10) {
        OSReport("max_ctgr is revised because it's too large. \n");
    }

    if (flag != 0) {
        load_queue_file(entry->path, 6);
    } else {
        load_queue_file(entry->path, 5);
    }

    for (i = 0;; i++) {
        value = entry->ids[i];
        if (value == -1) {
            break;
        }
        bitmap_cache_of_ctgr[value] = index;
    }

    mem_util_set(entry->queue, 0, sizeof(entry->queue));
    entry->head = 1;
    entry->tail = 0;
    entry->locks_files = flag;
}

int bitmap_cache_load(int id) {
    s16 index;
    s16 count;
    int value;
    BitmapCache *entry;

    index = ((id >> 8) & 0xffff);
    if (bitmap_cache_of_ctgr[index] != 0) {
        entry = &bitmap_caches[bitmap_cache_of_ctgr[index]];
        count = entry->head;
        count = entry->tail - count + 1;
        if (count < 0) {
            count = count + 0x10;
        }

        if (bitmap_records[index].loaded != 0) {
            bitmap_cache_touch(index, entry);
        } else {
            if (count >= entry->limit) {
                bitmap_free_keep_heap(entry->queue[entry->head]);
                value = entry->head + 1;
                entry->head = value > 0xf ? 0 : (value < 0 ? 0xf : value);
            }

            value = entry->tail + 1;
            entry->tail = value > 0xf ? 0 : (value < 0 ? 0xf : value);
            entry->queue[entry->tail] = index;
            bitmap_load_to_heap(entry->queue[entry->tail], entry->heap_id);
        }
    } else {
        return 0;
    }
    return 1;
}

#include "rel/main_rel/bitmap_resource.h"
#include "game/rand.h"

#include "game/game_main.h"
extern s32 load_unlock_file(void *object);

void bitmap_cache_close(int index) {
    BitmapCache *entry;
    int i;
    int count;

    entry = &bitmap_caches[index];
    i = 0;
    while (entry->tail + 1 != entry->head &&
           (entry->tail != 0xf || entry->head != 0)) {
        bitmap_free_keep_heap(entry->queue[entry->head]);
        entry->head = entry->head + 1 > 0xf ? 0
                      : (entry->head + 1 < 0 ? 0xf : entry->head + 1);
        if (++i > 0x10) {
            break;
        }
    }

    if (entry->locks_files != 0) {
        count = 0;
        for (i = 0;; i++) {
            if (entry->ids[i] == -1) {
                break;
            }
            if ((s8)load_unlock_file(bitmap_records[entry->ids[i]].paths[main_language]) != 0) {
                bitmap_cache_of_ctgr[entry->ids[i]] = count;
            }
        }
    }
}

s16 bitmap_cache_touch(s16 value, BitmapCache *entry) {
    s16 start = entry->head;
    int count = 0;
    int found = 0;
    int next;
    s16 pos;

    while (entry->tail + 1 != start && (entry->tail != 15 || start != 0)) {
        next = start + 1;
        pos = next > 15 ? 0 : (next < 0 ? 15 : next);

        if (value == entry->queue[start]) {
            found = 1;
        }
        if (found) {
            entry->queue[start] = entry->queue[pos];
        }
        start = pos;

        count++;
        if (count > 16) {
            start = -1;
            break;
        }
    }

    entry->queue[entry->tail] = value;
    return start;
}

struct PasswordFields {
    u8 pad_0[0x34];
    u32 time_ms;
    u8 pad_38[0x1];
    u8 car;
    u8 body;
    u8 cockpit;
    u8 booster;
    u8 course_id;
    u8 balance;
};
extern s16 parts_get_count_of_kind(s16);

void password_set_data(s32 time_ms, u8 car, u8 body, u8 cockpit, u8 booster, u8 balance, u8 course_id, const void *name, u64 player_id, u8 use_ax_car_number) {
    s32 i;

    mem_util_copy(&password_data, name, 0x10);

    for (i = 0; i < 0x10; i += 2) {
        if (*((u8 *)(&password_data) + i) == 0) {
            s32 j;
            s32 t = i + 1;
            for (j = t; j < 0x10; j++) {
                *(u8 *)((u8 *)(&password_data) + j) = 0;
            }
            break;
        }
    }

    ((struct PasswordFields *)&password_data)->pad_38[0] = use_ax_car_number;
    password_data.player_id_low = (u32)player_id;
    password_data.player_id_high = (u32)(player_id >> 32);
    ((struct PasswordFields *)&password_data)->time_ms = time_ms & 0x3FFFF;
    ((struct PasswordFields *)&password_data)->car = car;
    ((struct PasswordFields *)&password_data)->course_id = course_id;
    ((struct PasswordFields *)&password_data)->balance = (0.0999000967f * balance);

    if (car >= 0x29U) {
        if (body < parts_get_count_of_kind(0)) {
            ((struct PasswordFields *)&password_data)->body = body;
        } else {
            ((struct PasswordFields *)&password_data)->body = 0;
        }
        if (cockpit < parts_get_count_of_kind(1)) {
            ((struct PasswordFields *)&password_data)->cockpit = cockpit;
        } else {
            ((struct PasswordFields *)&password_data)->cockpit = 0;
        }
        if (booster < parts_get_count_of_kind(2)) {
            ((struct PasswordFields *)&password_data)->booster = booster;
            return;
        }
        ((struct PasswordFields *)&password_data)->booster = 0;
    }
}

extern u32 game_rand_seed;
extern u8 ax_get_car_number(u8);

static inline void password_seed_rand(u32 seed) {
    game_rand_seed = seed ^ 0xCAE87FB5;
}

#define DIGIT(field, divisor) password_data.field = (scrambled_payload / (divisor)) % 10 + '0'

void password_encode(void) {
    u8 ax_car_number;
    u64 payload, player_id, checksum, i;
    u8 name_byte;
    s32 roll;
    u64 scrambled_payload;

    if (password_data.use_ax_car_number != 0) {
        ax_car_number = ax_get_car_number(password_data.car);
    } else {
        ax_car_number = 0;
    }
    if (password_data.car >= 41) {
        player_id = ((u64)password_data.player_id_high << 32) | password_data.player_id_low;
        payload = password_data.time_ms + ((u64)password_data.body << 18) +
              ((u64)password_data.cockpit << 23) +
              ((u64)password_data.booster << 28) +
              ((u64)password_data.balance << 33);
        checksum = (player_id & 1023) + ((player_id >> 10) & 1023) + ((player_id >> 20) & 1023) +
              ((player_id >> 30) & 1023) + ((player_id >> 40) & 1023) +
              ((player_id >> 50) & 1023) + ((player_id >> 60) & 1023);
        for (i = 0; i < 16; i++) {
            name_byte = (&password_data.name)[i];
            checksum += name_byte;
            checksum += name_byte & (((i + 1) * 6505) & 1023);
        }
        checksum += password_data.course_id * 19;
        checksum += (payload & 4095) + ((payload >> 12) & 4095) +
               ((payload >> 24) & 4095) + ((payload >> 36) & 4095);
        for (i = 0; i < 29; i += 3) {
            checksum += 1 << ((payload >> i) & 7);
        }
        payload += (checksum & 4095) << 37;
        password_seed_rand(payload & 255);
        roll = rand15();
        scrambled_payload = payload + (((u64)roll * 0x31AFD498DULL) & ~255ULL);
        DIGIT(password_char0, 100000000000000ULL);
        DIGIT(password_char5, 10000000000000ULL);
        DIGIT(password_char10, 1000000000000ULL);
        password_data.password_char3 = '-';
        DIGIT(password_char1, 100000000000ULL);
        DIGIT(password_char6, 10000000000ULL);
        DIGIT(password_char11, 1000000000ULL);
        DIGIT(password_char15, 100000000ULL);
        password_data.password_char8 = '-';
        DIGIT(password_char2, 10000000ULL);
        DIGIT(password_char7, 1000000ULL);
        DIGIT(password_char12, 100000ULL);
        DIGIT(password_char16, 10000ULL);
        password_data.password_char13 = '-';
        DIGIT(password_char4, 1000ULL);
        DIGIT(password_char9, 100ULL);
        DIGIT(password_char14, 10ULL);
        password_data.password_char17 = scrambled_payload % 10 + '0';
        password_data.password_char18 = 0;
    } else if (ax_car_number != 0) {
        player_id = password_data.player_id_high;
        player_id <<= 32;
        player_id |= password_data.player_id_low;
        payload = password_data.time_ms + (ax_car_number << 18) + (password_data.balance << 22);
        checksum = (player_id & 1023) + ((player_id >> 10) & 1023) + ((player_id >> 20) & 1023) +
              ((player_id >> 30) & 1023) + ((player_id >> 40) & 1023) +
              ((player_id >> 50) & 1023) + ((player_id >> 60) & 1023);
        for (i = 0; i < 16; i++) {
            name_byte = (&password_data.name)[i];
            checksum += name_byte;
            checksum += name_byte & (((i + 1) * 6505) & 1023);
        }
        checksum += password_data.course_id * 19;
        checksum += (payload & 1023) + ((payload >> 10) & 1023) +
               ((payload >> 20) & 1023) + ((payload >> 30) & 1023);
        for (i = 0; i < 29; i += 3) {
            checksum += 1 << ((payload >> i) & 7);
        }
        payload += (u64)((s32)checksum & 1023) << 26;
        password_seed_rand(payload & 255);
        roll = rand15();
        scrambled_payload = payload + (((u64)roll * 0xE90EDULL) & ~255ULL);
        DIGIT(password_char0, 10000000000ULL);
        DIGIT(password_char4, 1000000000ULL);
        DIGIT(password_char7, 100000000ULL);
        password_data.password_char3 = '-';
        DIGIT(password_char1, 10000000ULL);
        DIGIT(password_char5, 1000000ULL);
        DIGIT(password_char9, 100000ULL);
        DIGIT(password_char11, 10000ULL);
        password_data.password_char8 = '-';
        DIGIT(password_char2, 1000ULL);
        DIGIT(password_char6, 100ULL);
        DIGIT(password_char10, 10ULL);
        password_data.password_char12 = scrambled_payload % 10 + '0';
        password_data.password_char13 = 0;
    } else {
        player_id = password_data.player_id_high;
        player_id <<= 32;
        player_id |= password_data.player_id_low;
        payload = password_data.time_ms + (password_data.car << 18) + (password_data.balance << 24);
        checksum = (player_id & 1023) + ((player_id >> 10) & 1023) + ((player_id >> 20) & 1023) +
              ((player_id >> 30) & 1023) + ((player_id >> 40) & 1023) +
              ((player_id >> 50) & 1023) + ((player_id >> 60) & 1023);
        for (i = 0; i < 16; i++) {
            name_byte = (&password_data.name)[i];
            checksum += name_byte;
            checksum += name_byte & (((i + 1) * 6505) & 1023);
        }
        checksum += password_data.course_id * 19;
        checksum += (payload & 2047) + ((payload >> 11) & 2047) +
               ((payload >> 22) & 2047) + ((payload >> 33) & 2047) +
               ((payload >> 44) & 2047) + ((payload >> 55) & 2047);
        for (i = 0; i < 29; i += 3) {
            checksum += 1 << ((payload >> i) & 7);
        }
        payload += (u64)((s32)checksum & 2047) << 28;
        password_seed_rand(payload & 255);
        roll = rand15();
        scrambled_payload = payload + (((u64)roll * 0xD1A94AULL) & ~255ULL);
        DIGIT(password_char0, 100000000000ULL);
        DIGIT(password_char3, 10000000000ULL);
        DIGIT(password_char7, 1000000000ULL);
        DIGIT(password_char11, 100000000ULL);
        password_data.password_char4 = '-';
        DIGIT(password_char1, 10000000ULL);
        DIGIT(password_char5, 1000000ULL);
        DIGIT(password_char8, 100000ULL);
        DIGIT(password_char12, 10000ULL);
        password_data.password_char9 = '-';
        DIGIT(password_char2, 1000ULL);
        DIGIT(password_char6, 100ULL);
        DIGIT(password_char10, 10ULL);
        password_data.password_char13 = scrambled_payload % 10 + '0';
        password_data.password_char14 = 0;
    }
}

u8 *password_get_string(void) {
    return &password_data.password_char0;
}

extern u32 memcard_get_save_timestamp(void);
extern u32 password_get_console_hash(void);

static inline void password_set_rand_seed(u32 value) {
    ((u32 *)&game_rand_seed)[0] = value;
}
static inline u64 password_make_raw_player_id(void) {
    u32 timestamp_or_hash = memcard_get_save_timestamp();
    u8 name_byte = memcard_game_data.name[1];
    u64 id_high = timestamp_or_hash & 0x3FFFFFFULL;
    id_high += (u64)(name_byte & 0x3F) << 26;
    timestamp_or_hash = password_get_console_hash();
    return (id_high << 32) + timestamp_or_hash;
}

u64 password_make_player_id(void) {
    u64 player_id;
    u64 i;
    u64 scramble;
    u64 digit_key;
    u32 seed;
    s32 rand_a, rand_b, rand_c;
    u8 *digit;
    player_id = password_make_raw_player_id();
    seed = ((u32)(((player_id >> 32) & 3) +
                      ((player_id & 0x2000ULL) >> 11) +
                      ((player_id & 0x100000ULL) >> 17)) & 0xFF) ^ 0xCAE87FB5;
    password_set_rand_seed(seed);
    scramble = rand15();
    for (i = 0; i < 64; i += 1) {
        if (i != 13 && i != 20 && (i - 32) > 1) {
            u64 bit = (player_id >> i) & 1;
            u64 bit_mask;
            bit += (scramble % (i + 11)) & 1;
            bit_mask = 1ULL << i;
            player_id &= ~bit_mask;
            if (bit & 1) {
                player_id |= bit_mask;
            }
        }
    }
    password_data.player_id_char0 = 0x30 + (player_id / 1ULL) % 10;
    password_data.player_id_char1 = 0x30 + (player_id / 10ULL) % 10;
    password_data.player_id_char2 = 0x30 + (player_id / 100ULL) % 10;
    password_data.player_id_char3 = 0x30 + (player_id / 1000ULL) % 10;
    password_data.player_id_char4 = 45;
    password_data.player_id_char5 = 0x30 + (player_id / 10000ULL) % 10;
    password_data.player_id_char6 = 0x30 + (player_id / 100000ULL) % 10;
    password_data.player_id_char7 = 0x30 + (player_id / 1000000ULL) % 10;
    password_data.player_id_char8 = 0x30 + (player_id / 10000000ULL) % 10;
    password_data.player_id_char9 = 45;
    password_data.player_id_char10 = 0x30 + (player_id / 100000000ULL) % 10;
    password_data.player_id_char11 = 0x30 + (player_id / 1000000000ULL) % 10;
    password_data.player_id_char12 = 0x30 + (player_id / 10000000000ULL) % 10;
    password_data.player_id_char13 = 0x30 + (player_id / 100000000000ULL) % 10;
    password_data.player_id_char14 = 45;
    password_data.player_id_char15 = 0x30 + (player_id / 1000000000000ULL) % 10;
    password_data.player_id_char16 = 0x30 + (player_id / 10000000000000ULL) % 10;
    password_data.player_id_char17 = 0x30 + (player_id / 100000000000000ULL) % 10;
    password_data.player_id_char18 = 0x30 + (player_id / 1000000000000000ULL) % 10;
    password_data.player_id_char19 = 45;
    password_data.player_id_char20 = 0x30 + (player_id / 10000000000000000ULL) % 10;
    password_data.player_id_char21 = 0x30 + (player_id / 100000000000000000ULL) % 10;
    password_data.player_id_char22 = 0x30 + (player_id / 1000000000000000000ULL) % 10;
    password_data.player_id_char23 = 0x30 + (player_id / 10000000000000000000ULL) % 10;
    password_set_rand_seed((u32)(player_id % 1000) ^ 0xCAE87FB5);
    rand_a = rand15();
    rand_b = rand15();
    rand_c = rand15();
    digit_key = (u64)rand_c * ((u64)rand_b * (u64)rand_a);
    for (i = 5; i < 24; i += 1) {
        digit = &password_data.player_id_char0 + i;
        if (*digit != 45) {
            *digit += digit_key % 10;
            if (*digit > 57) {
                *digit -= 10;
            }
            digit_key /= 10;
        }
    }
    password_data.player_id_char24 = 0;
    return player_id;
}

u8 password_get_body(void) {
    return password_data.body;
}

u8 password_get_cockpit(void) {
    return password_data.cockpit;
}

u8 password_get_booster(void) {
    return password_data.booster;
}

u8 *password_get_player_id_string(void) {
    return &password_data.player_id_char0;
}

// bg_win_gx_load: empty in retail (single blr).
void bg_win_gx_load(void) {
}

typedef struct {
    u32 zero_a;
    u32 zero_b;
    u32 zero_c;
} BgWinGxClearBlock;

#ifdef __MWERKS__
__declspec(section ".rodata")
#endif
u32 bg_win_gx_cleared_work[16] __attribute__((aligned(8))) = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U
};
const u8 game_race_points_by_place[32] __attribute__((aligned(8))) = {
    0x64U, 0x5DU, 0x57U, 0x51U, 0x4CU, 0x47U, 0x42U, 0x3EU, 0x3AU, 0x36U, 0x32U, 0x2FU, 0x2CU, 0x29U, 0x26U, 0x23U, 0x21U, 0x1FU, 0x1DU, 0x1BU, 0x19U, 0x17U, 0x16U, 0x15U, 0x14U, 0x13U, 0x12U, 0x11U, 0x10U, 0x0FU, 0x00U, 0x00U
};
const u16 game_pilot_points_by_place[] __attribute__((aligned(8))) = {
    0x09C4U, 0x07D0U, 0x0640U, 0x04B0U, 0x03E8U, 0x0320U, 0x02BCU, 0x0258U, 0x01F4U, 0x0190U, 0x0186U, 0x017CU, 0x0172U, 0x0168U, 0x015EU, 0x0154U, 0x014AU, 0x0140U, 0x0136U, 0x012CU, 0x0122U, 0x0118U, 0x010EU, 0x0104U, 0x00FAU, 0x00F0U, 0x00E6U, 0x00DCU, 0x00D2U, 0x00C8U
};
const u16 game_pilot_points_by_place_small_race[] __attribute__((aligned(4))) = {
    0x05DCU, 0x03E8U, 0x01F4U, 0x012CU
};
const u16 game_pilot_points_by_destroy_count[] __attribute__((aligned(4))) = {
    0x0000U, 0x00C8U, 0x012CU, 0x0190U, 0x01F4U, 0x0258U, 0x0320U, 0x0384U, 0x03E8U, 0x044CU, 0x04B0U, 0x0578U, 0x05DCU, 0x0640U, 0x06A4U, 0x0708U, 0x07D0U, 0x0898U, 0x0960U, 0x0A28U, 0x0AF0U, 0x0FA0U, 0x1068U, 0x1130U, 0x11F8U, 0x12C0U, 0x1A90U, 0x1B58U, 0x1C20U, 0x1CE8U, 0x2710U, 0x0000U
};
const u16 ranking_vs_points[] __attribute__((aligned(4))) = {
    0x000AU, 0x0005U, 0x0003U, 0x0000U
};
const u16 ranking_gp_prize_tickets[4][5][6] __attribute__((aligned(4))) = {
    0x000FU, 0x000AU, 0x0009U, 0x0007U, 0x0006U, 0x0005U, 0x000FU, 0x000AU, 0x0009U, 0x0007U, 0x0006U, 0x0005U, 0x0011U, 0x000AU, 0x000AU, 0x0008U, 0x0007U, 0x0006U, 0x0014U, 0x000FU, 0x000CU, 0x0009U, 0x0008U, 0x0007U, 0x0014U, 0x000FU, 0x000CU, 0x0009U, 0x0008U, 0x0007U, 0x0014U, 0x000EU, 0x000CU, 0x0008U, 0x0007U, 0x0005U, 0x0014U, 0x000EU, 0x000CU, 0x0008U, 0x0007U, 0x0005U, 0x0018U, 0x0011U, 0x000FU, 0x000AU, 0x0008U, 0x0006U, 0x001EU, 0x0018U, 0x0014U, 0x000EU, 0x000CU, 0x0007U, 0x001EU, 0x0018U, 0x0014U, 0x000EU, 0x000CU, 0x0007U, 0x001EU, 0x0016U, 0x0014U, 0x000EU, 0x000CU, 0x0006U, 0x001EU, 0x0016U, 0x0014U, 0x000EU, 0x000CU, 0x0006U, 0x0023U, 0x001AU, 0x0018U, 0x0012U, 0x000FU, 0x0007U, 0x002AU, 0x0022U, 0x001EU, 0x0016U, 0x0014U, 0x0008U, 0x002AU, 0x0022U, 0x001EU, 0x0016U, 0x0014U, 0x0008U, 0x0028U, 0x0020U, 0x001EU, 0x0018U, 0x0014U, 0x0006U, 0x0028U, 0x0020U, 0x001EU, 0x0018U, 0x0014U, 0x0006U, 0x002EU, 0x0024U, 0x0021U, 0x0019U, 0x0016U, 0x0007U, 0x0037U, 0x002BU, 0x0028U, 0x0020U, 0x001CU, 0x0008U, 0x0037U, 0x002BU, 0x0028U, 0x0020U, 0x001CU, 0x0008U
};
const u16 game_class_machine_stocks[] __attribute__((aligned(4))) = {
    0x0005U, 0x0004U, 0x0003U, 0x0001U
};
const u16 ranking_gp_prize_parts[4][5][2] __attribute__((aligned(4))) = {
    0x000AU, 0x000BU, 0x0010U, 0x0011U, 0x000CU, 0x0013U, 0xFFFFU, 0xFFFFU, 0xFFFFU, 0xFFFFU, 0x001BU, 0x0009U, 0x0016U, 0x0014U, 0x001AU, 0x0015U, 0xFFFFU, 0xFFFFU, 0xFFFFU, 0xFFFFU, 0xFFFFU, 0x0018U, 0xFFFFU, 0x000FU, 0xFFFFU, 0x001DU, 0xFFFFU, 0xFFFEU, 0xFFFFU, 0xFFFFU, 0xFFFFU, 0xFFFFU, 0xFFFFU, 0xFFFFU, 0xFFFFU, 0xFFFFU, 0xFFFFU, 0xFFFFU, 0xFFFFU, 0xFFFFU
};
const u16 ranking_special_parts[4] __attribute__((aligned(4))) = {
    0x0000U, 0x0019U, 0x0032U, 0x0000U
};
const u16 ranking_prize_parts[6][3] __attribute__((aligned(4))) = {
    0x0006U, 0x001CU, 0x0036U, 0x000CU, 0x0029U, 0x0041U, 0x0012U, 0x0027U, 0x003AU, 0x0018U, 0x002FU, 0x004AU, 0x0017U, 0x0024U, 0x003CU, 0x0000U, 0x0000U, 0x0000U
};

void bg_win_gx_init(void) {
    BgWinGxClearBlock *src = (BgWinGxClearBlock *)bg_win_gx_cleared_work;
    BackgroundWork *obj = current_background.work;
    BgWinGxClearBlock *dst = (BgWinGxClearBlock *)&obj->skeleton_lap_or_dice_count;

    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    obj->podium_count = 0;
    obj->ground_count = 0;
    obj->podium_spot_count = 0;
    background_init_common();
    obj->placed_object_index_or_cube_count = -1;
}

// bg_win_gx_start: empty in retail (single blr).
void bg_win_gx_start(void) {
}

void bg_win_gx_update(void) {
    background_update_common();
}

// bg_win_gx_exit: empty in retail (single blr).
void bg_win_gx_exit(void) {
}

void bg_win_gx_draw(void) {
    background_draw_common();
}

// bg_win_gx_noop: empty in retail (single blr).
void bg_win_gx_noop(void) {
}


/* the course work block as the credits course uses it: its lights, by group */
typedef struct CreditLights {
    u8 pad_0[0x5C];
    u8 count_5C;
    u8 count_5D;
    u8 count_5E;
    u8 pad_5F;
    u32 *podium_spot_flags[5];
    u32 *podium_flags[20];
    u32 *ground_flags[1];
} CreditLights;

// Set the high flag on each ranking entry managed by the singleton.
void bg_win_gx_hide_all(void) {
    s16 i;
    CourseObject *entry;

    i = 0;
    entry = stcoli_data->objects;
    while (i < stcoli_data->object_count) {
        entry->flags |= 0x80000000u;
        i++;
        entry++;
    }
}

// Show the ground objects.
void bg_win_gx_show_ground(void) {
    s16 i;
    CreditLights *obj = (CreditLights *)current_background.work;

    for (i = 0; i < obj->count_5E; i++) {
        *obj->ground_flags[i] &= 0x7fffffff;
    }
}

void bg_win_gx_show_podium(void) {
    s16 i;
    CreditLights *obj = (CreditLights *)current_background.work;

    for (i = 0; i < obj->count_5D; i++) {
        *obj->podium_flags[i] &= 0x7fffffff;
    }
}

void bg_win_gx_hide_podium(void) {
    s16 i;
    CreditLights *obj = (CreditLights *)current_background.work;

    for (i = 0; i < obj->count_5D; i++) {
        *obj->podium_flags[i] |= 0x80000000u;
    }
}

void bg_win_gx_hide_podium_spot(void) {
    s16 i;
    CreditLights *obj = (CreditLights *)current_background.work;

    for (i = 0; i < obj->count_5C; i++) {
        *obj->podium_spot_flags[i] |= 0x80000000u;
    }
}

u32 bg_win_gx_register_model(s32 kind, u32 *value) {
    BackgroundWork *obj;

    obj = current_background.work;
    switch (kind) {
    case 3:
        obj->win_model_3 = *value;
        break;
    case 1:
        obj->win_model_1 = *value;
        break;
    case 2:
        obj->win_model_2 = *value;
        break;
    case 4:
        obj->win_model_4 = *value;
        break;
    case 0:
        obj->win_model_0 = *value;
        break;
    default:
        break;
    }
    return 1;
}


extern PasswordData password_data;



PasswordData password_data __attribute__((aligned(8)));
