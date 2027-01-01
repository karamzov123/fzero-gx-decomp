/* The course and motion areas of tools/consolidate/hostrun.py: the game loads courses, enemy lines, skeletons and motions
   from the retail disc (converted by hostconv.py) and answers queries on them. What the game holds is compared with the
   original big-endian file, read here by offset, and with what must be true of any course or skeleton. */
#include "hostrun.c"
#include "game/scene_work.h"
#include "mathutil_data.h"
void OSYieldThread(void) {}    /* som.c lets the music decoder run while it unpacks */

typedef struct File { const char *name; u8 *data; long size; } File;
static File files[1500];
static int file_count;
static File *open_file;

static File *find_file(const char *name) {
    int i;
    for (i = 0; i < file_count; i++)
        if (!strcmp(files[i].name, name)) return &files[i];
    return 0;
}
/* Arguments: name path name path ... */
static void read_files(int argc, char **argv) {
    for (; file_count < argc / 2; file_count++) {
        File *file = &files[file_count];
        FILE *f = fopen(argv[2 * file_count + 2], "rb");
        file->name = argv[2 * file_count + 1];
        fseek(f, 0, SEEK_END);
        file->size = ftell(f);
        rewind(f);
        file->data = malloc(file->size);
        if (fread(file->data, 1, file->size, f) != (size_t)file->size) abort();
        fclose(f);
    }
}

/* Stand-ins for what other files define. */
int __OSCurrHeap;
SceneWork *game_scene_work;
MathutilData *av_system_mathutil_data;
static f32 matrix_stack[64][12];
static long read_at;
s32 load_open(const char *path, void *handle) { read_at = 0; return (open_file = find_file(strrchr(path, '/') ? strrchr(path, '/') + 1 : path)) != 0; }
s32 load_get_size(void *handle) { return open_file->size; }
/* As from the disc: what lies behind the end of the file is not touched. */
s32 load_read(void *handle, void *to, u32 size, s32 offset) {
    long left = open_file->size - offset;
    memcpy(to, open_file->data + offset, left < size ? left : size);
    return size;
}
s32 load_close(void *handle) { return 1; }
void av_file_change_dir(const char *path) {}
void *alloc_from_heap(int heap, u32 size, const char *file, int line) { return malloc(size); }
void *alloc_zeroed_from_heap(int heap, u32 size, const char *file, int line) { void *p; return posix_memalign(&p, 32, size) ? 0 : memset(p, 0, size); }
void alloc_free_to_heap(int heap, void *block, const char *file, int line) { free(block); }
void mem_util_copy(void *to, const void *from, u32 size) { memcpy(to, from, size); }
void mem_util_set(void *to, int value, u32 size) { memset(to, value, size); }
void av_copy_memset_lc(void *to, int value, u32 size) { memset(to, value, size); }
void DCInvalidateRange(void *at, u32 size) {}
void OSPanic(const char *file, int line, const char *format, ...) { printf("    game panics: %s:%d %s\n", file, line, format); fflush(stdout); abort(); }
void OSReport(const char *format, ...) {}
double cos_double(double x) { return cos(x); }
static void start(void) {
    game_scene_work = calloc(1, sizeof(*game_scene_work));
    av_system_mathutil_data = mathutilData;
    mathutilData->mtx_stack_ptr = (uintptr_t)matrix_stack + sizeof(matrix_stack);
}

/* The original file: big-endian words by offset. */
static const u8 *big;
static u32 word(long at) { return (u32)big[at] << 24 | big[at + 1] << 16 | big[at + 2] << 8 | big[at + 3]; }
static u32 half(long at) { return big[at] << 8 | big[at + 1]; }
static float number(long at) { union { u32 u; float f; } v = {word(at)}; return v.f; }
static void same_words(const void *host, long at, int count, const char *what) {
    int i;
    for (i = 0; i < count; i++) expect(((const u32 *)host)[i] == word(at + 4 * i), "%s, word %d: %08x, the file says %08x", what, i, ((const u32 *)host)[i], word(at + 4 * i));
}
static void same_halves(const void *host, long at, int count, const char *what) {
    int i;
    for (i = 0; i < count; i++) expect(((const u16 *)host)[i] == half(at + 2 * i), "%s, half %d: %04x, the file says %04x", what, i, ((const u16 *)host)[i], half(at + 2 * i));
}
static double apart(const Vec3 *a, const Vec3 *b) { return sqrt(pow((double)a->x - b->x, 2) + pow((double)a->y - b->y, 2) + pow((double)a->z - b->z, 2)); }
static Vec3 column(const void *matrix, int n) { const f32 *m = matrix; Vec3 v = {m[n], m[4 + n], m[8 + n]}; return v; }
static double dot(const Vec3 *a, const Vec3 *b) { return (double)a->x * b->x + (double)a->y * b->y + (double)a->z * b->z; }

#ifdef HOSTRUN_COURSE
#include "game/course_data.h"
#include "game/main_rel/car_types.h"

extern CourseFile *stcoli_data;
void stcoli_load(s32 course, s32 load_skeletons), stcoli_unload(void);
void coli_calc_road_frames(f32 ratio, s32 index, void *curve_cache), coli_get_road_point(ColiProbe *, f32 x, Vec3 *out);
s32 coli_find_nearest_sect(Vec3 *pos, f32 *out_ratio), coli_find_sect_at_distance(f32 *out, f32 x, s32 start);
s32 coli_find_sect_on_branch(Vec3 *pos, f32 *ratio, s32 index, s32 branch, Vec3 *out_pos);
s32 coli_check_in_sect(Vec3 *pos, s32 idx, s32 branch), coli_walk_to_sect(Vec3 *pos, f32 *ratio, s32 idx, s32 *branch, s32 strict);
f32 coli_get_sect_ratio(Vec3 *pos, s32 idx, s32 branch), coli_get_road_width(ColiProbe *, f32 *);
void coli_calc_mtxA_on_road(ColiProbe *, s32 point_only, Vec3 *out, f32 pos, f32 width, f32 height_ratio);
u32 coli_sweep_road(Vec3 *end, Vec3 *start, u32 flags, s32 *sects, u32 count, TrackQuery *, CurveCache *);
s32 coli_sweep_course(Vec3 *end, Vec3 *start, f32 *t, Vec3 *normal, u32 flags, s32 *sects, s32 count, TrackQuery *, CurveCache *, CarBody *);

