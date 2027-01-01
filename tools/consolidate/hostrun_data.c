/* Areas of tools/consolidate/hostrun.py that read files of the retail disc. The expected values come from another
   decoder (ffmpeg) or from what the file says about itself. The group runner and expect() are hostrun.c's. */
#include "hostrun.c"

#ifdef HOSTRUN_AUDIO
#include "dol/ahx.h"
#include "sofdec/adx_basic.h"

AdxSjdHandle *ADXSJD_Create(SJ *input, s32 channel_count, SJ **output);
void ADXSJD_Init(void), ADXSJD_Start(AdxSjdHandle *), ADXSJD_ExecHndl(AdxSjdHandle *);
s32 ADXSJD_GetStat(AdxSjdHandle *), ADXSJD_GetNumChan(AdxSjdHandle *), ADXSJD_GetTotalNumSmpl(AdxSjdHandle *);
void SJMEM_Init(void), SJRBF_Init(void);
SJ *SJMEM_Create(void *buffer, int size), *SJRBF_Create(void *buffer, int size, int extra);

/* Stand-ins for what other files define. */
BOOL OSDisableInterrupts(void) { return 0; }
BOOL OSRestoreInterrupts(BOOL level) { return level; }
void ADXCRS_Lock(void) {}
void ADXCRS_Unlock(void) {}
double cos_double(double x) { return cos(x); }
void ADXERR_CallErrFunc2(const char *a, const char *b) { printf("    game: %s%s\n", a, b); }
void SJERR_CallErr(const char *message) { printf("    game: %s\n", message); }

#define RING 0x4000
#define EXTRA 0x200
static const char *adx_path, *adx_pcm, *ahx_path, *ahx_pcm;
static u8 ring[2][RING + EXTRA];
static SJ *joints[2];
static void open_joints(void) {
    int i;
    SJMEM_Init();
    SJRBF_Init();
    for (i = 0; i < 2; i++) joints[i] = SJRBF_Create(ring[i], RING, EXTRA);
}
/* Appends what the decoder put into one ring to `out`. */
static long drain(SJ *joint, s16 *out, long count, long limit) {
    SJCK chunk;
    for (;;) {
        joint->interface->get_chunk(joint, 1, RING, &chunk);
        if (chunk.len <= 0) return count;
        if (count + chunk.len / 2 <= limit) memcpy(out + count, chunk.data, chunk.len);
        count += chunk.len / 2;
        joint->interface->put_chunk(joint, 0, &chunk);
    }
}
static void adx(void) {
    long size, pcm_size, count[2] = {0, 0}, total, i, idle;
    int channels, c, worst = 0;
    u8 *file = read_file(adx_path, &size);
    s16 *want = (s16 *)read_file(adx_pcm, &pcm_size), *got[2];
    AdxSjdHandle *decoder;
    ADXSJD_Init();
    open_joints();
    decoder = ADXSJD_Create(SJMEM_Create(file, size), 2, joints);
    ADXSJD_Start(decoder);
    for (c = 0; c < 2; c++) got[c] = calloc(pcm_size, 1);
    for (idle = 0; ADXSJD_GetStat(decoder) != 3 && idle < 100000; idle++) {
        ADXSJD_ExecHndl(decoder);
        for (c = 0; c < 2; c++) count[c] = drain(joints[c], got[c], count[c], pcm_size / 2);
    }
    channels = ADXSJD_GetNumChan(decoder);
    total = ADXSJD_GetTotalNumSmpl(decoder);
    expect(ADXSJD_GetStat(decoder) == 3, "status %d at the end", ADXSJD_GetStat(decoder));
    expect(count[0] == total, "%ld samples, the header says %ld", count[0], total);
    for (i = 0; i < total && i < pcm_size / 2 / channels; i++)
        for (c = 0; c < channels; c++) {
            int d = abs(got[c][i] - want[i * channels + c]);
            if (d > worst) worst = d;
            expect(d <= 1, "sample %ld of channel %d: %d, ffmpeg %d", i, c, got[c][i], want[i * channels + c]);
        }
    if (worst) printf("    note: largest difference to ffmpeg is %d of 32768\n", worst);
}
static void ahx(void) {
    static union { AhxPlayer player; u8 bytes[0x3000]; } work;      /* the size the game gives (sound_streams.h) */
    long size, pcm_size, count = 0, i, idle;
    int worst = 0;
    double error = 0, signal = 0;
    u8 *file = read_file(ahx_path, &size);
    s16 *want = (s16 *)read_file(ahx_pcm, &pcm_size), *got = calloc(pcm_size + 0x10000, 1);
    AhxPlayer *player;
    long total = file[12] << 24 | file[13] << 16 | file[14] << 8 | file[15];
    open_joints();
    AhxPlayerInit();
    player = AhxPlayerCreate(SJMEM_Create(file, size), 1, joints, &work.player, sizeof(work));
    AhxPlayerStart(player);
    for (idle = 0; AhxPlayerGetState(player) != 3 && idle < 100000; idle++) {
        AhxPlayerExec(player);
        count = drain(joints[0], got, count, pcm_size / 2);
    }
    expect(AhxPlayerGetState(player) == 3, "state %d at the end", AhxPlayerGetState(player));
    expect(count >= total, "%ld samples, the header says %ld", count, total);
    for (i = 0; i < count && i < pcm_size / 2; i++) {
        int d = abs(got[i] - want[i]);
        if (d > worst) worst = d;
        error += (double)d * d;
        signal += (double)want[i] * want[i];
        expect(d <= 2, "sample %ld: %d, ffmpeg %d", i, got[i], want[i]);
    }
    if (worst) printf("    note: largest difference to ffmpeg is %d of 32768, signal to noise %.0f dB\n", worst, 10 * log10(signal / error));
}
int main(int argc, char **argv) {
    adx_path = argv[1]; adx_pcm = argv[2]; ahx_path = argv[3]; ahx_pcm = argv[4];
    run("audio: ADX decoder on a retail file against ffmpeg", adx);
    run("audio: AHX decoder on a retail file against ffmpeg's MPEG layer II", ahx);
    return 0;
}
#endif

#ifdef HOSTRUN_VIDEO
#include "sofdec/cft.h"
#include "sofdec/cft_ycc.h"
#include "sofdec/mpv_context.h"

s32 MPV_Init(s32 max_handles, void *work), MPV_SetCondition(MPVContext *, s32 index, intptr_t value);
MPVContext *MPV_Create(void);
int MPVHDEC_DecHeader(void *, SJ *), MPV_DecFrame(void *, SJ *, MPVFrameBuffers *);
s32 MPV_GetPictureAttrs(MPVContext *, MPVPictureAttributes *);
void SJMEM_Init(void);
SJ *SJMEM_Create(void *buffer, int size);

/* Stand-ins for what other files define. */
BOOL OSDisableInterrupts(void) { return 0; }
BOOL OSRestoreInterrupts(BOOL level) { return level; }
void SJERR_CallErr(const char *message) { printf("    game: %s\n", message); }
double cos_double(double x) { return cos(x); }

static const char *video_path, *video_yuv;
/* Compares a decoded picture (chroma behind luma, lines filled up to 32 bytes) with ffmpeg's next one. */
static double compare_picture(const u8 *got, const u8 *want, int width, int height) {
    int aligned_height = (height + 15) / 16 * 16, plane, x, y;
    double error = 0;
    for (plane = 0; plane < 3; plane++) {
        int w = plane ? width / 2 : width, h = plane ? height / 2 : height, wide = (width + 15) / 16 * 16 / (plane ? 2 : 1);
        int stride = (wide + 31) / 32 * 32;
        for (y = 0; y < h; y++)
            for (x = 0; x < w; x++) {
                int d = got[y * stride + x] - *want++;
                error += d * d;
            }
        got += stride * (plane ? aligned_height / 2 : aligned_height);
    }
    return 10 * log10(255.0 * 255.0 * width * height * 1.5 / (error + 1e-9));
}
static void mpeg(void) {
    long size, yuv_size, shown = 0;
    u8 *file = read_file(video_path, &size), *want = read_file(video_yuv, &yuv_size), *frames[3], *held = NULL;
    MPVContext *decoder;
    MPVPictureAttributes picture;
    double worst = 1000;
    int i, types[4] = {0, 0, 0, 0};
    SJ *stream;
    SJMEM_Init();
    stream = SJMEM_Create(file, size);
    expect(MPV_Init(1, aligned_alloc(32, MPV_WORK_SIZE(1) / 32 * 32)) == 0, "MPV_Init");
    decoder = MPV_Create();
    MPV_SetCondition(decoder, 6, 3);    /* output in the layout of the reference pictures */
    for (i = 0; i < 3; i++) frames[i] = NULL;
    while (stream->interface->get_num_data(stream, 1) > 4) {
        MPVFrameBuffers buffers = {0};
        int luma, chroma, result, wide, high;
        u8 *out;
        if (MPVHDEC_DecHeader(decoder, stream) != 0 || stream->interface->get_num_data(stream, 1) <= 4) break;
        MPV_GetPictureAttrs(decoder, &picture);
        wide = (picture.width + 15) / 16 * 16;
        high = (picture.height + 15) / 16 * 16;
        luma = (wide + 31) / 32 * 32;
        chroma = (wide / 2 + 31) / 32 * 32;
        for (i = 0; i < 3; i++)
            if (!frames[i]) frames[i] = aligned_alloc(32, luma * high + chroma * high);
        if (picture.picture_type == 3) out = frames[2];
        else { out = frames[0]; frames[0] = frames[1]; frames[1] = out; }
        for (i = 0; i < 2; i++) {
            MPVPlaneSet *set = i ? &buffers.backward : &buffers.forward;
            set->luma_stride = luma;
            set->chroma_stride = chroma;
            set->planes[2] = frames[i];
            set->planes[0] = frames[i] + luma * high;
            set->planes[1] = set->planes[0] + chroma * high / 2;
        }
        buffers.output_rfb = (f64 *)out;
        buffers.picture_info = &picture;
        result = MPV_DecFrame(decoder, stream, &buffers);
        expect(result == 0 && buffers.error_count == 0, "picture %ld: result %x, %d errors", shown, result, buffers.error_count);
        types[picture.picture_type & 3]++;
        /* A picture that others refer to is shown after the B pictures that follow it in the stream. */
        if (picture.picture_type != 3) { u8 *next = out; out = held; held = next; }
        if (out) {
            long bytes = picture.width * picture.height * 3 / 2;
            double quality;
            if ((shown + 1) * bytes > yuv_size) break;
            quality = compare_picture(out, want + shown * bytes, picture.width, picture.height);
            if (quality < worst) worst = quality;
            expect(quality > 40, "picture %ld, type %d: %.1f dB", shown, picture.picture_type, quality);
            shown++;
        }
    }
    expect((shown + 1) * picture.width * picture.height * 3 / 2 == yuv_size, "%ld pictures and the held one, ffmpeg has %ld bytes", shown, yuv_size);
    expect(types[1] && types[2] && types[3], "no picture of some type");
    printf("    note: %dx%d, %d I, %d P and %d B pictures; the worst differs from ffmpeg's by %.1f dB\n", picture.width, picture.height,
           types[1], types[2], types[3], worst);
}
/* Movie frames become textures: GX_TF_I8 has 8x4 tiles, GX_TF_IA8 and GX_TF_RGBA8 4x4 tiles (the latter alpha and red first). */
static void colours(void) {
    enum { W = 64, H = 32, PITCH = 80, CHROMA = 32 };
    static u8 y[W * H], cb[CHROMA * H / 2], cr[CHROMA * H / 2], light[W * H];
    static u32 colour[W * H / 4 * 2 / 4], pixels[2][PITCH * H];
    static CFTArgbTable table;
    CFTYcc420Planar source = {y, cb, cr, W, CHROMA, CHROMA};
    int i, j, k, n;
    for (i = 0; i < W * H; i++) y[i] = rnd();
    for (i = 0; i < CHROMA * H / 2; i++) { cb[i] = rnd(); cr[i] = rnd(); }
    CFT_Ycc420plnToY84C44(&source, light, colour, W, H);
    for (j = 0; j < H; j++)
        for (i = 0; i < W; i++) expect(light[(j / 4 * W / 8 + i / 8) * 32 + j % 4 * 8 + i % 8] == y[j * W + i], "luma %d,%d", i, j);
    for (j = 0; j < H / 2; j++)
        for (i = 0; i < W / 2; i++) {
            const u8 *texel = (u8 *)colour + (j / 4 * W / 8 + i / 4) * 32 + j % 4 * 8 + i % 4 * 2;
            expect(texel[0] == cb[j * CHROMA + i] && texel[1] == cr[j * CHROMA + i], "chroma %d,%d", i, j);
        }
    for (i = 0; i < 256; i++) {     /* each entry: what a sample adds to alpha, red, green and blue */
        f32 *luma = (f32 *)&table.planes.y + i * 4, *blue = (f32 *)&table.planes.cb + i * 4, *red = (f32 *)&table.planes.cr + i * 4;
        luma[CFT_ALPHA] = 255; luma[CFT_RED] = 1.164f * (i - 16);
        red[CFT_RED] = 1.596f * (i - 128); red[CFT_GREEN] = -0.813f * (i - 128);
        blue[CFT_GREEN] = -0.392f * (i - 128); blue[CFT_BLUE] = 2.017f * (i - 128);
    }
    CFT_Ycc420plnToArgb8888Init();
    for (n = 0; n < 2; n++) {
        CFTArgb8888Output target = {{pixels[n], W, H, PITCH}};
        if (n) CFT_Ycc420plnToArgb8888Tbl(&source, &target, &table); else CFT_Ycc420plnToArgb8888(&source, &target);
        for (j = 0; j < H; j++)
            for (i = 0; i < W; i++) {
                int c = j / 2 * CHROMA + i / 2;
                const u8 *pixel = (u8 *)pixels[n] + (j / 4 * PITCH / 4 + i / 4) * 64 + (j % 4 * 4 + i % 4) * 2;
                double l = 1.164 * (y[j * W + i] - 16), u = cb[c] - 128, v = cr[c] - 128;
                double want[4] = {255, l + 1.596 * v, l - 0.392 * u - 0.813 * v, l + 2.017 * u};     /* ITU-R BT.601 */
                for (k = 0; k < 4; k++)
                    expect(fabs(pixel[k / 2 * 32 + k % 2] - fmin(fmax(want[k], 0), 255)) <= 1.01, "converter %d, pixel %d,%d channel %d: %d, want %.1f",
                           n, i, j, k, pixel[k / 2 * 32 + k % 2], want[k]);
            }
    }
}
int main(int argc, char **argv) {
    video_path = argv[1]; video_yuv = argv[2];
    run("video: MPEG-1 decoder on a retail movie against ffmpeg", mpeg);
    run("video: movie frames to texture tiles against the GX tile layout and BT.601", colours);
    return 0;
}
#endif