void background_free_skeletons(CourseObject *objects, s32 count) {}
static int course;
static char course_name[32];
s16 stage_get_course_id(void) { return course; }
u32 background_get_view_count_mask(void) { return 1; }
f32 main_float_max = 3.4028235e38f;

/* Runs `check` with every course loaded in turn. */
static void each_course(void (*check)(void)) {
    const char *group = current;
    for (course = 0; course < 100; course++) {
        char original[16];
        sprintf(original, "course%02d", course);
        if (!find_file(original)) continue;
        big = find_file(original)->data;
        sprintf(course_name, "course %02d", course);
        current = course_name;
        stcoli_load(course, 0);
        check();
        stcoli_unload();
    }
    current = group;
}
static CourseCheckpoint *checkpoint(int segment, int branch) { return &stcoli_data->segments[segment].checkpoints[branch]; }

static void same_nodes(const CourseTrackNode *node, long at, int count) {
    int i, k;
    for (; count > 0; count--, node++, at += 0x50) {
        long curves = word(at + 4);
        expect(node->flags == word(at) && node->child_count == word(at + 0xC) && node->branch == word(at + 0x4C), "track node at %lx", at);
        same_words(&node->scale, at + 0x14, 9, "track node");
        for (i = 0; i < 9; i++) {
            int keys = word(curves + 0x24 + 4 * i) ? word(curves + 4 * i) : 0;
            for (k = 0; k < keys; k++) same_words(&node->curves->keys[i][k], word(curves + 0x24 + 4 * i) + 20 * k, 5, "curve key");
        }
        if (word(at + 8)) same_words(node->wall_frame, word(at + 8), 13, "wall frame");
        same_nodes(node->children, word(at + 0x10), word(at + 0xC));
    }
}
static void same_file(void) {
    int i, k, kind;
    long cell = word(0x1C), at;
    expect(stcoli_data->segment_count == word(8) && stcoli_data->object_count == word(0x48) && *stcoli_data->length == number(word(0x90)), "counts and length");
    for (i = 0; i < stcoli_data->segment_count; i++) {
        at = word(0xC) + 12 * i;
        /* stcoli_patch_sect_joins changes planes of course 7 and joints of others */
        for (k = 0; k < word(at); k++) if (course != 7) same_words(checkpoint(i, k), word(at + 4) + 0x50 * k, 19, "checkpoint");
        if (!i || word(at + 8) != word(at - 4)) same_nodes(stcoli_data->segments[i].track, word(at + 8), 1);
    }
    for (kind = 0; kind < 28; kind++) {
        CourseCell *loaded = stcoli_data->cells;
        long grid = word(cell + (kind < 14 ? 0x28 : 0x7C - 14 * 4) + 4 * kind);
        s16 **lists = kind < 14 ? loaded->triangle_grids[kind] : loaded->quad_grids[kind - 14];
        for (i = 0; grid && i < loaded->columns * loaded->rows; i++) {
            long list = word(grid + 4 * i);
            for (k = 0; list; k++) {
                int size = kind < 14 ? 0x58 : 0x70, n = lists[i][k];
                same_halves(&lists[i][k], list + 2 * k, 1, "polygon list");
                if (n < 0) break;
                same_words((kind < 14 ? (u8 *)loaded->triangles : (u8 *)loaded->quads) + size * n, word(cell + (kind < 14 ? 0x24 : 0x78)) + size * n, size / 4, "polygon");
            }
        }
    }
    for (i = 0; i < stcoli_data->object_count; i++) {
        CourseObject *object = &stcoli_data->objects[i];
        at = word(0x54) + 0x40 * i;
        same_words(&object->pos, at + 0xC, 3, "object");
        same_halves(&object->rot_x, at + 0x18, 3, "object");
        same_words(&object->scale, at + 0x20, 4, "object");
        expect(!strcmp(object->models->lods->name, (const char *)big + word(word(word(at + 8) + 8) + 4)), "name of object %d", i);
        for (k = 0; object->anim && k < 11; k++) {
            const CourseObjectTrack *track = (const CourseObjectTrack *)object->anim->scale + k;    /* 11 tracks in a row */
            if (track->keys) same_words(track->keys, word(word(at + 0x30) + 0x1C + 24 * k + 0x14), 5 * track->count, "object curve");
        }
    }
}
static void loader(void) { each_course(same_file); }

/* Checkpoints in order: a segment joined to the next ends where that starts, or before it; distances run from 0 to the
   length without a hole; the last segment ends at the first except on the open courses and course 33. */
static void checkpoints(void) {
    int i, count = stcoli_data->segment_count;
    for (i = 0; i < count; i++) {
        CourseCheckpoint *here = checkpoint(i, 0), *next = checkpoint((i + 1) % count, 0);
        double gap = apart(&here->end, &next->start), forward = 0;
        near(sqrt(dot(&here->start_normal, &here->start_normal)), 1, 1e-3, "length of a normal");
        near(dot(&here->start, &here->start_normal) + here->start_distance, 0, 1e-2, "start on its plane");
        near(dot(&here->end, &here->end_normal) + here->end_distance, 0, 1e-2, "end on its plane");
        near(i + 1 < count ? next->track_start : *stcoli_data->length, here->track_end, 1e-4, "distance at the end");
        expect(here->track_start <= here->track_end && apart(&here->start, &here->end) <= 1.001 * (here->track_end - here->track_start) + 0.1 || !here->joins_next,
               "segment %d is %g long, but %g from end to end", i, here->track_end - here->track_start, apart(&here->start, &here->end));
        if (i + 1 < count) forward = -dot(&here->end_normal, &next->start) - here->end_distance;
        /* course 33 has a gap before its start, although it is not marked as open */
        if (i + 1 == count) expect((gap < 0.5) == !(stcoli_data->is_open || course == 33), "the course ends %g away from its start", gap);
        else if (here->joins_next && next->joins_previous) expect(gap < 0.5 || forward > -0.5, "segment %d of %d ends %g away from the next, %g ahead", i, count, gap, forward);
    }
}
static void order(void) { each_course(checkpoints); }

/* The centre line that the track curves give, at both ends of every segment. */
static void frames(void) {
    int i, end, branch;
    for (i = 0; i < stcoli_data->segment_count; i++)
        for (end = 0; end < 2; end++) {
            /* these checkpoints of course 27 lie up to 50 above or below the curves of the same file */
            int lifted = course == 27 && (i >= 34 && i <= 39 || i >= 471 && i <= 475);
            coli_calc_road_frames(end, i, NULL);
            for (branch = 0; branch < stcoli_data->segments[i].checkpoint_count; branch++) {
                Vec3 *want = end ? &checkpoint(i, branch)->end : &checkpoint(i, branch)->start, *got = &game_scene_work->coli.probes[branch].pos;
                expect(hypot(got->x - want->x, got->z - want->z) < 0.5 && (lifted || fabs(got->y - want->y) < 0.5), "segment %d end %d branch %d: %g %g %g, checkpoint %g %g %g", i, end, branch, got->x, got->y, got->z, want->x, want->y, want->z);
            }
        }
}
static void centre_line(void) { each_course(frames); }

/* Points of the centre line are found again. Segments are bounded by planes, so where the course bends or turns back the
   ratio is a little off the curve's, and near a boundary the neighbour is right too. */
static double side_distance(const Vec3 *pos, int segment) {
    CourseCheckpoint *here = checkpoint(segment, 0);
    Vec3 line = {here->end.x - here->start.x, here->end.y - here->start.y, here->end.z - here->start.z}, foot;
    double along = fmin(1, fmax(0, (dot(pos, &line) - dot(&here->start, &line)) / fmax(dot(&line, &line), 1e-9)));
    foot.x = here->start.x + along * line.x; foot.y = here->start.y + along * line.y; foot.z = here->start.z + along * line.z;
    return apart(pos, &foot) - (course == 8 ? 0 : here->width / 2);
}
/* the game leaves these segments of course 29 out when it looks for the nearest */
static int left_out(int i) { return course == 29 && (i >= 0x13 && i <= 0x25 || i >= 0x6B && i <= 0xDE || i >= 0xF1 && i <= 0x131); }
static void lookups(void) {
    int i, count = stcoli_data->segment_count;
    for (i = 0; i < 300; i++) {
        float distance = uniform(0, 0.9999f) * *stcoli_data->length, ratio, found;
        int segment = coli_find_sect_at_distance(&ratio, distance, rnd() % count), branch = 0, at, from;
        CourseCheckpoint *here = checkpoint(segment, 0);
        Vec3 pos, foot;
        near(here->track_start + ratio * (here->track_end - here->track_start), distance, 1e-4, "distance");
        if (ratio < 0.05 || ratio > 0.95 || segment == 0 || segment == count - 1 || stcoli_data->segments[segment].checkpoint_count > 1) continue;
        coli_calc_road_frames(ratio, segment, NULL);
        pos = game_scene_work->coli.probes[0].pos;
        expect(coli_check_in_sect(&pos, segment, 0) == segment, "segment %d does not contain its point", segment);
        near(coli_get_sect_ratio(&pos, segment, 0), ratio, 0.2, "ratio in the segment");
        from = segment + rnd() % 3 - 1;
        at = coli_walk_to_sect(&pos, &found, from, &branch, 0);
        expect(at >= 0 && abs(at - segment) <= 1 && coli_check_in_sect(&pos, at, branch) == at, "walk from %d reaches %d, not %d", from, at, segment);
        at = coli_find_sect_on_branch(&pos, &found, stcoli_data->is_open && from > segment ? segment : from, 0, &foot);
        expect(at >= 0 && abs(at - segment) <= 1 && coli_check_in_sect(&pos, at, 0) == at, "search from %d finds %d, not %d", from, at, segment);
        here = checkpoint(at, 0);
        near(apart(&foot, &here->start), found * apart(&here->end, &here->start), 1e-2, "point between the ends");
        at = coli_find_nearest_sect(&pos, &found);
        expect(!left_out(at), "nearest segment %d is one that the game leaves out", at);
        if (!left_out(segment)) expect(at >= 0 && side_distance(&pos, at) < side_distance(&pos, segment) + 0.01, "nearest segment %d, not %d", at, segment);
    }
}
static void find(void) { each_course(lookups); }

/* The height of a road that is curved across, from the file's Hermite keys. */
static double hermite(const BackgroundCurveKey *keys, int count, double t) {
    int i = 0;
    double s, d;
    if (count == 1 || t <= keys[0].time) return keys[0].value;
    if (t >= keys[count - 1].time) return keys[count - 1].value;
    while (i < count - 2 && t > keys[i + 1].time) i++;
    d = keys[i + 1].time - keys[i].time;
    s = (t - keys[i].time) / d;
    if (keys[i].type == 0) return keys[i].value;
    if (keys[i].type == 1) return keys[i].value + s * (keys[i + 1].value - keys[i].value);
    return (2 * s * s * s - 3 * s * s + 1) * keys[i].value + (3 * s * s - 2 * s * s * s) * keys[i + 1].value +
           d * ((s * s * s - 2 * s * s + s) * keys[i].tanOut + (s * s * s - s * s) * keys[i + 1].tanIn);
}
static const CourseTrackNode *find_node(const CourseTrackNode *node, u32 kind) {
    int i;
    const CourseTrackNode *found = node->flags & kind ? node : NULL;
    for (i = 0; !found && i < node->child_count; i++) found = find_node(&node->children[i], kind);
    return found;
}
/* The direction, and the point, x to the right and y up in the frame M. */
static Vec3 across(const f32 *m, double x, double y) { Vec3 v = {x * m[0] + y * m[1], x * m[4] + y * m[5], x * m[8] + y * m[9]}; return v; }
static Vec3 local(const f32 *m, double x, double y) { Vec3 v = across(m, x, y); v.x += m[3]; v.y += m[7]; v.z += m[11]; return v; }
/* Sweeps halfway through POINT from one side to the other. The game takes the ratio of the road's frame from the planes at
   the start (0x40000), so the path is moved along FRAME, which changes nothing across the road, until that is 0.5. */