#ifdef HOSTRUN_SAVES
#include "byte_order.h"
#include "game/machine_record.h"
#include "game/pad_state.h"
#include "game/race_result.h"
#include "game/race_select.h"
#include "game/race_state.h"
#include "game/replay_state.h"

void replay_alloc(void), replay_set_mode(u32), replay_start(void), replay_init_recording(void), replay_init_playback(void), replay_pack(void);
void replay_update_input(PadControl *, u8 *, u8 *), ReplayInfoEncode(ReplayState *), ReplayInfoDecode(ReplayState *);
void replay_mode_read_replay(void), replay_mode_read_replay_events(void);
void replay_unpack_header(void *, u8 *course, u8 *cars, u8 *humans, u8 *mode, u8 *class_id, u8 *racers, u8 *has_records, u8 *part_ids);
u16 memcard_calc_crc16(u8 *, s32);
void ghost_decode_file(void);
s32 ghost_pack_float(const void *);
f32 ghost_unpack_float(const u32 *);
void ghost_pack_pos(u32 *, u32 *, u32 *, u32 *);
extern u8 replay_flags, ghost_count, *ghost_records[5], *ghost_laps[5], *ghost_pitches[5], *ghost_rolls[5];
extern s16 *ghost_yaws[5];
extern void *ghost_file_buffer;
extern f32 *ghost_frame_times[5], *ghost_xs[5], *ghost_ys[5], *ghost_zs[5];
extern s32 ghost_frame_nums[5];
extern u32 ghost_goal_times[5];
extern s8 ghost_player_lap;
extern u16 *ghost_lap_progress[5], ghost_playback_frames[5];
extern f32 ghost_player_lap_progress;
extern CarProgress *ghost_player_progress;
s32 ghost_eval_time_diff(s32, s32 *);

/* Stand-ins for what other files define: a race of six machines, the first two driven by players. */
enum { PLAYERS = 2, RACERS = 6, FRAMES = 4000, STREAM = 0x8C000 };
static MachineRecord records[4];
static u8 ranks[RACERS] = {0, 1, 2, 3, 4, 5}, bodies[PLAYERS][0x1000];
static f32 where;
int __OSCurrHeap;
s16 mode_current;
u32 game_rand_seed;
void *boot_picture_image_ptr;
GridSlot game_grid_slots[30];
RaceSelect race_select;
void *alloc_zeroed_from_heap(int heap, u32 size, const char *file, int line) { return calloc(1, size); }
void alloc_free_to_heap(int heap, void *p, const char *file, int line) { free(p); }
void mem_util_copy(void *to, const void *from, u32 size) { memcpy(to, from, size); }
void mem_util_set(void *to, int value, u32 size) { memset(to, value, size); }
s8 car_get_count(void) { return RACERS; }
u8 car_get_port(int i) { return i < PLAYERS ? i : 0xFF; }
u32 car_get_flags(int i) { return 0; }
u8 car_get_rank(s32 i) { return ranks[i]; }
u8 car_get_index_at_rank(int rank) { int i; for (i = 0; ranks[i] != rank; i++) {} return i; }
void car_get_pos(int i, void *out) { f32 *p = out; p[0] = where + i; p[1] = -where; p[2] = where * i; }
void *car_get_body(int i) { return bodies[i]; }
MachineRecord *game_get_machine_records_ptr(void) { return records; }
u8 game_get_racer_car(s32 i) { return 10 + i; }
u8 game_get_racer_color(s32 i) { return 1 << i; }
u8 game_get_racer_balance(s32 i) { return 30 + i; }
u32 enemy_ctrl_get_random_seed(void) { return 0xDEADBEEF; }
u8 stage_get_course_id(void) { return 37; }
u32 OSGetTick(void) { return 0x5A; }
void OSReport(const char *format, ...) {}
int game_get_submode(void) { return 0; }
void game_get_race_state(RaceState *race) {
    memset(race, 0, sizeof(*race));
    race->racer_count = RACERS; race->player_count = PLAYERS; race->mode = 2; race->lap_count = 3; race->flags = 0x20000;
}
void rep_memcard_set_data(void *data, u32 size) {}
void screen_effect_suspend(void) {}
void screen_effect_resume(void) {}
void sels_set_machine_records(MachineRecord *r) {}
void game_set_race_mode(u8 mode) {}
void game_init_race_state(RaceState *setup, u8 laps, u8 limit, u8 course, u8 mode, u8 racers, u32 flags) {
    expect(laps == 3 && course == 37 && racers == RACERS, "race: %d laps, course %d, %d racers", laps, course, racers);
}
void game_set_player_cars(u8 count, u8 *cars, u8 *colors, u32 *flags) {
    expect(count == PLAYERS && cars[1] == 11 && colors[1] == 1, "player machines");
}
void game_set_player_entrants(u8 count, void *entrants) {}
void game_request_start(void (*setup)(RaceState *), u8 now) {}
void game_set_start_flags(s32 flags) {}
void game_clear_start_flags(s32 flags) { expect(0, "start flag 0x20000 was lost"); }