static Vec3 point, normal;
static int sweep(int segment, int branch, const f32 *frame, u32 flags) {
    static CurveCache cache;
    Vec3 from = {point.x + normal.x, point.y + normal.y, point.z + normal.z}, to;
    s32 sects[4] = {segment, segment, segment, segment};
    double length = apart(&checkpoint(segment, branch)->start, &checkpoint(segment, branch)->end);
    int turn;
    for (turn = 0; turn < 20; turn++) {
        double off = (coli_get_sect_ratio(&from, segment, branch) - 0.5) * length;
        from.x += off * frame[2]; from.y += off * frame[6]; from.z += off * frame[10];
    }
    if (fabs(coli_get_sect_ratio(&from, segment, branch) - 0.5) > 1e-4) return -1;
    point.x = from.x - normal.x; point.y = from.y - normal.y; point.z = from.z - normal.z;
    to.x = point.x - normal.x; to.y = point.y - normal.y; to.z = point.z - normal.z;
    coli_calc_road_frames(0.5f, segment, NULL);
    return coli_sweep_road(&to, &from, flags | 0x40000, sects, stcoli_data->segments[segment].checkpoint_count, NULL, &cache);
}
static int skipped, met, walls, strips, slopes;
static void surface(void) {
    int i, lane;
    for (i = 0; i < stcoli_data->segment_count; i++)
        for (lane = -2; lane <= 2; lane++) {
            int count = stcoli_data->segments[i].checkpoint_count, hit, branch = count > 1 ? 1 + rnd() % (count - 1) : 0, other, shared = 0;
            f32 height, width, length;
            ColiProbe probe;
            ColiContact *answer = &game_scene_work->coli.hits[3];
            Vec3 up;
            double lift = 0;
            coli_calc_road_frames(0.5f, i, NULL);
            probe = game_scene_work->coli.probes[branch];
            for (other = 1; other < count; other++) shared |= other != branch && apart(&probe.pos, &game_scene_work->coli.probes[other].pos) < probe.scale.x;
            width = coli_get_road_width(&probe, &height);
            coli_calc_mtxA_on_road(&probe, 0, NULL, lane * 0.2f, width, height);
            up = column(mathutilData->mtxA, 1);
            length = sqrt(dot(&up, &up));
            if (probe.m_search & 0x200000) {
                const CourseTrackNode *node = find_node(stcoli_data->segments[i].track, 0x200000);
                const BackgroundCurveKey *keys = node->curves->keys[TRACK_POS_Y];
                int keys_count = node->curves->counts[TRACK_POS_Y];
                lift = probe.scale.y * (keys ? hermite(keys, keys_count, keys->time + (0.5 + lane * 0.2) * (keys[keys_count - 1].time - keys->time)) : node->pos.y);
            }
            point = local(mathutilData->mtxA[0], 0, lift);
            normal.x = up.x / length; normal.y = up.y / length; normal.z = up.z / length;
            hit = height < 0.1 ? -1 : sweep(i, branch, (f32 *)&probe, 1);
            if (hit < 0) { skipped++; continue; }
            met++;
            expect(hit, "segment %d lane %d: no hit, kind %x", i, lane, probe.m_search);
            /* where branches meet, the road of another one may lie there too, or a little higher */
            expect(answer->branch == branch ? apart(&answer->point, &point) < 0.05 : shared && answer->t < 0.52, "segment %d lane %d: hit %g away from the surface point, t %g, kind %x", i, lane, apart(&answer->point, &point), answer->t, probe.m_search);
            if (!(probe.m_search & 0x200000) && fabs(height - 1) < 0.01) expect(dot(&answer->normal, &normal) > 0.99, "segment %d lane %d: normal is off, cosine %g, kind %x", i, lane, dot(&answer->normal, &normal), probe.m_search);
        }
}
/* Strips (boost, dirt, ...) lie across a road node where the curve position is within their keys. */
static void find_strips(const CourseTrackNode *node, int segment, const ColiProbe *probe, double at) {
    int i;
    const CourseTrackCurves *curves = node->curves;
    double first = 1e30, last = 0, x, y;
    for (i = 0; i < node->child_count; i++) find_strips(&node->children[i], segment, probe, at);
    if (!(node->flags & 0x1E0000) || node->flags & 0x03E00002) return;
    for (i = 0; i < 9; i++) {
        const BackgroundCurveKey *keys = curves->keys[i];
        if (keys) { first = fmin(first, keys->time); last = fmax(last, keys[curves->counts[i] - 1].time); }
    }
    if (first < last && (at <= first || at >= last)) return;
    x = curves->keys[TRACK_POS_X] ? hermite(curves->keys[TRACK_POS_X], curves->counts[TRACK_POS_X], at) : node->pos.x;
    y = curves->keys[TRACK_POS_Y] ? hermite(curves->keys[TRACK_POS_Y], curves->counts[TRACK_POS_Y], at) : node->pos.y;
    point = local((f32 *)probe, x * probe->scale.x, y * probe->scale.y);
    normal = probe->up;
    if (sweep(segment, 0, (f32 *)probe, 0x200001) < 0) return;
    strips++;
    expect(game_scene_work->coli.surface_flags & node->flags & 0x1E0000, "segment %d: the strip %x is not felt, only %x", segment, node->flags, game_scene_work->coli.surface_flags);
}
/* Side walls stop a car up to their height, and the banks of course 38 lie beside the road. */
static void sides(void) {
    int i, side, high;
    for (i = 0; i < stcoli_data->segment_count; i++) {
        CourseSegment *segment = &stcoli_data->segments[i];
        const CourseTrackNode *road = find_node(segment->track, 0x02000000);
        ColiProbe probe;
        if (segment->checkpoint_count > 1) continue;
        coli_calc_road_frames(0.5f, i, NULL);
        probe = game_scene_work->coli.probes[0];
        if (road) find_strips(road, i, &probe, (checkpoint(i, 0)->curve_start + checkpoint(i, 0)->curve_end) / 2);
        for (side = 0; road && side < 2; side++) {
            int away = side ? 1 : -1;
            const f32 *frame = road->flags & 0x1000 << side ? road->wall_frame->mtx[0] : (f32 *)&probe;
            double edge = away * (frame == (f32 *)&probe ? probe.scale.x : road->wall_frame->width) / 2;
            double height = side ? road->right_height : road->left_height, tilt = (side ? 0x31C7 : 0xCCC) * M_PI / 0x8000;
            ColiContact *bank = &game_scene_work->coli.hits[4];
            for (high = 0; road->flags & 0x400 << side && high < 2; high++) {
                int hit;
                point = local(frame, edge, height * (high ? 1.1 : 0.9));
                normal = across(frame, -away, 0);
                hit = sweep(i, 0, frame, 4);
                if (hit < 0) continue;
                walls++;
                expect(hit == !high && (high || apart(&game_scene_work->coli.hits[2].point, &point) < 0.05), "segment %d: wall %d of height %g %s", i, side, height, high ? "stops what passes above it" : "is not met");
            }
            if (course != 38) continue;
            point = local(frame, edge + away * 5 * cos(tilt), (side ? 0 : height) - away * 5 * sin(tilt));
            normal = across(frame, sin(tilt), cos(tilt));
            if (sweep(i, 0, frame, 0x01000001) < 0) continue;
            slopes++;
            expect(bank->flags & 0xC00 && apart(&bank->point, &point) < 0.05 && dot(&bank->normal, &normal) > 0.999, "segment %d: the bank %d is not met, t %g", i, side, bank->t);
        }
    }
}
static void road(void) {
    each_course(surface);
    each_course(sides);
    expect(met > 9 * skipped && walls && strips && slopes, "%d points met, %d skipped, %d walls, %d strips, %d banks", met, skipped, walls, strips, slopes);
}

/* Walls, ground and so on: a short path through the middle of a polygon meets it halfway. Kinds 8 to 13 are swept with a
   sphere, which touches earlier. */
static int polygons_met, polygons_hidden;
static void polygons(void) {
    int kind, i, k;
    long cell = word(0x1C);
    float left = number(cell + 0x60), top = number(cell + 0x64), width = number(cell + 0x68), depth = number(cell + 0x6C);
    int columns = word(cell + 0x70), rows = word(cell + 0x74);
    for (kind = 0; kind < 22; kind++) {
        int corners = kind < 11 ? 3 : 4, bit = kind % 11, size = corners == 3 ? 0x58 : 0x70;
        long grid = word(cell + (corners == 3 ? 0x28 : 0x7C) + 4 * bit), list;
        for (i = 0; grid && i < columns * rows; i++)
            for (list = word(grid + 4 * i); list && half(list) != 0xFFFF; list += 2) {
                long at = word(cell + (corners == 3 ? 0x24 : 0x78)) + size * half(list);
                Vec3 middle = {0, 0, 0}, normal = {number(at + 4), number(at + 8), number(at + 12)}, from, to, got;
                f32 t;
                s32 sects[4] = {-1, -1, -1, -1};
                ColiContact *hit = &game_scene_work->coli.hits[4];
                for (k = 0; k < corners; k++) {
                    Vec3 corner = {number(at + 16 + 12 * k), number(at + 20 + 12 * k), number(at + 24 + 12 * k)};
                    expect(fabs(dot(&corner, &normal) + number(at)) < 0.1, "polygon %lx: corner %d is %g off its plane", at, k, dot(&corner, &normal) + number(at));
                    middle.x += corner.x / corners; middle.y += corner.y / corners; middle.z += corner.z / corners;
                }
                from.x = middle.x + normal.x; from.y = middle.y + normal.y; from.z = middle.z + normal.z;
                to.x = middle.x - normal.x; to.y = middle.y - normal.y; to.z = middle.z - normal.z;
                if (floor((from.x - left) / width) + columns * floor((from.z - top) / depth) != i) continue;
                /* the game looks at the other kinds only along with one of 0, 2 and 8 to 10 */
                expect(coli_sweep_course(&to, &from, &t, &got, 1 << bit | (bit < 8 && bit != 2), sects, 1, NULL, NULL, NULL), "polygon %lx of kind %d: no hit", at, bit);
                if (bit >= 8) continue;
                if (hit->t < 0.499 || hit->flags != 1 << bit || dot(&hit->normal, &normal) < 0.999) { polygons_hidden++; continue; }
                polygons_met++;
                expect(apart(&hit->point, &middle) < 0.05, "polygon %lx of kind %d: hit %g away, t %g", at, bit, apart(&hit->point, &middle), hit->t);
            }
    }
}
static void ground(void) {
    each_course(polygons);
    expect(polygons_met > 9 * polygons_hidden, "%d polygons met, %d behind another", polygons_met, polygons_hidden);
}

/* The computer's racing lines: the bytes of the file, and points that lie that far across the road. */
#include "game/race_select.h"
RaceSelect race_select;
extern s8 *enemy_ctrl_line_data;
extern f32 (*enemy_ctrl_line_points)[3], enemy_ctrl_line_step;
void enemy_ctrl_init(void *cars), enemy_ctrl_free(void);
s16 mode_current;
u32 replay_pick_random_seed(void) { return 1; }
u8 car_get_count(void) { return 0; }
s16 game_get_course_id(void) { return course; }
static void lines(void) {
    char name[16];
    File *line;
    int i, lane;
    sprintf(name, "line%02d.bin", course);
    line = find_file(name);
    enemy_ctrl_init(NULL);
    near(enemy_ctrl_line_step * 512, *stcoli_data->length, 1e-5, "length of a line");
    for (lane = 0; lane < 4; lane++)
        for (i = 0; i < 512; i++) {
            int across = line ? (s8)line->data[lane * 512 + i] : lane * 50 - 75, segment = 0, count;
            float *point = enemy_ctrl_line_points[lane * 512 + i], distance = i * enemy_ctrl_line_step;
            ColiProbe *probe;
            Vec3 at, right, up, *from;
            int flat;
            double x, y;
            expect(enemy_ctrl_line_data[lane * 512 + i] == across, "line %d at %d: %d, the file says %d", lane, i, enemy_ctrl_line_data[lane * 512 + i], across);
            while (segment + 1 < stcoli_data->segment_count && checkpoint(segment + 1, 0)->track_start <= distance) segment++;
            coli_calc_road_frames((distance - checkpoint(segment, 0)->track_start) / (checkpoint(segment, 0)->track_end - checkpoint(segment, 0)->track_start), segment, NULL);
            count = game_scene_work->coli.branch_record_count;
            probe = &game_scene_work->coli.probes[count == 1 ? 0 : lane % (count - 1) + 1];
            flat = !(probe->m_search & 0x02200000) && probe->scale.y / probe->scale.x < 0.05;     /* a pipe pressed flat */
            from = flat ? &probe->floor_pos : &probe->pos;
            at.x = point[0] - from->x; at.y = point[1] - from->y; at.z = point[2] - from->z;
            right = column(probe, 0); up = column(probe, 1);
            x = dot(&at, &right); y = dot(&at, &up);
            if (flat || probe->m_search & 0x02200000)
                expect(fabs(x - across / 256.0 * probe->road_flat_width) < 0.1 && fabs(y) < 0.1, "line %d at %d: %g across, %g up, the file says %g", lane, i, x, y, across / 256.0 * probe->road_flat_width);
            else if (probe->m_search & 0x00400000)
                near(hypot(fmax(0, fabs(x) - probe->capsule_flat_width / 2), y), probe->capsule_diameter / 2, 2e-2, "distance from a flat pipe's axis");
            else near(hypot(x / probe->scale.x, y / probe->scale.y), 0.5, 2e-2, "distance from a pipe's axis");
        }
    enemy_ctrl_free();
}
static void enemy_lines(void) { each_course(lines); }