/* Records two players, packs, unpacks and plays back: the race must get the same input on every frame. */
static void replays(void) {
    static PadControl recorded[FRAMES][PLAYERS];
    PadControl pads[4];
    ReplayBuffer kept;
    u8 *stream = calloc(1, STREAM), pressed[4], mask[4] = {0, 0, 0, 0}, humans, course, mode, class_id, racers, cars[4], used[4], parts[12];
    int frame, i, events;
    boot_picture_image_ptr = stream;
    race_select.class_id = 3;
    game_rand_seed = 0x12345678;
    for (i = 0; i < (int)sizeof(MachineRecord); i++) ((u8 *)records)[i] = rnd();
    records[0].flags = 0x80000001;
    for (i = 0; i < 3; i++) records[0].parts[i].id = 40 + i;
    records[2] = records[0];
    replay_alloc();
    replay_set_mode(0);
    replay_init_recording();
    replay_start();
    for (frame = 0; frame < FRAMES; frame++) {
        for (i = 0; i < PLAYERS; i++) {
            PadControl *pad = &recorded[frame][i];
            if (frame) *pad = recorded[frame - 1][i];
            if (frame == 0 || rnd() % 9 == 0) {
                pad->requests = rnd() & 0xF8; pad->steer = rnd() % 201 - 100; pad->pitch = rnd() % 201 - 100;
                pad->slide = rnd() % 201 - 100; pad->accel = rnd() % 101; pad->brake = rnd() % 101;
            }
            pads[i] = *pad;
        }
        replay_update_input(pads, pressed, mask);
        where = frame / 7.0f;
        if (frame % 700 == 400) { u8 rank = ranks[0]; ranks[0] = ranks[1]; ranks[1] = rank; }
        ReplayInfoEncode(&replay_state);
    }
    events = replay_state.buffer->event_count;
    expect(events > 0, "a change of rank made no event");
    expect(replay_state.total_frames == FRAMES, "%u frames recorded", replay_state.total_frames);
    replay_state.wheel_steering[1] = 1;
    replay_state.controller_kinds[0] = replay_state.controller_kinds[1] = 2;
    replay_pack();
    replay_unpack_header(stream, &course, cars, &humans, &mode, &class_id, &racers, used, parts);
    expect(course == 37 && cars[0] == 10 && cars[1] == 11 && humans == PLAYERS && mode == 2 && class_id == 3 && racers == RACERS, "header");
    expect(used[0] && !used[1] && parts[0] == 40 && parts[1] == 41 && parts[2] == 42, "machine parts in the header");
    kept = *replay_state.buffer;
    memset(replay_state.buffer, 0, sizeof(ReplayBuffer));
    memset(records, 0, sizeof(MachineRecord));
    replay_state.wheel_steering[1] = replay_state.total_frames = 0;
    game_rand_seed = 0;
    replay_mode_read_replay();
    replay_mode_read_replay_events();
    expect(memcmp(&records[0], &records[2], sizeof(MachineRecord)) == 0, "machine record");
    expect(game_rand_seed == 0x12345678 && replay_state.total_frames == FRAMES && replay_state.wheel_steering[1] == 1, "race settings");
    for (i = 0; i < RACERS; i++) expect(game_grid_slots[i].car == 10 + i && game_grid_slots[i].is_player == (i < PLAYERS), "grid slot %d", i);
    expect(memcmp(kept.events, replay_state.buffer->events, events * sizeof(ReplayEvent)) == 0, "events");
    replay_set_mode(1);
    replay_init_playback();
    replay_start();
    for (frame = 0; frame < FRAMES; frame++) {
        memset(pads, 0, sizeof(pads));
        replay_update_input(pads, pressed, mask);
        for (i = 0; i < PLAYERS; i++) expect(memcmp(&pads[i], &recorded[frame][i], sizeof(PadControl)) == 0, "player %d at frame %d", i, frame);
    }
}
static void checksum(void) {
    expect(memcard_calc_crc16((u8 *)"123456789", 9) == 0x906E, "CRC-16/X-25 check value");
}
static int file_count;
static char **files;
/* The console's ghost file with its fields in the host's byte order, as a port's loader would hand it over. */
static u8 *read_ghost(const char *path) {
    long size, i;
    u8 *file = read_file(path, &size);
    u16 *half = (u16 *)file;
    half[0x18 / 2] = BE16(half[0x18 / 2]);
    half[0x26 / 2] = BE16(half[0x26 / 2]);
    for (i = 0x28; i + 16 <= size; i += 16) {
        u32 *word = (u32 *)(file + i + 8);
        half[(i + 4) / 2] = BE16(half[(i + 4) / 2]);
        half[(i + 6) / 2] = BE16(half[(i + 6) / 2]);
        word[0] = BE32(word[0]);
        word[1] = BE32(word[1]);
    }
    return file;
}
/* What a staff ghost says about itself: the frames last as long as its goal time, it crosses the line three times, no
   machine moves faster than 20 units a frame, and the positions pack to the same bits again. */
static void ghosts(void) {
    int n, i;
    for (n = 0; n < file_count; n++) {
        u8 *file = read_ghost(files[n]);
        u32 *packed = malloc(0x3E80), again[2], x, y, z;
        int count;
        memcpy(packed, file + 0x28, 0x3E80);
        ghost_count = 1;
        ghost_file_buffer = file;
        ghost_records[0] = calloc(1, 0x3EA8);
        ghost_decode_file();
        count = ghost_frame_nums[0];
        expect(fabs(ghost_frame_times[0][count - 1] / 60 - ghost_goal_times[0] / 1000.0) < 0.05, "%s: frames %f s, goal %u ms", files[n],
               ghost_frame_times[0][count - 1] / 60, ghost_goal_times[0]);
        expect(ghost_laps[0][count - 1] == 3, "%s: lap %d at the end", files[n], ghost_laps[0][count - 1]);
        for (i = 0; i < count; i++) {
            const u8 *frame = (u8 *)packed + i * 16;     /* time, lap, pitch, roll, yaw, progress, position */
            expect(ghost_pitches[0][i] == frame[2] && ghost_rolls[0][i] == frame[3] && ghost_yaws[0][i] == *(s16 *)(frame + 4), "%s: angles %d", files[n], i);
            x = ghost_pack_float(&ghost_xs[0][i]);
            y = ghost_pack_float(&ghost_ys[0][i]);
            z = ghost_pack_float(&ghost_zs[0][i]);
            ghost_pack_pos(again, &x, &y, &z);
            expect(again[0] == packed[i * 4 + 2] && again[1] == packed[i * 4 + 3], "%s: position %d packs differently", files[n], i);
            if (i) {
                double dx = ghost_xs[0][i] - ghost_xs[0][i - 1], dy = ghost_ys[0][i] - ghost_ys[0][i - 1], dz = ghost_zs[0][i] - ghost_zs[0][i - 1];
                double step = sqrt(dx * dx + dy * dy + dz * dz) / fmax(1, ghost_frame_times[0][i] - ghost_frame_times[0][i - 1]);
                expect(step < 20, "%s: %.1f units a frame at %d", files[n], step, i);
            }
        }
    }
}
/* The format keeps 15 bits of fraction and exponents from -15 to 15. */
/* Before the line the player's lap is -1 and the distance negative. The console converts that to 0, so the gap is the one to the
 * moment at which the ghost crosses the line. */
static void ghost_gap(void) {
    int n, i;
    for (n = 0; n < file_count; n++) {
        static CarProgress progress;
        f32 *times, line = 0;
        s8 *laps;
        ghost_count = 1;
        ghost_file_buffer = read_ghost(files[n]);
        ghost_records[0] = calloc(1, 0x3EA8);
        ghost_decode_file();
        times = ghost_frame_times[0];
        laps = (s8 *)ghost_laps[0];
        for (i = 0; laps[i + 1] < 0; i++) {}
        {
            double from = ghost_lap_progress[0][i] + laps[i] * 65535.0, to = ghost_lap_progress[0][i + 1] + laps[i + 1] * 65535.0;
            line = times[i] - from / (to - from) * (times[i + 1] - times[i]);
        }
        expect(laps[0] == -1 && line > 0, "%s: starts in lap %d, line at %f", files[n], laps[0], line);
        ghost_player_progress = &progress;
        ghost_player_lap = -1;
        ghost_player_lap_progress = 0.98f;
        for (i = 1; i < (int)line + 30; i++) {
            s32 gap = 0;
            ghost_playback_frames[0] = i;
            ghost_eval_time_diff(0, &gap);
            expect(fabs(gap - (i - line) * 1000 / 60) < 2, "%s, frame %d: gap %d ms, line at %f", files[n], i, gap, line);
        }
    }
}
static void ghost_floats(void) {
    int i;
    for (i = 0; i < 100000; i++) {
        f32 v = ldexpf(uniform(1, 1.9999f), (int)(rnd() % 31) - 15) * (rnd() & 1 ? 1 : -1);
        u32 packed = ghost_pack_float(&v);
        near(ghost_unpack_float(&packed) / v, 1, 1.0 / 32768, "position");
    }
}
static void ghost_zero(void) {
    f32 zero = 0;
    u32 packed = ghost_pack_float(&zero);
    expect(packed < 1 << 21, "0.0 packs to %x, more than its 21 bits", packed);
}
int main(int argc, char **argv) {
    file_count = argc - 1;
    files = argv + 1;
    run("saves: replay recorded, packed, read and played back", replays);
    run("saves: CRC of a save file against the published check value", checksum);
    run("saves: ghost positions round trip", ghost_floats);
    run_known("saves: ghost position of zero", ghost_zero, "fault of the original game, listed in docs/PLATFORM_BOUNDARY.md");
    run("saves: retail staff ghosts against their own goal times", ghosts);
    run("saves: gap to a staff ghost before the start line", ghost_gap);
    return 0;
}
#endif

#ifdef HOSTRUN_LOAD
void OSYieldThread(void) {}    /* som.c lets the music decoder run while it unpacks */
#include "game/load_handle.h"

void load_init(void), load_update(void), load_free_all_slots(void);
int load_open(const char *, LoadHandle *);
intptr_t load_close(LoadHandle *), load_read(LoadHandle *, void *, s32, u32);
u32 load_get_size(LoadHandle *);
s32 load_queue_file(const char *, s32), load_is_busy(void);
u32 som_decode_file_sync(char *, u8 *, u8 *), som_decode_file_async(const char *, void *), som_decode_handle_async(const void *, void *);

/* Stand-ins: a disc with two files, and auxiliary memory. Transfers finish at once. */
static u8 *disc[2], *reference, aram[0x1000000];
static long disc_size[2], reference_size;
typedef void (*TransferDone)(uintptr_t);
int __OSCurrHeap;
uintptr_t main_load_stream_buffer[2];
void *alloc_from_heap(int heap, s32 size, const char *file, int line) { return malloc(size); }
void *alloc_zeroed_from_heap(int heap, s32 size, const char *file, int line) { return calloc(1, size); }
void alloc_free_to_heap(int heap, void *p, const char *file, int line) { free(p); }
void mem_util_copy(void *to, const void *from, u32 size) { memcpy(to, from, size); }
void OSPanic(const char *file, int line, const char *format, ...) { printf("    game: %s:%d %s\n", file, line, format); fflush(stdout); _exit(1); }
void DCInvalidateRange(void *p, u32 size) {}
void timer_slot_start(u32 i) {}
void disc_error_check(void) {}
void pad_update(void) {}
void reset_exec(void) {}
void VIWaitForRetrace(void) {}
s32 DVDConvertPathToEntrynum(const char *path) { return strcmp(path, "one") == 0 ? 0 : strcmp(path, "two") == 0 ? 1 : -1; }
BOOL DVDFastOpen(s32 entry, DVDFileInfo *info) { memset(info, 0, sizeof(*info)); info->startAddr = entry; info->length = disc_size[entry]; return 1; }
BOOL DVDClose(DVDFileInfo *info) { return 1; }
s32 DVDReadPrio(DVDFileInfo *info, void *to, s32 size, s32 offset, s32 priority) {
    long left = disc_size[info->startAddr] - offset;
    expect(size % 32 == 0 && offset % 32 == 0 && offset < info->length, "disc read of %d bytes at %d", size, offset);
    memcpy(to, disc[info->startAddr] + offset, left < size ? left : size);
    return size;
}
BOOL DVDReadAsyncPrio(DVDFileInfo *info, void *to, s32 size, s32 offset, DVDCallback done, s32 priority) {
    s32 result = DVDReadPrio(info, to, size, offset, priority);
    done(result, info);
    return 1;
}
void ARQPostRequest(void *request, u32 owner, u32 type, u32 priority, uintptr_t from, uintptr_t to, u32 size, TransferDone done) {
    if (type == 0) memcpy(aram + to, (void *)from, size);
    else memcpy((void *)to, aram + from, size);
    done((uintptr_t)request);
}
static void unpacked(u32 (*decode)(const char *, void *), const char *what) {
    u8 *out = calloc(1, reference_size);
    u32 size = decode("one", out);
    expect(size == reference_size && memcmp(out, reference, size) == 0, "%s differs from tools/avlz.py (size %u of %ld)", what, size, reference_size);
}
static u32 one_byte_reader(const char *path, void *out) { static u8 buffer[0x10000]; return som_decode_file_sync((char *)path, out, buffer); }
static u32 opened(const char *path, void *out) {
    LoadHandle handle;
    expect(load_open(path, &handle) == 1, "load_open");
    return som_decode_handle_async(&handle, out);
}
static void start_loader(void) {
    main_load_stream_buffer[0] = (uintptr_t)malloc(0x20000);
    av_file_init();
    load_init();
}
static void unpack(void) {
    start_loader();
    unpacked(one_byte_reader, "som_decode_file_sync");
    unpacked(som_decode_file_async, "som_decode_file_async");
    unpacked(opened, "som_decode_handle_async");
}
static void cached(void) {
    static const char *const names[2] = {"one", "two"};
    LoadHandle handle;
    int i, steps;
    start_loader();
    for (i = 0; i < 2; i++) expect(load_queue_file(names[i], 1) >= 0, "load_queue_file");
    for (steps = 0; load_is_busy() && steps < 100000; steps++) load_update();
    expect(!load_is_busy(), "the queue does not get empty");
    for (i = 0; i < 2; i++) {
        u8 *copy = calloc(1, disc_size[i] + 32);
        expect(load_open(names[i], &handle) == 1 && handle.kind == 1, "%s is not in auxiliary memory", names[i]);
        expect(load_get_size(&handle) == disc_size[i], "size %u", load_get_size(&handle));
        load_read(&handle, copy, (disc_size[i] + 31) & ~31, 0);
        expect(memcmp(copy, disc[i], disc_size[i]) == 0, "%s was changed on the way", names[i]);
    }
    unpacked(som_decode_file_async, "unpacking from auxiliary memory");
    load_free_all_slots();
    expect(load_open("one", &handle) == 1 && handle.kind == 0, "a freed file is still found");
    expect(load_open("three", &handle) == 0, "a missing file opens");
}
int main(int argc, char **argv) {
    disc[0] = read_file(argv[1], &disc_size[0]);
    reference = read_file(argv[2], &reference_size);
    disc[1] = reference;
    disc_size[1] = reference_size;
    run("load: LZ files from the disc against tools/avlz.py", unpack);
    run("load: files queued into auxiliary memory and read back", cached);
    return 0;
}
#endif