#endif

#ifdef HOSTRUN_MOTION
#include "game/motion_list.h"

typedef struct MotaFile MotaFile;
MotaList *motasglist_create(MotaFile *file);
void skl_aim_joint_at(Skeleton *skeleton, u32 index, Vec3 *target);
void skl_blend_to_motion(Skeleton *skeleton, const MotionRange *range, u32 motion, u16 blend, u32 flags);

typedef double Mtx[3][4];
/* A skeleton and one of its motions as the original files give them. */
typedef struct Bone { int parent, flags; double bone[3]; Mtx turn, rest; const char *name; long keys[9]; int counts[9]; } Bone;
static Bone bones[128];
static int bone_count;
static const u8 *skeleton_file, *motion_file;

static void from_quat(Mtx m, long at) {
    double x = number(at), y = number(at + 4), z = number(at + 8), w = number(at + 12);
    Mtx got = {{1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)}, {2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)}, {2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)}};
    memcpy(m, got, sizeof(got));
}
static void turn(Mtx m, const Mtx by) {
    int i, k;
    Mtx old;
    memcpy(old, m, sizeof(old));
    for (i = 0; i < 3; i++) for (k = 0; k < 3; k++) m[i][k] = old[i][0] * by[0][k] + old[i][1] * by[1][k] + old[i][2] * by[2][k];
}
static void turn_axis(Mtx m, int axis, double degrees) {
    double c = cos(degrees * M_PI / 180), s = sin(degrees * M_PI / 180);
    int a = (axis + 1) % 3, b = (axis + 2) % 3;
    Mtx by = {{0}};
    by[axis][axis] = 1; by[a][a] = by[b][b] = c; by[a][b] = -s; by[b][a] = s;
    turn(m, by);
}
static void read_skeleton(void) {
    int i, k;
    long at = 4;
    big = skeleton_file;
    bone_count = half(0);
    for (i = 0; i < bone_count; i++) {
        Bone *bone = &bones[i];
        bone->parent = half(at); bone->flags = half(at + 2);
        from_quat(bone->turn, at + 4); from_quat(bone->rest, at + 20);
        for (k = 0; k < 3; k++) bone->bone[k] = number(at + 36 + 4 * k);
        bone->name = (const char *)big + at + 48;
        at += 48 + (strlen(bone->name) + 4) / 4 * 4;
    }
}
/* Its length, or -1 for a motion that ends before its last joint: the game reads the next one's bytes then. */
static int read_motion(int motion) {
    long at = word(8 + 4 * motion), end = 1L << 30;
    int i, k, length = half(at), count = half(at + 2);
    for (i = 0; i <= word(0); i++) if (word(4 + 4 * i) > at && word(4 + 4 * i) < end) end = word(4 + 4 * i);
    for (at += 4, i = 0; i < bone_count; i++) {
        int tracks = i < count ? half(at) : 0;
        if (i < count && at >= end) return -1;
        if (i < count) at += 4;
        for (k = 0; k < 9; k++) {
            bones[i].counts[k] = tracks >> k & 1 ? half(at) : 0;
            bones[i].keys[k] = at + 4;
            if (tracks >> k & 1) at += 4 + 16 * bones[i].counts[k];
        }
    }
    return length;
}
static double track(const Bone *bone, int which, double frame, double rest) {
    int i = 0, last = bone->counts[which] - 1;
    long at = bone->keys[which];
    double t, d, a, b;
    if (last < 0) return rest;
    if (frame <= half(at + 2)) return number(at + 4);
    while (i < last && half(at + 16 * i + 18) <= frame) i++;
    at += 16 * i;
    a = number(at + 4);
    if (i == last) return a;
    b = number(at + 20);
    d = half(at + 18) - half(at + 2);
    t = (frame - half(at + 2)) / d;
    if ((half(at) & 3) == 1) return a + t * (b - a);
    return a + t * t * (3 - 2 * t) * (b - a) + d / 30 * (t * (1 - t) * (1 - t) * number(at + 12) - t * t * (1 - t) * number(at + 24));
}
/* A limb of two bones bends to the side that flag 8 of the upper one says, seen along its root's z axis Z. */
static int limbs;
static void compare_bend(const Skeleton *skeleton, const SkeletonJoint *end, const Mtx *poses, const char *what) {
    const SkeletonJoint *middle = &skeleton->joints[end->parent], *root = &skeleton->joints[middle->parent];
    double to[3], out[3], length = 0, side = 0;
    int k;
    if (middle->flags & 2 || middle->parent == 0xFFFF || !(root->flags & 2) || end->flags & 0x100) return;
    for (k = 0; k < 3; k++) { to[k] = end->mtx[k][3] - root->mtx[k][3]; out[k] = middle->mtx[k][3] - root->mtx[k][3]; length += to[k] * to[k]; }
    for (k = 0; k < 3; k++) side += out[k] * (poses[middle->parent][(k + 1) % 3][2] * to[(k + 2) % 3] - poses[middle->parent][(k + 2) % 3][2] * to[(k + 1) % 3]);
    if (fabs(side) <= 0.05 * length || length < 0.4 * pow(middle->length + end->length, 2)) return;    /* straight, or folded more than it can */
    limbs++;
    expect(side > 0 == !!(middle->flags & 8), "%s: the limb of %s bends to the other side, %g", what, end->name, side / length);
}
/* Bones without limbs that reach for a point must stand where the files put them; the others keep their length. */
static void compare_pose(const Skeleton *skeleton, double frame, const char *what) {
    static Mtx poses[128];
    double scales[128][3];
    int bent[128] = {0}, i, k, n;
    for (i = 0; i < bone_count; i++)
        if (bones[i].flags & 1) for (n = i, k = 0; n != 0xFFFF && k < 4; k++, n = bones[n].parent) bent[n] = 1;
    for (i = 0; i < bone_count; i++) {
        Bone *bone = &bones[i];
        const SkeletonJoint *joint = &skeleton->joints[i];
        double place[3], reach = 0, wrong = 0;
        int root = bone->parent == 0xFFFF;
        Mtx m = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
        if (!root) { bent[i] |= bent[bone->parent]; if (!(bone->flags & 4)) memcpy(m, poses[bone->parent], sizeof(m)); }
        for (k = 0; k < 3; k++) place[k] = track(bone, 6 + k, frame, bone->bone[k]);
        if (bone->flags & 0x11) { place[0] = sqrt(bone->bone[0] * bone->bone[0] + bone->bone[1] * bone->bone[1] + bone->bone[2] * bone->bone[2]); place[1] = place[2] = 0; }
        for (k = 0; k < 3; k++) {
            if (!root) place[k] *= scales[bone->parent][k];
            reach += place[k] * place[k];
            scales[i][k] = track(bone, k, frame, 1) * (root || bone->flags & 4 ? 1 : scales[bone->parent][k]);
        }
        for (k = 0; k < 3; k++) m[k][3] = root ? place[k] : poses[bone->parent][k][3] + poses[bone->parent][k][0] * place[0] + poses[bone->parent][k][1] * place[1] + poses[bone->parent][k][2] * place[2];
        turn(m, bone->turn);
        if (bone->counts[3] + bone->counts[4] + bone->counts[5]) for (k = 2; k >= 0; k--) turn_axis(m, k, track(bone, 3 + k, frame, 0));
        else if (!(bone->flags & 4)) turn(m, bone->rest);
        memcpy(poses[i], m, sizeof(m));
        if (!root) {
            const f32 (*to)[4] = joint->mtx, (*of)[4] = skeleton->joints[bone->parent].mtx;
            near(sqrt(pow(to[0][3] - of[0][3], 2) + pow(to[1][3] - of[1][3], 2) + pow(to[2][3] - of[2][3], 2)), sqrt(reach), 1e-3, "length of a bone");
        }
        if (bone->flags & 1) compare_bend(skeleton, joint, poses, what);
        if (bent[i]) continue;
        for (k = 0; k < 3; k++) for (n = 0; n < 4; n++) wrong = fmax(wrong, fabs(joint->mtx[k][n] - m[k][n] * (n < 3 ? scales[i][n] : 1)));
        expect(wrong < 0.01 + 1e-5 * (fabs(m[0][3]) + fabs(m[1][3]) + fabs(m[2][3])), "%s, frame %g, bone %d %s (flags %x): %g off", what, frame, i, bone->name, bone->flags, wrong);
    }
}
static void *fresh(const File *file) { return memcpy(malloc(file->size), file->data, file->size); }

/* Runs `check` with every motion archive and the skeleton that its name stands for. */
static void each_archive(void (*check)(Skeleton *, const char *)) {
    int i, k;
    for (i = 0; i < file_count; i++) {
        char name[64], *end;
        Skeleton skeleton;
        SkeletonJoint *joints;
        MotionArchive *archive;
        File *body;
        snprintf(name, sizeof(name), "%s", files[i].name);
        if (!(end = strstr(name, ".mta")) || name[0] == '=') continue;
        strcpy(end, ".skl");
        if (!(body = find_file(name)) && (end = strstr(name, "_hand.skl"))) { strcpy(end, "_handl.skl"); body = find_file(name); }
        if (!body && (end = strrchr(name, '_'))) { strcpy(end, ".skl"); body = find_file(name); }
        if (!body || body->size < 8) continue;
        skeleton_file = body[1].data; motion_file = files[i + 1].data;      /* each converted file is followed by its original */
        memset(&skeleton, 0xAA, sizeof(skeleton));
        read_skeleton();
        memset(joints = malloc(bone_count * sizeof(*joints)), 0xAA, bone_count * sizeof(*joints));
        big = motion_file;
        skl_init(&skeleton, joints, (u16 *)body->data);
        skl_set_motion_table(&skeleton, archive = fresh(&files[i]));
        for (k = 0; k < bone_count; k++) expect(!strcmp(joints[k].name, bones[k].name), "%s: name of bone %d", files[i].name, k);
        check(&skeleton, files[i].name);
        free(joints); free(archive);
    }
}
static void poses(Skeleton *skeleton, const char *name) {
    int motion, i, k, count = word(0);
    for (motion = 0; motion < count; motion++) {
        int length = read_motion(motion);
        if (length < 0) continue;
        skl_set_motion(skeleton, NULL, motion);
        expect(skeleton->motion.end == length, "%s, motion %d: length %d, the file says %d", name, motion, skeleton->motion.end, length);
        for (k = 0; k < 3; k++) {
            float frame = k == 0 ? 0 : k == 1 ? uniform(0, length) : length;
            skeleton->motion.frame = frame;
            skl_update(skeleton);
            compare_pose(skeleton, frame, name);
        }
        for (i = 0; i < bone_count; i++) {      /* from the z axis, not from the place: a listed fault of the original */
            const void *m = skeleton->joints[i].mtx;
            Vec3 target = {uniform(-50, 50), uniform(-50, 50), uniform(-50, 50)}, axis = column(m, 2), x = column(m, 0);
            if (fabs(dot(&x, &x) - 1) > 1e-3) continue;
            skl_aim_joint_at(skeleton, i, &target);
            x = column(m, 0);
            near(dot(&x, &target) - dot(&x, &axis), apart(&target, &axis), 1e-3, "aim of a joint");
        }
        if (length > 2) {
            MotionRange part = {.start = 1, .end = length - 1, .restart = 1};
            skl_set_motion(skeleton, &part, motion);
            expect(skeleton->motion.start == 1 && skeleton->motion.end == length - 1 && skeleton->motion.frame == 1, "%s, motion %d: part from %d to %d", name, motion, skeleton->motion.start, skeleton->motion.end);
        }
    }
}
/* A new motion starts from the pose the old one had, is as far from that as from its own halfway, and ends in its own. */
static void blends(Skeleton *skeleton, const char *name) {
    int motion, i, k, n, count = word(0);
    for (motion = 1; motion < count; motion++) {
        f32 before[128][3][4], half[128][3][4];
        double wrong = 0;
        if (read_motion(motion) < 0 || read_motion(motion - 1) < 0) continue;
        skl_set_motion(skeleton, NULL, motion - 1);
        skl_update(skeleton);
        for (i = 0; i < bone_count; i++) memcpy(before[i], skeleton->joints[i].mtx, sizeof(before[i]));
        skl_blend_to_motion(skeleton, NULL, motion, 4, 0);
        for (k = 0; k < 5; k++) {
            skeleton->motion.frame = 0;
            skl_update(skeleton);
            for (i = 0; k == 0 && i < bone_count; i++) for (n = 0; n < 12; n++) wrong = fmax(wrong, fabs(skeleton->joints[i].mtx[n / 4][n % 4] - before[i][n / 4][n % 4]));
            for (i = 0; k == 2 && i < bone_count; i++) memcpy(half[i], skeleton->joints[i].mtx, sizeof(half[i]));
        }
        for (i = 0; i < bone_count; i++)
            for (n = 0; n < (i ? 3 : 4); n++) {
                Vec3 first = column(before[i], n), middle = column(half[i], n), last = column(skeleton->joints[i].mtx, n);
                near(apart(&first, &middle), apart(&middle, &last), 1e-2, "halfway through a blend");
            }
        expect(wrong < 0.02, "%s: the blend to motion %d starts %g away", name, motion, wrong);
        read_motion(motion);
        compare_pose(skeleton, 0, name);
    }
}
static void motions(void) { each_archive(poses); expect(limbs, "no limb bends"); }
static void blending(void) { each_archive(blends); }