#ifdef HOSTRUN_COLLISION
#include "dol/mathutil.h"
#include "game/scene_work.h"
#include "mathutil_data.h"

f32 coli_calc_point_lineseg_distance(void *, void *, void *, void *), coli_calc_lineseg_lineseg_distance_sq(Vec3 *, Vec3 *, Vec3 *, Vec3 *, Vec3 *, Vec3 *);
s32 car_phys_sweep_spheres(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *d, f32 *time, s32 *still, f32 radius_a, f32 radius_c);
void phys_calc_hit_vels(Vec3 *, Vec3 *, Vec3 *, Vec3 *, Vec3 *, f32, f32, f32, f32, f32, f32);
void frustum_set_camera(FrustumVec *, FrustumAngles *, f32 fov, f32 aspect, f32, f32);
s32 test_sphere_in_frustum(FrustumVec *, f32);

int __OSCurrHeap;
s32 mathutil_atan2(f32, f32);
void *alloc_zeroed_from_heap(int heap, u32 size, const char *file, int line) { return calloc(1, size); }
void mem_util_copy(void *to, const void *from, u32 size) { memcpy(to, from, size); }
void mem_util_set(void *to, int value, u32 size) { memset(to, value, size); }
double cos_double(double x) { return cos(x); }
SceneWork *game_scene_work;
MathutilData *av_system_mathutil_data;
static Vec3 random_vec(f32 size) { Vec3 v = {uniform(-size, size), uniform(-size, size), uniform(-size, size)}; return v; }
static double gap(const Vec3 *a, const Vec3 *b, double s, const Vec3 *c, const Vec3 *d, double t) {
    double x = a->x + s * (b->x - a->x) - c->x - t * (d->x - c->x), y = a->y + s * (b->y - a->y) - c->y - t * (d->y - c->y);
    double z = a->z + s * (b->z - a->z) - c->z - t * (d->z - c->z);
    return sqrt(x * x + y * y + z * z);
}
/* The smallest gap over s in 0..1, found by halving: distance is convex along a line. */
static double nearest(const Vec3 *a, const Vec3 *b, const Vec3 *c, const Vec3 *d, double t) {
    double lo = 0, hi = 1;
    int i;
    for (i = 0; i < 60; i++) {
        double p = lo + (hi - lo) / 3, q = hi - (hi - lo) / 3;
        if (gap(a, b, p, c, d, t) < gap(a, b, q, c, d, t)) hi = q; else lo = p;
    }
    return gap(a, b, lo, c, d, t);
}
static void segments(void) {
    int n, i;
    for (n = 0; n < 5000; n++) {
        Vec3 a = random_vec(10), b = random_vec(10), c = random_vec(10), d = random_vec(10), p, q;
        double lo = 0, hi = 1, squared, least;
        near(coli_calc_point_lineseg_distance(&c, &a, &b, &p), nearest(&a, &b, &c, &c, 0), 1e-4, "point to segment");
        near(gap(&p, &p, 0, &c, &c, 0), nearest(&a, &b, &c, &c, 0), 1e-4, "closest point on the segment");
        for (i = 0; i < 40; i++) {
            double s = lo + (hi - lo) / 3, t = hi - (hi - lo) / 3;
            if (nearest(&a, &b, &c, &d, s) < nearest(&a, &b, &c, &d, t)) hi = t; else lo = s;
        }
        squared = coli_calc_lineseg_lineseg_distance_sq(&a, &b, &c, &d, &p, &q);
        least = nearest(&a, &b, &c, &d, lo);
        near(sqrt(squared), gap(&p, &p, 0, &q, &q, 0), 1e-3, "distance of the two points it returns");
        expect(sqrt(squared) > least - 1e-3, "segment to segment: %f, but %f is reached", sqrt(squared), least);
        /* The original clamps both ends apart, so only a closest pair inside both segments is exact. */
        if (gap(&p, &p, 0, &a, &a, 0) > 0.01 && gap(&p, &p, 0, &b, &b, 0) > 0.01 && gap(&q, &q, 0, &c, &c, 0) > 0.01 && gap(&q, &q, 0, &d, &d, 0) > 0.01)
            near(sqrt(squared), least, 2e-3, "segment to segment");
    }
}
/* Two spheres move in a straight line for one frame; the first contact is looked up in small steps. */
static void spheres(void) {
    int n, i;
    for (n = 0; n < 20000; n++) {
        Vec3 a = random_vec(5), b = random_vec(5), c = random_vec(5), d = random_vec(5);
        f32 r = uniform(0.5f, 2), s = uniform(0.5f, 2), time;
        s32 still, hit = car_phys_sweep_spheres(&a, &b, &c, &d, &time, &still, r, s);
        double least = 1000, x, y, z, w;
        for (i = 0; i <= 1000; i++) {
            w = i / 1000.0;
            x = a.x + w * (b.x - a.x) - c.x - w * (d.x - c.x); y = a.y + w * (b.y - a.y) - c.y - w * (d.y - c.y); z = a.z + w * (b.z - a.z) - c.z - w * (d.z - c.z);
            least = fmin(least, sqrt(x * x + y * y + z * z));
        }
        if (fabs(least - r - s) > 0.01) expect(hit == (least < r + s), "hit %d, smallest distance %f, radii %f", hit, least, r + s);
        if (hit && time > 0) {
            x = a.x + time * (b.x - a.x) - c.x - time * (d.x - c.x); y = a.y + time * (b.y - a.y) - c.y - time * (d.y - c.y); z = a.z + time * (b.z - a.z) - c.z - time * (d.z - c.z);
            near(sqrt(x * x + y * y + z * z), r + s, 1e-3, "distance at the time of contact");
        }
    }
}
static double along(const Vec3 *v, const Vec3 *axis) {
    return (v->x * axis->x + v->y * axis->y + v->z * axis->z) / sqrt(axis->x * axis->x + axis->y * axis->y + axis->z * axis->z);
}
static double length(const Vec3 *v) { return sqrt(v->x * v->x + v->y * v->y + v->z * v->z); }
/* Both bodies move the same way along the axis: momentum is kept and restitution scales the speed they part with. */
static void impacts(void) {
    int n;
    for (n = 0; n < 5000; n++) {
        Vec3 axis = random_vec(1), a = random_vec(9), b = random_vec(9), after_a, after_b;
        f32 mass_a = uniform(1, 9), mass_b = uniform(1, 9), bounce = uniform(0, 1);
        if (along(&a, &axis) < 0.1 || along(&b, &axis) < 0.1) continue;
        phys_calc_hit_vels(&axis, &a, &b, &after_a, &after_b, length(&a), length(&b), mass_a, mass_b, bounce, 0);
        near(mass_a * along(&after_a, &axis) + mass_b * along(&after_b, &axis), mass_a * along(&a, &axis) + mass_b * along(&b, &axis), 2e-3, "momentum");
        near(along(&after_b, &axis) - along(&after_a, &axis), bounce * (along(&a, &axis) - along(&b, &axis)), 1e-2, "speed after the impact");
    }
}
/* A sphere is visible unless it lies outside one of the planes through the eye and the edges of the screen, or behind the eye. */
static void frustums(void) {
    int n;
    static f32 stack[64][12];
    mathutilData->mtx_stack_ptr = (uintptr_t)stack + sizeof(stack);
    for (n = 0; n < 20000; n++) {
        FrustumVec eye = {0, 0, 0}, p;
        FrustumAngles angles = {0, 0, 0};
        f32 fov = uniform(20, 100), aspect = uniform(1, 2), r;
        double t = tan(fov * M_PI / 360), x, y;
        frustum_set_camera(&eye, &angles, fov, aspect, 0, 0);
        mathutil_mtxA_from_identity();
        p.x = uniform(-20, 20); p.y = uniform(-20, 20); p.z = uniform(-20, 20);
        r = n % 2 ? uniform(0, 9) : 0;
        x = (fabs(p.x) + p.z * t * aspect) / hypot(1, t * aspect); y = (fabs(p.y) + p.z * t) / hypot(1, t);     /* distance beyond the planes */
        if (fabs(x - r) > 0.02 && fabs(y - r) > 0.02)
            expect(test_sphere_in_frustum(&p, r) == (p.z <= r && x < r && y < r), "sphere %g %g %g, radius %g, fov %g", p.x, p.y, p.z, r, fov);
    }
}
int main(void) {
    game_scene_work = calloc(1, sizeof(*game_scene_work));
    av_system_mathutil_data = mathutilData;
    run("collision: segment distances against a numeric search", segments);
    run("collision: moving spheres against small steps", spheres);
    run("collision: impact speeds against momentum and restitution", impacts);
    run("collision: view frustum against the projection", frustums);
    return 0;
}
#endif