/* Motion lists: every motion found by name, and the keys on both sides of a frame. */
static void lists(void) {
    static u16 many[512] = {0, 0, 20};      /* an empty file of 20 motions: the retail ones have too few to show a wrong size */
    int i, k, slot, step;
    MotaList *list = motasglist_create((MotaFile *)many);
    list->flags |= MOTA_SHARED_SKELETON | MOTA_ARRAY;
    motasglist_free(list);
    for (i = 0; i < file_count; i++) {
        char name[64], *end;
        MotaFile *file;
        MotionArchive *archive;
        SkeletonJoint joint = {0};
        Skeleton none = {.joints = &joint};
        long at, names;
        snprintf(name, sizeof(name), "%s", files[i].name);
        if (!(end = strstr(name, "_common.mal")) || name[0] == '=') continue;
        strcpy(end, "_test.mta");
        if (!find_file(name)) continue;
        big = files[i + 1].data;
        list = motasglist_create(file = fresh(&files[i]));
        motasglist_set_motion_table(list, archive = fresh(find_file(name)));
        list->skeleton = &none;
        list->flags |= MOTA_SHARED_SKELETON | MOTA_ARRAY;
        names = word(0x1C);
        expect(list->motion_count == half(4) && list->group_count == big[6] && list->slot_count == big[0x21], "%s: counts", files[i].name);
        for (k = 0; k < list->motion_count; k++) {
            MotaMotion *motion = &list->motions[k];
            const char *want = (const char *)big + names + word(word(8) + 36 * k + 28);
            char *found = archive->names.strings;
            for (step = 0; step < motion->motion; step++) found += strlen(found) + 1;
            expect(!strcmp(found, want) || !motion->motion, "%s: motion %d is %s, not %s", files[i].name, k, found, want);
        }
        for (at = word(0x24), k = 0; k < list->group_count; k++, at += 8) {
            expect(list->groups[k].count == half(at + 2) && !strcmp(list->groups[k].name, (const char *)big + names + word(at + 4)), "%s: group %d", files[i].name, k);
            list->group = k;
            for (slot = 0; slot < list->slot_count && list->groups[k].count; slot++) {
                long range = word(12) + 4 * (half(at) * list->slot_count + slot), keys = word(20) + 16 * half(range + 2);
                int count = big[range + 1];
                for (step = 0; count && step < 8; step++) {
                    int next = 0, frame = none.motion.frame = rnd() % (half(keys + 16 * count - 14) + 2);
                    while (next < count && half(keys + 16 * next + 2) <= frame) next++;
                    motasglist_update(list);
                    expect(list->next_keys[slot].frame == half(keys + 16 * (next % count) + 2) && list->current_keys[slot].frame == half(keys + 16 * ((next + count - 1) % count) + 2), "%s: keys around frame %d", files[i].name, frame);
                }
            }
        }
        motasglist_free(list);
        free(file); free(archive);
    }
}
#endif

int main(int argc, char **argv) {
    read_files(argc, argv);
    start();
#ifdef HOSTRUN_COURSE
    run("course: loaded data against the file", loader);
    run("course: checkpoints in order, on their planes, closed loop", order);
    run("course: track curves against the checkpoints", centre_line);
    run("course: segment of a point or distance", find);
    run("course: road surface, side walls, strips", road);
    run("course: polygons of walls and ground", ground);
    run("course: racing lines of the computer", enemy_lines);
#else
    run("motion: poses against the file", motions);
    run("motion: blend from one motion to the next", blending);
    run("motion: motion lists", lists);
#endif
    return 0;
}
