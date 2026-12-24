/* Execution checks of the host build, one program per area (HOSTRUN_<AREA>); tools/consolidate/hostrun.py builds them.
   Expected values come from the meaning of each operation, in double precision or from the host's libc and libm. */
#define _GNU_SOURCE
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "types.h"

static int failures, checks;
static const char *current;

static void expect(int ok, const char *format, ...) {
    checks++;
    if (ok) return;
    if (failures++ < 3) {
        va_list args;
        va_start(args, format);
        printf("    %s: ", current);
        vprintf(format, args);
        printf("\n");
        va_end(args);
    }
}

static void near(double got, double want, double tolerance, const char *what) {
    double scale = fabs(want) > 1.0 ? fabs(want) : 1.0;
    expect(fabs(got - want) <= tolerance * scale || (got != got && want != want), "%s: got %.9g, want %.9g", what, got, want);
}

/* Runs one group in a child, so that a crash or a sanitizer abort does not hide the others. */
static void run_known(const char *name, void (*group)(void), const char *known) {
    int status;
    fflush(stdout);
    if (fork() == 0) {
        alarm(20);
        current = name;
        group();
        printf("%s %s (%d checks, %d wrong)\n", failures ? "DIFF" : "ok", name, checks, failures);
        fflush(stdout);
        _exit(failures != 0);
    }
    wait(&status);
    if (!WIFEXITED(status) || WEXITSTATUS(status) > 1) printf("CRASH %s\n", name);
    if (known && (!WIFEXITED(status) || WEXITSTATUS(status))) printf("    known: %s\n", known);
}
static void run(const char *name, void (*group)(void)) { run_known(name, group, 0); }

static unsigned seed = 12345;
static unsigned rnd(void) { seed = seed * 1103515245u + 12345u; return seed >> 8; }
static float uniform(float lo, float hi) { return lo + (hi - lo) * (float)(rnd() % 1000001) / 1000000.0f; }
/* One rounding of a * b + c to single precision, as fmadds. */
static float fused(float a, float b, float c) { return (float)((double)a * (double)b + (double)c); }

#ifdef HOSTRUN_MATH
#include "game/vec3.h"
#include "mathutil_lc.h"
#include "mathutil_data.h"
#include "mathutil.h"
#include "ppc_intrinsics.h"
#include "psvec.h"
#include "psvec_fill.h"
#include "psvec_madd.h"
#include "psvec_set_xyz.h"
#include "psvec_sub_vec3.h"
#include "psvec_copy6.h"
#include "mathutil_cross_3.h"
#include "mathutil_distance_2d.h"
#include "mathutil_dot_3.h"
#include "mathutil_mtxA_get_translate_vec.h"
#include "mathutil_mtxA_get_translate_cols.h"
#include "mathutil_mtxA_point_z.h"
#include "mathutil_mtxA_set_translate.h"
#include "mathutil_mtxA_set_translate_at.h"
#include "mathutil_mtxA_translate_col.h"
#include "mathutil_mtxA_translate_y.h"
#include "mathutil_mtxA_y_axis_scaled.h"
#include "mathutil_mtxA_z_axis_scaled.h"
#include "mathutil_sum_of_sq_2.h"
#include "mathutil_vec_cross_prod.h"
#include "mathutil_vec_distance_sq.h"
#include "mathutil_vec_dot_prod.h"
#include "mathutil_vec_sq_distance.h"
#include "../../src/dol/mtx/mtx.c"

typedef struct { f32 x, y, z, w; } Quat;

f32 mathutil_sqrt(f32), mathutil_rsqrt(f32), mathutil_rsqrt_and_sqrt(f32, f32 *);
f32 mathutil_sin(s32), mathutil_tan(s32);
void mathutil_sin_cos(s16, f32 *);
s32 mathutil_atan2(f32, f32);
s16 mathutil_atan(f32), mathutil_asin(f32), mathutil_acos(f32);
f32 mathutil_vec_cos_between(const f32 *, const f32 *), mathutil_vec_normalize_len(void *);
void mathutil_vec_set_len(const f32 *, f32 *, f32), mathutil_vec_lerp(Vec3 *, Vec3 *, Vec3 *, f32);
void mathutil_mtxA_from_identity(void), mathutil_mtx_from_identity(void *), mathutil_mtxA_set_3x3_identity(void);
void mathutil_mtxA_from_translate(void *), mathutil_mtxA_from_scale(const f32 *);
void mathutil_mtxA_from_rotate_x(s16), mathutil_mtxA_from_rotate_y(s16), mathutil_mtxA_from_rotate_z(s16);
void mathutil_mtxA_set_3x3_rotate_y(s32), mathutil_mtxA_set_3x3_rotate_z(s32);
void mathutil_mtxA_from_mtxB_translate(void *), mathutil_mtxA_normalize_axes(void);
void mathutil_mtxA_push(void), mathutil_mtxA_pop(void), mathutil_mtxA_peek(void), mathutil_mtx_stack_drop(void);
void mathutil_mtxA_to_mtx(void *), mathutil_mtxA_from_mtx(void *), *mathutil_mtxA_get_3x3(void *), mathutil_mtxA_set_3x3(void *);
void mathutil_mtxA_from_mtxB(void), mathutil_mtxA_to_mtxB(void), mathutil_mtx_mult(void *, void *, void *);
void mathutil_mtxA_invert(void), mathutil_mtxA_rigid_invert(void);
void mathutil_mtxA_mult_right(void *), mathutil_mtxA_mult_left(void *);
void mathutil_mtxA_translate(void *), mathutil_mtxA_translate_neg(Vec3 *), mathutil_mtxA_scale(void *);
void mathutil_mtxA_tf_point(void *, void *), mathutil_mtxA_tf_vec(void *, void *);
void mathutil_mtxA_rigid_inv_tf_point(void *, void *), mathutil_mtxA_rigid_inv_tf_vec(void *, void *), mathutil_mtxA_rigid_inv_tf_origin(void *);
void mathutil_mtxA_rotate_x(s32), mathutil_mtxA_rotate_y(s32), mathutil_mtxA_rotate_z(s32);
void mathutil_mtxA_from_quat(void *), mathutil_quat_mult(f32 *, f32 *, f32 *), mathutil_mtxA_to_quat(f32 *);
void mathutil_quat_from_axis_angle(Quat *, Vec3 *, s32), mathutil_quat_normalize(Quat *);
void mathutil_quat_from_two_vecs(f32 *, Vec3 *, Vec3 *), mathutil_quat_slerp(Quat *, Quat *, Quat *, f32);
void mathutil_calc_look_at_euler(Vec3 *, Vec3 *, s16 *), mathutil_vec_to_euler(const Vec3 *, s16 *);
f32 mathutil_euler_to_vec(s16 *, f32, f32 *);
void mathutil_mtxA_from_view_look_at(Vec3 *, Vec3 *), mathutil_mtxA_from_view_look_at_roll(Vec3 *, Vec3 *, s16);
void mathutil_mtxA_from_view_look_at_up(Vec3 *, Vec3 *, Vec3 *);
void mathutil_mtxA_to_yaw_pitch_roll(s16 *, s16 *, s16 *), mathutil_mtxA_to_euler_yxz(s16 *), mathutil_mtxA_to_roll_yaw_pitch(s16 *, s16 *, s16 *);
void mathutil_mtxA_to_euler_zyx(s16 *);
f32 mathutil_set_screen_size(f32, f32);
void mathutil_mtxA_project_to_screen(void *, Vec3 *, f32), mathutil_mtxA_project_to_ndc(void *, Vec3 *, f32);
void mathutil_mtx_slerp_rotation(f32, f32 (*)[4], f32 (*)[4], f32 (*)[4]);
void mathutil_mtx_nlerp_rotation(f32, void *, void *, void *);
s32 mathutil_str_equal(const char *, const char *), mathutil_strn_equal(const char *, const char *, s32);
f32 spline_eval(s32, f32 *, f32 *, f32 *, f32);
void spline_init(u32, f32 *, f32 *, f32 *), spline_squad_eval(void *, u32, f32, f32 *, void *);
void spline_quat_log(f32 *, f32 *), spline_quat_exp(f32 *, f32 *), spline_quat_slerp(f32 *, f32 *, f32 *, f32);
void C_MTXFrustum(void *, f32, f32, f32, f32, f32, f32), C_MTXPerspective(f32 *, f32, f32, f32, f32), C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);

/* Stand-ins for what other files define. */
MathutilData *av_system_mathutil_data;
int __OSCurrHeap;
void *alloc_zeroed_from_heap(int heap, u32 size, const char *file, int line) { return calloc(1, size); }
void alloc_free_to_heap(int heap, void *p, const char *file, int line) { free(p); }
double cos_double(double x) { return cos(x); }

#define TURN (3.14159265358979323846 / 32768.0)
typedef struct { double m[3][4]; } M;
static M identity(void) { M r = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}}}; return r; }
static M mul(M a, M b) {
    M r;
    int i, j;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 4; j++) r.m[i][j] = a.m[i][0] * b.m[0][j] + a.m[i][1] * b.m[1][j] + a.m[i][2] * b.m[2][j] + (j == 3 ? a.m[i][3] : 0);
    return r;
}
static M translation(double x, double y, double z) { M r = identity(); r.m[0][3] = x; r.m[1][3] = y; r.m[2][3] = z; return r; }
static M scaling(double x, double y, double z) { M r = identity(); r.m[0][0] = x; r.m[1][1] = y; r.m[2][2] = z; return r; }
/* Right-handed rotation about axis 0, 1 or 2. */
static M rotation(int axis, int angle) {
    M r = identity();
    int i = (axis + 1) % 3, j = (axis + 2) % 3;
    double c = cos((s16)angle * TURN), s = sin((s16)angle * TURN);
    r.m[i][i] = c; r.m[i][j] = -s; r.m[j][i] = s; r.m[j][j] = c;
    return r;
}
static M quat_matrix(double x, double y, double z, double w) {
    double s = 2.0 / (x * x + y * y + z * z + w * w);
    M r = {{{1 - s * (y * y + z * z), s * (x * y - w * z), s * (x * z + w * y), 0},
            {s * (x * y + w * z), 1 - s * (x * x + z * z), s * (y * z - w * x), 0},
            {s * (x * z - w * y), s * (y * z + w * x), 1 - s * (x * x + y * y), 0}}};
    return r;
}
static void same(const void *got, M want, double tolerance, const char *what) {
    const f32 *g = got;
    int i;
    for (i = 0; i < 12; i++) near(g[i], want.m[i / 4][i % 4], tolerance, what);
}
#define A ((f32 *)mathutilData->mtxA)
#define B ((f32 *)mathutilData->mtxB)
/* A general affine matrix into `out` and its reference. */
static M random_matrix(f32 *out) {
    M r;
    int i;
    do {
        double d;
        for (i = 0; i < 12; i++) r.m[i / 4][i % 4] = out[i] = uniform(-2, 2);
        d = r.m[0][0] * (r.m[1][1] * r.m[2][2] - r.m[1][2] * r.m[2][1]) - r.m[0][1] * (r.m[1][0] * r.m[2][2] - r.m[1][2] * r.m[2][0]) +
            r.m[0][2] * (r.m[1][0] * r.m[2][1] - r.m[1][1] * r.m[2][0]);
        if (fabs(d) > 0.5) return r;
    } while (1);
}
static M random_rigid(f32 *out) {
    M r = mul(mul(translation(uniform(-9, 9), uniform(-9, 9), uniform(-9, 9)), rotation(1, rnd())), mul(rotation(0, rnd()), rotation(2, rnd())));
    int i;
    for (i = 0; i < 12; i++) out[i] = (f32)r.m[i / 4][i % 4];
    return r;
}
static void point(const void *got, M m, double x, double y, double z, double w, const char *what) {
    const f32 *g = got;
    int i;
    for (i = 0; i < 3; i++) near(g[i], m.m[i][0] * x + m.m[i][1] * y + m.m[i][2] * z + m.m[i][3] * w, 2e-5, what);
}
static void setup(void) {
    static f32 stack[64][12];
    av_system_mathutil_data = mathutilData;
    mathutilData->mtx_stack_base = (uintptr_t)stack;
    mathutilData->mtx_stack_ptr = (uintptr_t)stack + sizeof(stack);
}

static void roots_and_tables(void) {
    int i;
    f32 sc[2], r, root;
    for (i = 0; i < 20000; i++) {
        f32 x = i < 100 ? (f32)i : uniform(0.0001f, 100000.0f);
        near(mathutil_sqrt(x), sqrt(x), 3e-7, "sqrt");
        if (x == 0) continue;
        near(mathutil_rsqrt(x), 1 / sqrt(x), 3e-7, "rsqrt");
        r = mathutil_rsqrt_and_sqrt(x, &root);
        near(r, 1 / sqrt(x), 3e-7, "rsqrt_and_sqrt r");
        near(root, sqrt(x), 3e-7, "rsqrt_and_sqrt root");
    }
    expect(mathutil_sqrt(-1) == 0 && mathutil_sqrt(INFINITY) == INFINITY && mathutil_rsqrt(0) == INFINITY, "sqrt specials");
    for (i = -32768; i < 32768; i++) {
        near(mathutil_sin(i), sin(i * TURN), 2e-7, "sin");
        mathutil_sin_cos((s16)i, sc);
        near(sc[0], sin(i * TURN), 2e-7, "sin_cos s");
        near(sc[1], cos(i * TURN), 2e-7, "sin_cos c");
        if (fabs(cos(i * TURN)) > 0.01) near(mathutil_tan(i), tan(i * TURN), 2e-5, "tan");
    }
}
static double angle_error(int got, double want) { return fabs(remainder(got - want, 65536.0)); }
static void arc_functions(void) {
    int i;
    for (i = 0; i < 200000; i++) {
        f32 y = uniform(-10, 10), x = uniform(-10, 10), c = uniform(-1, 1);
        if (i < 81) { y = i / 9 - 4; x = i % 9 - 4; }
        if (x != 0 || y != 0) expect(angle_error(mathutil_atan2(y, x), atan2(y, x) / TURN) <= 1.5, "atan2(%g, %g) = %d", y, x, mathutil_atan2(y, x));
        expect(angle_error(mathutil_atan(y), atan(y) / TURN) <= 1.5, "atan(%g) = %d", y, mathutil_atan(y));
        expect(angle_error(mathutil_asin(c), asin(c) / TURN) <= 2.5, "asin(%g) = %d", c, mathutil_asin(c));
        expect(angle_error(mathutil_acos(c), acos(c) / TURN) <= 2.5, "acos(%g) = %d", c, mathutil_acos(c));
    }
}
static void vectors(void) {
    int n;
    for (n = 0; n < 5000; n++) {
        f32 a[3], b[3], o[3], len = uniform(-5, 5), t = uniform(0, 1), d;
        double la, lb, dot = 0;
        int i;
        for (i = 0; i < 3; i++) { a[i] = uniform(-20, 20); b[i] = uniform(-20, 20); dot += (double)a[i] * b[i]; }
        la = sqrt((double)a[0] * a[0] + (double)a[1] * a[1] + (double)a[2] * a[2]);
        lb = sqrt((double)b[0] * b[0] + (double)b[1] * b[1] + (double)b[2] * b[2]);
        near(mathutil_vec_cos_between(a, b), dot / la / lb, 2e-6, "cos_between");
        mathutil_vec_set_len(a, o, len);
        for (i = 0; i < 3; i++) near(o[i], a[i] / la * len, 2e-6, "set_len");
        mathutil_vec_lerp((Vec3 *)a, (Vec3 *)b, (Vec3 *)o, t);
        for (i = 0; i < 3; i++) near(o[i], a[i] + (double)t * (b[i] - a[i]), 2e-6, "lerp");
        memcpy(o, a, sizeof(o));
        d = mathutil_vec_normalize_len(o);
        near(d, la, 2e-6, "normalize length");
        for (i = 0; i < 3; i++) near(o[i], a[i] / la, 2e-6, "normalize");
    }
}
static void matrices(void) {
    int n;
    setup();
    for (n = 0; n < 3000; n++) {
        f32 m[12], k[12], o[12], v[3], w[3], q[4];
        int angle = rnd(), i;
        M a, b, t;
        for (i = 0; i < 3; i++) v[i] = uniform(-10, 10);
        for (i = 0; i < 4; i++) q[i] = uniform(-1, 1);
        t = translation(v[0], v[1], v[2]);
        mathutil_mtxA_from_identity(); same(A, identity(), 0, "from_identity");
        mathutil_mtx_from_identity(o); same(o, identity(), 0, "mtx_from_identity");
        mathutil_mtxA_from_translate(v); same(A, t, 0, "from_translate");
        mathutil_mtxA_from_scale(v); same(A, scaling(v[0], v[1], v[2]), 0, "from_scale");
        mathutil_mtxA_from_rotate_x(angle); same(A, rotation(0, angle), 2e-6, "from_rotate_x");
        mathutil_mtxA_from_rotate_y(angle); same(A, rotation(1, angle), 2e-6, "from_rotate_y");
        mathutil_mtxA_from_rotate_z(angle); same(A, rotation(2, angle), 2e-6, "from_rotate_z");
#define APPLY(call, expected, what) \
    a = random_matrix(A); call; same(A, expected, 2e-5, what)
        APPLY(mathutil_mtxA_rotate_x(angle), mul(a, rotation(0, angle)), "rotate_x");
        APPLY(mathutil_mtxA_rotate_y(angle), mul(a, rotation(1, angle)), "rotate_y");
        APPLY(mathutil_mtxA_rotate_z(angle), mul(a, rotation(2, angle)), "rotate_z");
        APPLY(mathutil_mtxA_translate(v), mul(a, t), "translate");
        APPLY(mathutil_mtxA_translate_neg((Vec3 *)v), mul(a, translation(-v[0], -v[1], -v[2])), "translate_neg");
        APPLY(mathutil_mtxA_scale(v), mul(a, scaling(v[0], v[1], v[2])), "scale");
        b = random_matrix(k);
        APPLY(mathutil_mtxA_mult_right(k), mul(a, b), "mult_right");
        APPLY(mathutil_mtxA_mult_left(k), mul(b, a), "mult_left");
        APPLY(mathutil_mtx_mult(A, A, A), mul(a, a), "mtx_mult aliased");
        a = random_matrix(A); mathutil_mtxA_set_3x3_identity(); t = identity(); for (i = 0; i < 3; i++) t.m[i][3] = a.m[i][3]; same(A, t, 2e-6, "set_3x3_identity");
        a = random_matrix(A); mathutil_mtxA_set_3x3_rotate_y(angle); t = rotation(1, angle); for (i = 0; i < 3; i++) t.m[i][3] = a.m[i][3]; same(A, t, 2e-6, "set_3x3_rotate_y");
        a = random_matrix(A); mathutil_mtxA_set_3x3_rotate_z(angle); t = rotation(2, angle); for (i = 0; i < 3; i++) t.m[i][3] = a.m[i][3]; same(A, t, 2e-6, "set_3x3_rotate_z");
        a = random_matrix(A);
        mathutil_mtxA_tf_point(v, w); point(w, a, v[0], v[1], v[2], 1, "tf_point");
        mathutil_mtxA_tf_vec(v, w); point(w, a, v[0], v[1], v[2], 0, "tf_vec");
        memcpy(w, v, sizeof(w)); mathutil_mtxA_tf_point(w, w); point(w, a, v[0], v[1], v[2], 1, "tf_point aliased");
        mathutil_mtxA_invert();
        { M inv; for (i = 0; i < 12; i++) inv.m[i / 4][i % 4] = A[i]; for (i = 0; i < 12; i++) o[i] = (f32)mul(a, inv).m[i / 4][i % 4]; same(o, identity(), 2e-3, "A * invert(A)"); }
        a = random_rigid(A);
        mathutil_mtxA_rigid_inv_tf_point(v, w); { f32 back[3]; mathutil_mtxA_tf_point(w, back); for (i = 0; i < 3; i++) near(back[i], v[i], 5e-5, "rigid_inv_tf_point"); }
        mathutil_mtxA_rigid_inv_tf_vec(v, w); { f32 back[3]; mathutil_mtxA_tf_vec(w, back); for (i = 0; i < 3; i++) near(back[i], v[i], 5e-5, "rigid_inv_tf_vec"); }
        mathutil_mtxA_rigid_inv_tf_origin(w); { f32 back[3]; mathutil_mtxA_tf_point(w, back); for (i = 0; i < 3; i++) near(back[i], 0, 5e-5, "rigid_inv_tf_origin"); }
        mathutil_mtxA_rigid_invert(); { M inv; for (i = 0; i < 12; i++) inv.m[i / 4][i % 4] = A[i]; for (i = 0; i < 12; i++) o[i] = (f32)mul(a, inv).m[i / 4][i % 4]; same(o, identity(), 5e-5, "A * rigid_invert(A)"); }
        a = random_matrix(A);
        mathutil_mtxA_push(); random_matrix(A); mathutil_mtxA_peek(); same(A, a, 1e-6, "peek");
        random_matrix(A); mathutil_mtxA_pop(); same(A, a, 1e-6, "pop");
        mathutil_mtxA_push(); mathutil_mtx_stack_drop(); expect((mathutilData->mtx_stack_ptr - mathutilData->mtx_stack_base) == 64 * 48, "stack pointer");
        mathutil_mtxA_to_mtx(o); same(o, a, 1e-6, "to_mtx");
        mathutil_mtxA_to_mtxB(); same(B, a, 1e-6, "to_mtxB");
        random_matrix(A); mathutil_mtxA_from_mtxB(); same(A, a, 1e-6, "from_mtxB");
        mathutil_mtxA_from_mtxB_translate(v); same(A, mul(a, translation(v[0], v[1], v[2])), 2e-5, "from_mtxB_translate");
        b = random_matrix(k); mathutil_mtxA_from_mtx(k); same(A, b, 1e-6, "from_mtx");
        a = random_matrix(A); mathutil_mtxA_set_3x3(k); for (i = 0; i < 3; i++) b.m[i][3] = a.m[i][3]; same(A, b, 1e-6, "set_3x3");
        a = random_matrix(o); b = random_matrix(A); mathutil_mtxA_get_3x3(o); for (i = 0; i < 3; i++) b.m[i][3] = a.m[i][3]; same(o, b, 1e-6, "get_3x3");
        a = random_matrix(A); mathutil_mtxA_normalize_axes();
        for (i = 0; i < 3; i++) { int r; double len = sqrt(a.m[0][i] * a.m[0][i] + a.m[1][i] * a.m[1][i] + a.m[2][i] * a.m[2][i]); for (r = 0; r < 3; r++) near(A[r * 4 + i], a.m[r][i] / len, 5e-6, "normalize_axes"); }
    }
}
static void quat_near(const void *got, const double *want, double tolerance, const char *what) {
    const f32 *g = got;
    double d = 0;
    int i;
    for (i = 0; i < 4; i++) d += g[i] * want[i];
    for (i = 0; i < 4; i++) near(g[i], d < 0 ? -want[i] : want[i], tolerance, what);
}
static void unit_quat(f32 *q) {
    double l;
    int i;
    for (i = 0; i < 4; i++) q[i] = uniform(-1, 1);
    l = sqrt((double)q[0] * q[0] + (double)q[1] * q[1] + (double)q[2] * q[2] + (double)q[3] * q[3]);
    for (i = 0; i < 4; i++) q[i] = (f32)(q[i] / l);
}
static void slerp_reference(const f32 *a, const f32 *b, double t, int shortest, double *out) {
    double d = 0, sign, angle;
    int i;
    for (i = 0; i < 4; i++) d += (double)a[i] * b[i];
    sign = shortest && d < 0 ? -1 : 1;
    angle = acos(fmin(1, d * sign));
    for (i = 0; i < 4; i++)
        out[i] = angle < 1e-4 ? (1 - t) * a[i] + t * sign * b[i] : (sin((1 - t) * angle) * a[i] + sin(t * angle) * sign * b[i]) / sin(angle);
}
static void quaternions(void) {
    int n;
    setup();
    for (n = 0; n < 5000; n++) {
        Quat a, b, o;
        f32 q[4];
        Vec3 axis = {uniform(-3, 3), uniform(-3, 3), uniform(-3, 3)};
        int angle = rnd(), i;
        double want[4], half = (s16)angle * TURN / 2, len, t = uniform(0, 1);
        M ra;
        unit_quat(&a.x);
        unit_quat(&b.x);
        mathutil_quat_mult(&o.x, &a.x, &b.x);
        ra = mul(quat_matrix(a.x, a.y, a.z, a.w), quat_matrix(b.x, b.y, b.z, b.w));
        mathutil_mtxA_from_quat(&o); same(A, ra, 5e-6, "quat_mult composes rotations");
        mathutil_mtxA_from_quat(&a); same(A, quat_matrix(a.x, a.y, a.z, a.w), 5e-6, "from_quat");
        mathutil_mtxA_to_quat(q); want[0] = a.x; want[1] = a.y; want[2] = a.z; want[3] = a.w; quat_near(q, want, 2e-5, "to_quat");
        mathutil_quat_from_axis_angle(&o, &axis, angle);
        len = sqrt((double)axis.x * axis.x + (double)axis.y * axis.y + (double)axis.z * axis.z);
        want[0] = axis.x / len * sin(half); want[1] = axis.y / len * sin(half); want[2] = axis.z / len * sin(half); want[3] = cos(half);
        quat_near(&o, want, 3e-4, "from_axis_angle");
        o.x = a.x * 3; o.y = a.y * 3; o.z = a.z * 3; o.w = a.w * 3;
        mathutil_quat_normalize(&o); want[0] = a.x; want[1] = a.y; want[2] = a.z; want[3] = a.w; quat_near(&o, want, 1e-6, "normalize");
        mathutil_quat_slerp(&o, &a, &b, t); slerp_reference(&a.x, &b.x, t, 1, want); quat_near(&o, want, 2e-5, "slerp");
        o = b; mathutil_quat_slerp(&o, &a, &o, t); quat_near(&o, want, 2e-5, "slerp with output as input");
        {
            f32 ma[3][4], mb[3][4], mo[3][4];
            mathutil_mtxA_from_quat(&a); mathutil_mtxA_to_mtx(ma);
            mathutil_mtxA_from_quat(&b); mathutil_mtxA_to_mtx(mb);
            memset(mo, 0, sizeof(mo));
            mathutil_mtx_slerp_rotation(t, ma, mb, mo);
            same(mo, quat_matrix(want[0], want[1], want[2], want[3]), 1e-4, "mtx_slerp_rotation");
        }
    }
}
static void two_vectors(void) {
    int n, i;
    setup();
    for (n = 0; n < 2000; n++) {
        Vec3 a = {uniform(-1, 1), uniform(-1, 1), uniform(-1, 1)}, b = {uniform(-1, 1), uniform(-1, 1), uniform(-1, 1)};
        f32 q[4], o[3];
        mathutil_vec_normalize_len(&a);
        mathutil_vec_normalize_len(&b);
        mathutil_quat_from_two_vecs(q, &a, &b);
        mathutil_mtxA_from_quat(q);
        mathutil_mtxA_tf_vec(&a, o);
        for (i = 0; i < 3; i++) near(o[i], (&b.x)[i], 1e-3, "rotates from onto to");
    }
}
static void two_vectors_opposite(void) {
    Vec3 c = {0.48f, 0.6f, 0.64f}, d = {-0.48f, -0.6f, -0.64f};
    f32 q[4], o[3];
    int i;
    setup();
    mathutil_quat_from_two_vecs(q, &c, &d);
    mathutil_mtxA_from_quat(q);
    mathutil_mtxA_tf_vec(&c, o);
    for (i = 0; i < 3; i++) near(o[i], (&d.x)[i], 1e-3, "rotates a vector onto its opposite");
}
static void angles(void) {
    int n;
    setup();
    for (n = 0; n < 3000; n++) {
        int x = (int)(rnd() % 30000) - 15000, y = (s16)rnd(), z = (s16)rnd(), i;
        s16 e[3], r, p, w;
        M yxz = mul(mul(rotation(1, y), rotation(0, x)), rotation(2, z)), zyx;
        f32 m[12];
        for (i = 0; i < 12; i++) m[i] = yxz.m[i / 4][i % 4];
        mathutil_mtxA_from_mtx(m);
        mathutil_mtxA_to_euler_yxz(e);
        same(A, yxz, 1e-4, "to_euler_yxz keeps A");
        same(A, mul(mul(rotation(1, e[1]), rotation(0, e[0])), rotation(2, e[2])), 1e-3, "to_euler_yxz");
        mathutil_mtxA_to_yaw_pitch_roll(&w, &p, &r);
        same(m, mul(mul(rotation(1, w), rotation(0, p)), rotation(2, r)), 1e-3, "to_yaw_pitch_roll");
        zyx = mul(mul(rotation(2, z), rotation(1, x)), rotation(0, y));
        for (i = 0; i < 12; i++) m[i] = zyx.m[i / 4][i % 4];
        mathutil_mtxA_from_mtx(m);
        mathutil_mtxA_to_euler_zyx(e);
        same(m, mul(mul(rotation(2, e[2]), rotation(1, e[1])), rotation(0, e[0])), 1e-3, "to_euler_zyx");
        mathutil_mtxA_to_roll_yaw_pitch(&r, &w, &p);
        same(m, mul(mul(rotation(2, r), rotation(1, w)), rotation(0, p)), 1e-3, "to_roll_yaw_pitch");
        {
            Vec3 from = {uniform(-9, 9), uniform(-9, 9), uniform(-9, 9)}, to = {uniform(-9, 9), uniform(-9, 9), uniform(-9, 9)}, up = {0, 1, 0}, o;
            double d[3] = {(double)to.x - from.x, (double)to.y - from.y, (double)to.z - from.z};
            double dist = sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
            f32 v[3], len = uniform(1, 5);
            s16 rot[3];
            mathutil_calc_look_at_euler(&from, &to, rot);
            near(mathutil_euler_to_vec(rot, len, v), d[1] / dist * len, 1e-3, "euler_to_vec return");
            for (i = 0; i < 3; i++) near(v[i], d[i] / dist * len, 1e-3, "look_at_euler then euler_to_vec");
            to.x = from.x + d[0]; to.y = from.y + d[1]; to.z = from.z + d[2];
            for (i = 0; i < 3; i++) {
                const char *what = i == 0 ? "view_look_at" : i == 1 ? "view_look_at_roll" : "view_look_at_up";
                if (i == 0) mathutil_mtxA_from_view_look_at(&from, &to);
                if (i == 1) mathutil_mtxA_from_view_look_at_roll(&from, &to, (s16)rnd());
                if (i == 2) mathutil_mtxA_from_view_look_at_up(&from, &up, &to);
                mathutil_mtxA_tf_point(&from, &o);
                near(o.x, 0, 1e-3, what); near(o.y, 0, 1e-3, what); near(o.z, 0, 1e-3, what);
                mathutil_mtxA_tf_point(&to, &o);
                near(o.x, 0, 3e-3, what); near(o.y, 0, 3e-3, what); near(o.z, -dist, 1e-3, what);
            }
        }
    }
}
static void projection_and_strings(void) {
    Vec3 p = {1.5f, -2.0f, -10.0f}, o;
    setup();
    mathutil_set_screen_size(640, 448);
    mathutil_mtxA_from_identity();
    mathutil_mtxA_project_to_screen(&p, &o, 0.5f);
    near(o.x, 320 + -1.5 * (224.0 / (-10.0 * 0.5)), 1e-6, "screen x");
    near(o.y, 224 + -2.0 * (224.0 / (-10.0 * 0.5)), 1e-6, "screen y");
    mathutil_mtxA_project_to_ndc(&p, &o, 0.5f);
    near(o.x, 1.5 * (-1 / (-10.0 * 0.5)) * 448 / 640, 1e-6, "ndc x");
    near(o.y, -2.0 * (-1 / (-10.0 * 0.5)), 1e-6, "ndc y");
    expect(mathutil_str_equal("abc", "abc") && !mathutil_str_equal("abc", "abd") && !mathutil_str_equal("ab", "abc"), "str_equal");
    expect(mathutil_strn_equal("abcx", "abcy", 3) && !mathutil_strn_equal("abcx", "abcy", 4) && !mathutil_strn_equal("a", "a", 0), "strn_equal");
}
static void nlerp(void) {
    int n;
    setup();
    for (n = 0; n < 1000; n++) {
        f32 a[12], b[12], o[12], t = uniform(0, 0.5f);
        double r[3][3];
        M want = identity();
        int i, j;
        random_rigid(a);
        for (i = 0; i < 12; i++) b[i] = a[i] + uniform(-0.2f, 0.2f);
        for (i = 0; i < 2; i++)
            for (j = 0; j < 3; j++) r[i][j] = a[i * 4 + j] + (double)t * (b[i * 4 + j] - a[i * 4 + j]);
        for (j = 0; j < 3; j++) r[2][j] = r[0][(j + 1) % 3] * r[1][(j + 2) % 3] - r[0][(j + 2) % 3] * r[1][(j + 1) % 3];
        for (j = 0; j < 3; j++) r[1][j] = r[2][(j + 1) % 3] * r[0][(j + 2) % 3] - r[2][(j + 2) % 3] * r[0][(j + 1) % 3];
        for (i = 0; i < 3; i++) {
            double l = sqrt(r[i][0] * r[i][0] + r[i][1] * r[i][1] + r[i][2] * r[i][2]);
            for (j = 0; j < 3; j++) want.m[i][j] = r[i][j] / l;
        }
        memcpy(o, a, sizeof(o));
        mathutil_mtx_nlerp_rotation(t, a, b, o);
        for (i = 0; i < 12; i++) if ((i & 3) != 3) near(o[i], want.m[i / 4][i % 4], 1e-5, "nlerp_rotation");
    }
}
static void sdk_matrices(void) {
    int n;
    for (n = 0; n < 1000; n++) {
        f32 m[3][4], p[16], sT, cT;
        Quaternion q = {uniform(-2, 2), uniform(-2, 2), uniform(-2, 2), uniform(-2, 2)};
        Vec axis = {uniform(-2, 2), uniform(-2, 2), uniform(-2, 2)};
        int angle = rnd(), i;
        double a = (s16)angle * TURN, l, x, y, z;
        f32 t = uniform(1, 3), b = -t, lf = -uniform(1, 3), r = -lf, nr = uniform(0.5f, 2), fr = nr + uniform(1, 100);
        PSMTXIdentity(m); same(m, identity(), 0, "PSMTXIdentity");
        C_MTXIdentity(m); same(m, identity(), 0, "C_MTXIdentity");
        PSMTXScale(m, q.x, q.y, q.z); same(m, scaling(q.x, q.y, q.z), 0, "PSMTXScale");
        PSMTXQuat(m, &q); same(m, quat_matrix(q.x, q.y, q.z, q.w), 5e-5, "PSMTXQuat");
        sT = sin(a); cT = cos(a);
        __PSMTXRotAxisRadInternal(m, &axis, sT, cT);
        l = sqrt((double)axis.x * axis.x + (double)axis.y * axis.y + (double)axis.z * axis.z);
        x = axis.x / l; y = axis.y / l; z = axis.z / l;
        same(m, quat_matrix(x * sin(a / 2), y * sin(a / 2), z * sin(a / 2), cos(a / 2)), 2e-5, "RotAxisRad");
        /* GX projections: x and y in -1..1, depth -1 at the near plane and 0 at the far plane. */
        C_MTXFrustum(p, t, b, lf, r, nr, fr);
        for (i = 0; i < 2; i++) {
            double depth = i ? fr : nr, s = depth / nr, vx = r * s, vy = t * s, vz = -depth;
            double w = p[12] * vx + p[13] * vy + p[14] * vz + p[15];
            near((p[0] * vx + p[2] * vz + p[3]) / w, 1, 1e-4, "frustum x");
            near((p[5] * vy + p[6] * vz + p[7]) / w, 1, 1e-4, "frustum y");
            near((p[10] * vz + p[11]) / w, i ? 0 : -1, 1e-3, "frustum z");
        }
        C_MTXPerspective(p, 60, 1.25f, nr, fr);
        near(p[5], 1 / tan(30 * 3.14159265358979 / 180), 1e-6, "perspective y");
        near(p[0], p[5] / 1.25, 1e-6, "perspective x");
        near((p[10] * -nr + p[11]) / nr, -1, 1e-4, "perspective near");
        near((p[10] * -fr + p[11]) / fr, 0, 1e-4, "perspective far");
        C_MTXOrtho(p, t, b, lf, r, nr, fr);
        near(p[0] * r + p[3], 1, 1e-5, "ortho x");
        near(p[5] * t + p[7], 1, 1e-5, "ortho y");
        near(p[10] * -nr + p[11], -1, 1e-4, "ortho near");
        near(p[10] * -fr + p[11], 0, 1e-4, "ortho far");
        /* Light matrices map the frustum edge to scale + translation in texture space (s divided by q). */
        C_MTXLightFrustum(m, t, b, lf, r, nr, 0.5f, 0.5f, 0.5f, 0.5f);
        near((m[0][0] * r + m[0][2] * -nr) / nr, 1, 1e-4, "light frustum s");
        near((m[1][1] * t + m[1][2] * -nr) / nr, 1, 1e-4, "light frustum t");
        C_MTXLightPerspective(&m[0][0], 60, 1.25f, 0.5f, 0.5f, 0.5f, 0.5f);
        near(m[1][1], 0.5 / tan(30 * 3.14159265358979 / 180), 1e-6, "light perspective t");
        near(m[0][0], m[1][1] / 1.25, 1e-6, "light perspective s");
    }
}
static void paired_single_kernels(void) {
    int n;
    setup();
    for (n = 0; n < 5000; n++) {
        f32 a[3], b[3], o[3], d[3], twelve[12], s = uniform(-3, 3), v = uniform(-9, 9), m[12], e[3];
        int i;
        M am;
        for (i = 0; i < 3; i++) { a[i] = uniform(-20, 20); b[i] = uniform(-20, 20); }
#define EACH(expression, what) for (i = 0; i < 3; i++) expect(o[i] == (f32)(expression), "%s: got %.9g, want %.9g", what, o[i], (f32)(expression))
        psvec_sub(a, b, o); EACH(a[i] - b[i], "psvec_sub");
        psvec_add(a, b, o); EACH(a[i] + b[i], "psvec_add");
        psvec_scale(a, s, o); EACH(a[i] * s, "psvec_scale");
        psvec_scale_add(a, b, s, o); EACH(fused(b[i], s, a[i]), "psvec_scale_add");
        memcpy(o, a, 12); psvec_madd(o, b, s); EACH(fused(b[i], s, a[i]), "psvec_madd");
        psvec_sub_scale_add(a, b, s, d, o); EACH(fused(a[i] - b[i], s, b[i]), "psvec_sub_scale_add");
        for (i = 0; i < 3; i++) expect(d[i] == (f32)(a[i] - b[i]), "psvec_sub_scale_add difference");
        memcpy(o, a, 12); psvec_sub(o, b, o); EACH(a[i] - b[i], "psvec_sub aliased");
        psvec_sub_vec3((Vec3 *)a, (Vec3 *)b, (Vec3 *)o); EACH(a[i] - b[i], "psvec_sub_vec3");
        psvec_set(o, b[2], b[1], b[0]); EACH(b[i], "psvec_set");
        vec_set_xyz(o, b[0], b[1], b[2]); EACH(b[i], "vec_set_xyz");
        psvec_fill4(twelve, v); for (i = 0; i < 12; i++) expect(twelve[i] == v, "psvec_fill4");
        Copy6Floats(twelve, m); for (i = 0; i < 6; i++) expect(m[i] == v, "Copy6Floats");
        mathutil_cross_3((Vec3 *)a, (Vec3 *)b, o);
        for (i = 0; i < 3; i++) near(o[i], (double)a[(i + 1) % 3] * b[(i + 2) % 3] - (double)a[(i + 2) % 3] * b[(i + 1) % 3], 1e-4, "cross_3");
        mathutil_vec_cross_prod((Vec3 *)a, (Vec3 *)b, (Vec3 *)o);
        for (i = 0; i < 3; i++) near(o[i], (double)a[(i + 1) % 3] * b[(i + 2) % 3] - (double)a[(i + 2) % 3] * b[(i + 1) % 3], 1e-4, "vec_cross_prod");
        near(mathutil_vec_dot_prod((Vec3 *)a, (Vec3 *)b), (double)a[0] * b[0] + (double)a[1] * b[1] + (double)a[2] * b[2], 1e-4, "vec_dot_prod");
        near(mathutil_sum_of_sq_2(a[0], a[1]), (double)a[0] * a[0] + (double)a[1] * a[1], 1e-6, "sum_of_sq_2");
        near(mathutil_sum_of_sq_3(a[0], a[1], a[2]), (double)a[0] * a[0] + (double)a[1] * a[1] + (double)a[2] * a[2], 1e-6, "sum_of_sq_3");
        near(mathutil_vec_distance_sq((Vec3 *)a, (Vec3 *)b), pow((double)a[0] - b[0], 2) + pow((double)a[1] - b[1], 2) + pow((double)a[2] - b[2], 2), 1e-6, "vec_distance_sq");
        near(mathutil_vec_sq_distance((Vec3 *)a, (Vec3 *)b), pow((double)a[0] - b[0], 2) + pow((double)a[1] - b[1], 2) + pow((double)a[2] - b[2], 2), 1e-6, "vec_sq_distance");
        near(mathutil_distance_2d(a[0], a[1], b[0], b[1]), hypot((double)b[0] - a[0], (double)b[1] - a[1]), 1e-6, "distance_2d");
        MATHUTIL_DOT_3(s, a[0], a[1], a[2], b[0], b[1], b[2]);
        near(s, (double)a[0] * b[0] + (double)a[1] * b[1] + (double)a[2] * b[2], 1e-4, "DOT_3");
        expect(PPC_FMADDS(a[0], a[1], a[2]) == fused(a[0], a[1], a[2]), "PPC_FMADDS");
        am = random_matrix(A);
        mathutil_mtxA_get_translate_vec(A, (Vec3 *)o); EACH(am.m[i][3], "get_translate_vec");
        mathutil_mtxA_get_translate_cols(A, &o[0], &o[1], &o[2]); EACH(am.m[i][3], "get_translate_cols");
        mathutil_mtxA_point_z(s, (Vec3 *)o); for (i = 0; i < 3; i++) near(o[i], am.m[i][2] * s + am.m[i][3], 1e-5, "point_z");
        mathutil_mtxA_y_axis_scaled((Vec3 *)o, s); EACH((f32)am.m[i][1] * s, "y_axis_scaled");
        mathutil_mtxA_z_axis_scaled((Vec3 *)o, s); EACH((f32)am.m[i][2] * s, "z_axis_scaled");
        mathutil_mtxA_set_translate((Vec3 *)a); for (i = 0; i < 3; i++) expect(A[i * 4 + 3] == a[i], "set_translate");
        mathutil_mtxA_set_translate_at(A, b[2], b[1], b[0]); for (i = 0; i < 3; i++) expect(A[i * 4 + 3] == b[i], "set_translate_at");
        for (i = 0; i < 4; i++) {
            int axis = i == 0 ? 0 : i == 3 ? 2 : 1;
            f32 dist = uniform(-4, 4);
            am = random_matrix(A);
            e[0] = e[1] = e[2] = 0; e[axis] = dist;
            if (i == 0) mathutil_mtxA_translate_x(dist);
            if (i == 1) mathutil_mtxA_translate_y(dist);
            if (i == 2) mathutil_mtxA_translate_y_at(A, dist);
            if (i == 3) mathutil_mtxA_translate_z(dist);
            same(A, mul(am, translation(e[0], e[1], e[2])), 1e-5, "translate along a column");
        }
    }
    for (n = 0; n < 100000; n++) {
        u32 x = rnd() ^ (rnd() << 16), y = rnd() ^ (rnd() << 16);
        int sh = rnd() % 32, mb = rnd() % 32, me = rnd() % 32, i;
        u32 mask = 0, rot = sh ? (x << sh) | (x >> (32 - sh)) : x;
        u8 bytes[4];
        for (i = mb;; i = (i + 1) % 32) { mask |= 0x80000000u >> i; if (i == me) break; }
        if (mb == ((me + 1) % 32)) mask = 0xFFFFFFFFu;
        expect(PPC_RLWINM(x, sh, mb, me) == (rot & mask), "rlwinm %u %d %d", sh, mb, me);
        expect(PPC_RLWIMI(y, x, sh, mb, me) == ((y & ~mask) | (rot & mask)), "rlwimi %u %d %d", sh, mb, me);
        expect(PPC_CNTLZW(x >> sh) == (u32)((x >> sh) ? __builtin_clz(x >> sh) : 32), "cntlzw");
        PPC_STWBRX(x, bytes, 0);
        expect(bytes[0] == (x & 0xFF) && bytes[3] == (x >> 24) && PPC_LWBRX(bytes, 0) == x && PPC_LHBRX(bytes, 0) == (x & 0xFFFF), "byte-reversed access");
    }
}
static void splines(void) {
    int n;
    for (n = 0; n < 2000; n++) {
        enum { MAX = 12 };
        int count = 3 + rnd() % (MAX - 2), i, k;
        f32 times[MAX], points[MAX], *coefs = malloc(count * sizeof(f32)), v;
        double h[MAX], l[MAX], u[MAX], z[MAX], c[MAX] = {0};
        times[0] = uniform(-5, 5);
        for (i = 0; i < count; i++) { if (i) times[i] = times[i - 1] + uniform(0.5f, 3); points[i] = uniform(-10, 10); }
        spline_init(count, times, points, coefs);
        /* Natural cubic spline, coefficients = second derivative / 6 (Thomas algorithm). */
        for (i = 0; i < count - 1; i++) h[i] = (double)times[i + 1] - times[i];
        l[0] = 1; u[0] = z[0] = 0;
        for (i = 1; i < count - 1; i++) {
            l[i] = 2 * (h[i - 1] + h[i]) - h[i - 1] * u[i - 1];
            u[i] = h[i] / l[i];
            z[i] = (((double)points[i + 1] - points[i]) / h[i] - ((double)points[i] - points[i - 1]) / h[i - 1] - h[i - 1] * z[i - 1]) / l[i];
        }
        for (i = count - 2; i > 0; i--) c[i] = z[i] - u[i] * c[i + 1];
        for (i = 0; i < count; i++) near(coefs[i], c[i], 1e-3, "spline_init");
        for (k = 0; k < 20; k++) {
            double t, dx, dy;
            v = uniform(times[0], times[count - 1]);
            for (i = 0; i < count - 2 && times[i + 1] < v; i++) {}
            t = (double)v - times[i]; dx = h[i]; dy = (double)points[i + 1] - points[i];
            near(spline_eval(count, times, points, coefs, v),
                 points[i] + t * (dy / dx - dx * (2 * c[i] + c[i + 1]) + t * (3 * c[i] + t * (c[i + 1] - c[i]) / dx)), 2e-3, "spline_eval");
        }
        free(coefs);
    }
}
static void qmul(const double *a, const double *b, double *o) {
    double r[4] = {a[3] * b[0] + a[0] * b[3] + a[1] * b[2] - a[2] * b[1], a[3] * b[1] + a[1] * b[3] + a[2] * b[0] - a[0] * b[2],
                   a[3] * b[2] + a[2] * b[3] + a[0] * b[1] - a[1] * b[0], a[3] * b[3] - a[0] * b[0] - a[1] * b[1] - a[2] * b[2]};
    memcpy(o, r, sizeof(r));
}
static void qlog(const double *q, double *o) {
    double a = acos(fmax(-1, fmin(1, q[3]))), s = sin(a);
    int i;
    for (i = 0; i < 3; i++) o[i] = s > 0 ? a * q[i] / s : 0;
    o[3] = 0;
}
static void qexp(const double *q, double *o) {
    double a = sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2]);
    int i;
    for (i = 0; i < 3; i++) o[i] = a > 0 ? sin(a) * q[i] / a : 0;
    o[3] = cos(a);
}
static void tangent_reference(const f32 *prev, const f32 *in, const f32 *next, f32 *out) {
    double q[4], inv[4], p[4], x[4], y[4];
    int i;
    for (i = 0; i < 4; i++) { q[i] = in[i]; inv[i] = i < 3 ? -in[i] : in[i]; p[i] = prev[i]; }
    qmul(inv, p, x); qlog(x, x);
    for (i = 0; i < 4; i++) p[i] = next[i];
    qmul(inv, p, y); qlog(y, y);
    for (i = 0; i < 4; i++) x[i] = (x[i] + y[i]) / -4;
    qexp(x, x); qmul(q, x, x);
    for (i = 0; i < 4; i++) out[i] = (f32)x[i];
}
/* The game's slerp: no shortest path, and a normalized lerp outside |cos| < 0.95. */
static void game_slerp_reference(const f32 *a, const f32 *b, double t, f32 *out) {
    double d = 0, o[4], l = 0;
    int i;
    for (i = 0; i < 4; i++) d += (double)a[i] * b[i];
    if (fabs(d) < 0.95) slerp_reference(a, b, t, 0, o);
    else {
        for (i = 0; i < 4; i++) { o[i] = a[i] + t * ((double)b[i] - a[i]); l += o[i] * o[i]; }
        for (i = 0; i < 4; i++) o[i] /= sqrt(l);
    }
    for (i = 0; i < 4; i++) out[i] = (f32)o[i];
}
static void squad(void) {
    int n;
    setup();
    for (n = 0; n < 2000; n++) {
        f32 times[8], q[8][4], out[4];
        int count = 4 + rnd() % 5, i, k, index;
        for (i = 0; i < count; i++) {
            times[i] = (f32)(i * 2);
            unit_quat(q[i]);
        }
        /* Stay between the first and the last key: outside them the original reads past the arrays. */
        for (k = 0; k < 8; k++) {
            f32 v = uniform(0, times[count - 1] - 0.001f), t, a[4], b[4], p[4], s[4], want[4];
            double w[4];
            index = (int)(v / 2);
            t = (v - times[index]) / 2;
            spline_squad_eval(out, count, v, times, q);
            if (index < 1 || index > count - 3) {
                slerp_reference(q[index], q[index + 1], t, 1, w);
                for (i = 0; i < 4; i++) want[i] = (f32)w[i];
            } else {
                tangent_reference(q[index], q[index + 1], q[index + 2], b);
                tangent_reference(q[index - 1], q[index], q[index + 1], a);
                game_slerp_reference(q[index], q[index + 1], t, p);
                game_slerp_reference(a, b, t, s);
                game_slerp_reference(p, s, 2.0 * t * (1 - t), want);
            }
            for (i = 0; i < 4; i++) w[i] = want[i];
            quat_near(out, w, 2e-2, "squad");
        }
    }
}
static void squad_before_first_key(void) {
    static f32 times[8] = {0, 1, 2, 3, 4, 5, 6, 7}, q[8][4];
    f32 out[4];
    int i;
    setup();
    for (i = 0; i < 8; i++) q[i][3] = 1;
    spline_squad_eval(out, 4, -0.5f, times + 1, q);
    near(out[3], 1, 1e-6, "identity keys");
}
static void spline_two_keys(void) {
    f32 *times = malloc(8), *points = malloc(8), *coefs = malloc(8);
    times[0] = 0; times[1] = 1; points[0] = 2; points[1] = 3;
    spline_init(2, times, points, coefs);
    near(spline_eval(2, times, points, coefs, 0.5f), 2.5, 1e-6, "two keys are a straight line");
}
int main(void) {
    run("math: sqrt, sin, cos, tan", roots_and_tables);
    run("math: atan2, atan, asin, acos", arc_functions);
    run("math: vector length, cosine, lerp", vectors);
    run("math: matrix A and the matrix stack", matrices);
    run("math: quaternions", quaternions);
    run("math: quaternion between two vectors", two_vectors);
    run_known("math: quaternion between opposite vectors", two_vectors_opposite,
              "the original takes an axis that is not perpendicular to most vectors");
    run("math: Euler angles and look-at", angles);
    run("math: projection and string compare", projection_and_strings);
    run("math: nlerp of rotations", nlerp);
    run("math: SDK mtx and mtx44", sdk_matrices);
    run("math: paired-single inline kernels and PPC intrinsics", paired_single_kernels);
    run("spline: cubic spline", splines);
    run_known("spline: cubic spline with two keys", spline_two_keys,
              "the original reads past its two-entry work arrays");
    run("spline: squad", squad);
    run("spline: squad before the first key", squad_before_first_key);
    return 0;
}
#endif

#ifdef HOSTRUN_RUNTIME
/* The game's runtime under a g_ prefix, the host's as the reference. */
size_t g_strlen(const char *);
char *g_strcpy(char *, const char *), *g_strncpy(char *, const char *, size_t), *g_strcat(char *, const char *), *g_strncat(char *, const char *, size_t);
int g_strcmp(const char *, const char *), g_strncmp(const char *, const char *, size_t), g_memcmp(const void *, const void *, size_t);
char *g_strchr(const char *, int), *g_strrchr(const char *, int), *g_strtok(char *, const char *), *g_strstr(const char *, const char *);
void *g_memcpy(void *, const void *, size_t), *g_memmove(void *, const void *, size_t), *g_memset(void *, int, size_t), *g_memchr(const void *, int, size_t);
int g_sprintf(char *, const char *, ...), g_sscanf(const char *, const char *, ...);
unsigned long g_strtoul(const char *, char **, int);
long g_strtol(const char *, char **, int);
int g_atoi(const char *);
int g_mbtowc(wchar_t *, const char *, size_t);
size_t g_wcstombs(char *, const wchar_t *, size_t);
double g_sin(double), g_cos_double(double), g_tan(double), g_acos(double), g_pow(double, double), g_log(double), g_log10(double);
double g_sqrt(double), g_floor(double), g_frexp(double, int *), g_ldexp(double, int), g_modf(double, double *), g_copysign(double, double);

static int sign(int x) { return (x > 0) - (x < 0); }
/* A string of `n` non-zero bytes, many above 0x7F, from a small alphabet so that strings often agree. */
static void text(char *s, int n) {
    static const char alphabet[] = "aabAB z/\x7f\x80\x81\xfe\xff\x01";
    int i;
    for (i = 0; i < n; i++) s[i] = alphabet[rnd() % (sizeof(alphabet) - 1)];
    s[n] = 0;
}
static void strings(void) {
    int n;
    for (n = 0; n < 200000; n++) {
        static char x[128] __attribute__((aligned(4))), y[128] __attribute__((aligned(4))), o[128] __attribute__((aligned(4))), w[128] __attribute__((aligned(4)));
        char *a = x + rnd() % 4, *b = y + rnd() % 4, *d = o + rnd() % 4, *e = w + (d - o);
        int la = rnd() % 40, lb = rnd() % 40, k = rnd() % 48, c = rnd() % 4 ? (unsigned char)"ab\x80\xff"[rnd() % 4] : (int)(rnd() % 512) - 256;
        text(a, la);
        text(b, lb);
        if (rnd() % 2) { memcpy(b, a, la + 1); if (rnd() % 3 && la) b[rnd() % (la + rnd() % 2)] = "\x80\x01\xff"[rnd() % 3]; lb = strlen(b); }
        expect(g_strlen(a) == strlen(a), "strlen");
        expect(sign(g_strcmp(a, b)) == sign(strcmp(a, b)), "strcmp lengths %d %d offsets %d %d: %d vs %d", la, lb, (int)(a - x), (int)(b - y), g_strcmp(a, b), strcmp(a, b));
        expect(sign(g_strncmp(a, b, k)) == sign(strncmp(a, b, k)), "strncmp");
        expect(sign(g_memcmp(a, b, k % 40)) == sign(memcmp(a, b, k % 40)), "memcmp");
        expect(g_strchr(a, c) == strchr(a, c), "strchr %d", c);
        expect(g_strrchr(a, c) == strrchr(a, c), "strrchr %d", c);
        expect(g_memchr(a, c, k % 40) == memchr(a, c, k % 40), "memchr %d", c);
        b[rnd() % 4] = 0;
        expect(g_strstr(a, b) == strstr(a, b), "strstr");
        memset(o, 7, sizeof(o)); memset(w, 7, sizeof(w)); g_strcpy(d, a); strcpy(e, a); expect(!memcmp(o, w, sizeof(o)), "strcpy");
        memset(o, 7, sizeof(o)); memset(w, 7, sizeof(w)); g_strncpy(d, a, k); strncpy(e, a, k); expect(!memcmp(o, w, sizeof(o)), "strncpy %d %d", la, k);
        memset(o, 7, sizeof(o)); text(d, 9); memcpy(w, o, sizeof(o)); g_strcat(d, a); strcat(e, a); expect(!memcmp(o, w, sizeof(o)), "strcat");
        memset(o, 7, sizeof(o)); text(d, 9); memcpy(w, o, sizeof(o)); g_strncat(d, a, k); strncat(e, a, k); expect(!memcmp(o, w, sizeof(o)), "strncat");
    }
    for (n = 0; n < 20000; n++) {
        char a[64], b[64], delimiters[4] = {" /z"[rnd() % 3], "aA"[rnd() % 2], 0};
        char *p, *q;
        text(a, rnd() % 60);
        strcpy(b, a);
        p = g_strtok(a, delimiters);
        q = strtok(b, delimiters);
        while (p && q) {
            expect(p - a == q - b && !strcmp(p, q), "strtok token");
            p = g_strtok(0, delimiters);
            q = strtok(0, delimiters);
        }
        expect(!p && !q, "strtok count");
    }
}
static void memory(void) {
    static unsigned char x[600], y[600], source[600];
    int n, i;
    for (i = 0; i < 600; i++) source[i] = rnd();
    for (n = 0; n < 200000; n++) {
        int to = rnd() % 200, from = rnd() % 200, size = rnd() % (n % 7 ? 80 : 390), op = rnd() % 3;
        memcpy(x, source, 600); memcpy(y, source, 600);
        if (op == 0) { g_memmove(x + to, x + from, size); memmove(y + to, y + from, size); }
        if (op == 1) { g_memcpy(x + to, source + from, size); memcpy(y + to, source + from, size); }
        if (op == 2) { g_memset(x + to, from, size); memset(y + to, from, size); }
        expect(!memcmp(x, y, 600), "%s to %d from %d size %d", op == 0 ? "memmove" : op == 1 ? "memcpy" : "memset", to, from, size);
    }
}
/* Each string ends where its allocation ends: the word-at-a-time loops read past it. */
static void strings_exact_allocation(void) {
    char *a = strdup("abcdefg12"), *d = malloc(32);
    g_strcpy(d, a);
    expect(!strcmp(d, a), "copy");
}
#define BOTH(what, ...) \
    do { \
        char got[1200], want[1200]; \
        int g = g_sprintf(got, __VA_ARGS__), w = snprintf(want, sizeof(want), __VA_ARGS__); \
        expect(g == w && !strcmp(got, want), "%s: \"%.60s\" (%d), host \"%.60s\" (%d)", what, got, g, want, w); \
    } while (0)
#pragma GCC diagnostic ignored "-Wformat"
static void print_integers(void) {
    static const char *formats[] = {"%d", "%i", "%5d", "%-6d|", "%06d", "%+d", "% d", "%.4d", "%10.3d", "%x", "%X", "%#x", "%08X", "%o", "%#o", "%u", "%hd", "%hu", "%hhd", "%hhu", "%.0d"};
    static const int values[] = {0, 1, -1, 7, 255, 256, -32768, 65535, 1000000, 2147483647, -2147483647 - 1};
    size_t f, v;
    for (f = 0; f < sizeof(formats) / sizeof(*formats); f++)
        for (v = 0; v < sizeof(values) / sizeof(*values); v++)
            if (values[v] || strcmp(formats[f], "%#x")) BOTH(formats[f], formats[f], values[v]); /* MSL prints 0x0 */
    for (v = 0; v < sizeof(values) / sizeof(*values); v++) {
        BOTH("%ld", "%ld", (long)values[v] * 3);
        BOTH("%lu", "%lu", (unsigned long)(unsigned)values[v]);
        BOTH("%lx", "%lx", (unsigned long)(unsigned)values[v]);
        BOTH("%lld", "%lld", (long long)values[v] * 1234567);
        BOTH("%llx", "%llx", (unsigned long long)(long long)values[v]);
    }
    BOTH("strings", "%s|%10s|%-10s|%.2s|%c|%%|%*d|%-*d|%.*s", "abc", "abc", "abc", "abc", 'x', 6, 42, 6, 42, 2, "xyz");
}
static void print_floats(void) {
    static const char *formats[] = {"%f", "%.0f", "%.2f", "%10.3f", "%-10.1f|", "%+08.3f", "%e", "%.3E", "%g", "%.8g", "%G"};
    static const double values[] = {0.0, -0.0, 1.0, -1.0, 0.5, 1.5, 2.5, 3.14159265358979, 100.0, 1234567.891, 1e-5, 6.02e23, -273.15, 0.1, 99.999};
    size_t f, v;
    for (f = 0; f < sizeof(formats) / sizeof(*formats); f++)
        for (v = 0; v < sizeof(values) / sizeof(*values); v++)
            if (!(values[v] == 0.5 && !strcmp(formats[f], "%.0f"))) BOTH(formats[f], formats[f], values[v]); /* MSL prints 1 */
}
static void print_hex_float(void) {
    BOTH("%.13a", "%.13a", 1.0);
}
/* The console's long is 32 bits: that is the reference here, not the host's. */
static void numbers(void) {
    static const char *texts[] = {"0", "1", "-1", "+42", "  123abc", "0x7fFF", "0X10", "017", "08", "2147483647", "2147483648", "-2147483648", "-2147483649",
                                  "4294967295", "4294967296", "99999999999", "-99999999999", "", "  -", "0x", "zz", "1010", "7fffffff"};
    static const int bases[] = {0, 10, 16, 8, 2, 36};
    size_t t, b;
    for (t = 0; t < sizeof(texts) / sizeof(*texts); t++)
        for (b = 0; b < sizeof(bases) / sizeof(*bases); b++) {
            char *p, *q;
            unsigned long long wide = strtoull(texts[t], &q, bases[b]);
            const char *s = texts[t];
            long long value;
            unsigned long u;
            long i;
            int negative;
            while (*s == ' ') s++;
            negative = *s == '-';
            if (negative) wide = 0 - wide;
            value = negative ? -(long long)wide : (long long)wide;
            u = g_strtoul(texts[t], &p, bases[b]);
            /* "0x" without digits: hosts differ, MSL parses nothing. */
            if (strcmp(texts[t], "0x")) expect(p == q, "strtoul(\"%s\", %d) end %td, host %td", texts[t], bases[b], p - texts[t], q - texts[t]);
            expect((u32)u == (wide > 0xFFFFFFFFull ? 0xFFFFFFFFu : negative ? (u32)(0 - wide) : (u32)wide), "strtoul(\"%s\", %d) = %lx", texts[t], bases[b], u);
            i = g_strtol(texts[t], 0, bases[b]);
            if (value > 0x7FFFFFFFll) value = 0x7FFFFFFF;
            if (value < -0x80000000ll) value = -0x80000000ll;
            expect((long long)i == value, "strtol(\"%s\", %d) = %ld, console %lld", texts[t], bases[b], i, value);
            if (bases[b] == 10) expect(g_atoi(texts[t]) == (int)value, "atoi(\"%s\") = %d", texts[t], g_atoi(texts[t]));
        }
}
static void scan(void) {
    int n;
    for (n = 0; n < 2000; n++) {
        char line[128], word[32];
        int d = (int)(rnd() % 200000) - 100000, got_d = 0;
        unsigned x = rnd(), got_x = 0;
        sprintf(line, "%d %x word%d", d, x, n);
        expect(g_sscanf(line, "%d %x %s", &got_d, &got_x, word) == 3 && got_d == d && got_x == x, "sscanf \"%s\": %d %x", line, got_d, got_x);
    }
}
static void scan_float(void) {
    static const char *texts[] = {"1.5", "-2.25", "0.1", "3.14159265", "1e10", "-7.5e-3", "0", "100"};
    size_t t;
    for (t = 0; t < sizeof(texts) / sizeof(*texts); t++) {
        float f = -99;
        double d = -99;
        expect(g_sscanf(texts[t], "%f", &f) == 1 && f == strtof(texts[t], 0), "sscanf %%f \"%s\": %g", texts[t], f);
        expect(g_sscanf(texts[t], "%lf", &d) == 1 && d == strtod(texts[t], 0), "sscanf %%lf \"%s\": %g", texts[t], d);
    }
}
static void utf8(void) {
    int n;
    for (n = 1; n < 0x10000; n++) {
        char bytes[8] = {0}, want[8] = {0};
        wchar_t in[2] = {n, 0}, out = 0;
        int length = n < 0x80 ? 1 : n < 0x800 ? 2 : 3;
        if (length == 1) want[0] = n;
        else if (length == 2) { want[0] = 0xC0 | (n >> 6); want[1] = 0x80 | (n & 63); }
        else { want[0] = 0xE0 | (n >> 12); want[1] = 0x80 | ((n >> 6) & 63); want[2] = 0x80 | (n & 63); }
        expect(g_wcstombs(bytes, in, sizeof(bytes)) == (size_t)length && !strcmp(bytes, want), "wcstombs U+%04X", n);
        expect(g_mbtowc(&out, want, 4) == length && out == n, "mbtowc U+%04X -> %X", n, (unsigned)out);
    }
}
static void libm(void) {
    int n;
    for (n = 0; n < 100000; n++) {
        double x = (double)uniform(-10, 10), y = (double)uniform(-4, 4), p = fabs(x) + 0.001, ip, wp;
        int e, f;
        if (n % 5 == 0) x *= 1000;
        near(g_sin(x), sin(x), 1e-12, "sin");
        near(g_cos_double(x), cos(x), 1e-12, "cos");
        near(g_tan(y), tan(y), 1e-10, "tan");
        near(g_acos(y / 4), acos(y / 4), 1e-12, "acos");
        near(g_pow(p, y), pow(p, y), 1e-11, "pow");
        near(g_log(p), log(p), 1e-12, "log");
        near(g_log10(p), log10(p), 1e-12, "log10");
        near(g_sqrt(p), sqrt(p), 1e-14, "sqrt");
        expect(g_floor(x) == floor(x), "floor(%g) = %g", x, g_floor(x));
        expect(g_frexp(x, &e) == frexp(x, &f) && e == f, "frexp(%g)", x);
        expect(g_ldexp(x, (int)y) == ldexp(x, (int)y), "ldexp(%g, %d) = %g", x, (int)y, g_ldexp(x, (int)y));
        expect(g_modf(x, &ip) == modf(x, &wp) && ip == wp, "modf(%g)", x);
        expect(g_copysign(x, y) == copysign(x, y), "copysign(%g, %g) = %g", x, y, g_copysign(x, y));
    }
}
int main(void) {
    run("runtime: string.c and memchr, memcmp", strings);
    run("runtime: memcpy, memmove, memset", memory);
    run_known("runtime: strcpy from an exact-size allocation", strings_exact_allocation,
              "MSL reads the whole aligned word that holds the terminator");
    run("runtime: sprintf integers and strings", print_integers);
    run("runtime: sprintf floating point", print_floats);
    run("runtime: sprintf %a", print_hex_float);
    run("runtime: strtoul, strtol, atoi", numbers);
    run("runtime: sscanf integers and words", scan);
    run("runtime: sscanf floating point", scan_float);
    run("runtime: UTF-8 conversion", utf8);
    run("runtime: the game's math library (fdlibm)", libm);
    return 0;
}
#endif

#ifdef HOSTRUN_LZ
u32 som_decode_mem(void *src, void *dst);
u32 sample_lz_decode(void *src, void *dst);

static unsigned char *packed, *reference;
static long packed_size, reference_size;
static unsigned char *load(const char *path, long *size) {
    FILE *f = fopen(path, "rb");
    unsigned char *p;
    if (!f) return 0;
    fseek(f, 0, SEEK_END);
    *size = ftell(f);
    rewind(f);
    p = malloc(*size);
    if (fread(p, 1, *size, f) != (size_t)*size) return 0;
    fclose(f);
    return p;
}
static void compare(u32 (*decode)(void *, void *)) {
    unsigned char *out = malloc(reference_size);
    u32 size = decode(packed, out);
    long i;
    expect(size == reference_size, "size %u, tools/avlz.py %ld", size, reference_size);
    for (i = 0; i < reference_size && out[i] == reference[i]; i++) {}
    expect(i == reference_size, "first difference at %ld", i);
}
static void som(void) { compare(som_decode_mem); }
static void sample(void) { compare(sample_lz_decode); }
/* argv: the .lz file and what tools/avlz.py unpacks from it. */
int main(int argc, char **argv) {
    packed = load(argv[1], &packed_size);
    reference = load(argv[2], &reference_size);
    if (!packed || !reference) return 1;
    run("lz: som_decode_mem (main_rel) on a retail file", som);
    run_known("lz: sample_lz_decode (sample) on a retail file", sample,
              "the original returns the address of its own local");
    return 0;
}
#endif

#ifdef HOSTRUN_ARC
#include "dolphin/arc.h"
void OSPanic(const char *file, int line, const char *format, ...) { printf("    OSPanic %s:%d %s\n", file, line, format); fflush(stdout); _exit(2); }
void OSReport(const char *format, ...) {}
s32 ARCConvertPathToEntrynum(ARCHandle *, u8 *);
u32 ARCEntryToPath(ARCHandle *, u32, char *, u32);
BOOL ARCGetCurrentDir(ARCHandle *, char *, u32);

/* A small archive: / a.bin, dir/ b.bin. `swap` writes it big-endian, as on the disc. */
static u32 archive[64];
static void build(int swap) {
    static const char names[] = "\0a.bin\0dir\0b.bin";
    u32 words[] = {0x55AA382D, 0x20, 4 * 12 + sizeof(names), 0x80, 0, 0, 0, 0,
                   0x01000000, 0, 4, 1, 0x80, 4, 0x01000007, 0, 4, 11, 0x84, 8};
    int i;
    for (i = 0; i < 20; i++) archive[i] = swap ? __builtin_bswap32(words[i]) : words[i];
    memcpy(archive + 20, names, sizeof(names));
}
static void native_order(void) {
    ARCHandle h;
    ARCFileInfo f;
    char path[64];
    build(0);
    expect(ARCInitHandle((ARCHeader *)archive, &h) == 1 && h.entryNum == 4, "init");
    expect(ARCOpen(&h, "a.bin", &f) && f.startOffset == 0x80 && ARCGetLength(&f) == 4, "open a.bin");
    expect(ARCGetStartAddrInMem(&f) == (char *)archive + 0x80, "start address");
    expect(ARCOpen(&h, "DIR/B.bin", &f) && f.length == 8, "open dir/b.bin ignoring case");
    expect(ARCOpen(&h, "/dir/../a.bin", &f) && f.startOffset == 0x80, "open with ..");
    expect(!ARCOpen(&h, "missing", &f) && !ARCOpen(&h, "dir", &f), "missing file and directory");
    expect(ARCChangeDir(&h, "dir") && ARCOpen(&h, "b.bin", &f) && f.startOffset == 0x84, "change directory");
    expect(ARCGetCurrentDir(&h, path, sizeof(path)) && !strcmp(path, "/dir/"), "current directory: %s", path);
}
static void disc_order(void) {
    ARCHandle h;
    build(1);
    expect(ARCInitHandle((ARCHeader *)archive, &h) == 1, "init");
}
int main(void) {
    run("arc: path lookup on a synthetic archive in host byte order", native_order);
    run_known("arc: the same archive in disc byte order", disc_order,
              "disc data is big-endian; a port converts it when it loads it");
    return 0;
}
#endif

#ifdef HOSTRUN_THP
#include "../../src/dol/thp/THPDec.c"

static int clamp(double v) { return v <= 0 ? 0 : v >= 255 ? 255 : (int)v; }
static void bit_reader(void) {
    static u8 stream[70000];
    static u8 plain[32000];
    THPDecoder d;
    int n = 0, i, bit = 0;
    for (i = 0; i < 32000; i++) {
        plain[i] = stream[n++] = rnd() % 8 ? rnd() : 0xFF;
        if (plain[i] == 0xFF) stream[n++] = 0;
    }
    memset(&d, 0, sizeof(d));
    d.ptr = stream;
    d.bitPos = 33;
    while (bit < 31000 * 8) {
        int count = 1 + rnd() % 15, k;
        u32 want = 0;
        for (k = 0; k < count; k++, bit++) want = want * 2 + ((plain[bit / 8] >> (7 - bit % 8)) & 1);
        expect(JpegDecReadBits(&d, count) == want, "%d bits at %d", count, bit - count);
    }
}
/* The inverse DCT from its definition; the decoder's table holds quantizer * AAN scale factors. */
static void idct(void) {
    static const double scale[8] = {1.0, 1.3870398998260498, 1.3065630197525024, 1.1758755445480347,
                                    1.0, 0.78569495677948, 0.5411961078643799, 0.27589938044548035};
    int n, i, u, v, worst = 0;
    for (n = 0; n < 2000; n++) {
        s16 in[64] = {0};
        f32 q[64];
        u8 out[64];
        double quant[64];
        for (i = 0; i < 64; i++) { quant[i] = 1 + rnd() % 16; q[i] = (f32)(quant[i] * scale[i / 8] * scale[i % 8]); }
        in[0] = (int)(rnd() % 120) - 60;
        for (i = 0; i < 6; i++) in[rnd() % 64] = (int)(rnd() % 21) - 10;
        host_idct(out, in, q, 8, 32);
        for (i = 0; i < 64; i++) {
            double sum = 0;
            int d;
            for (v = 0; v < 8; v++)
                for (u = 0; u < 8; u++)
                    sum += (u ? 1 : sqrt(0.5)) * (v ? 1 : sqrt(0.5)) * in[v * 8 + u] * quant[v * 8 + u] *
                           cos((2 * (i % 8) + 1) * u * 3.14159265358979 / 16) * cos((2 * (i / 8) + 1) * v * 3.14159265358979 / 16);
            d = abs(out[i] - clamp(sum / 4 + 128));
            if (d > worst) worst = d;
            expect(d <= 1, "pixel %d: %d, reference %g", i, out[i], sum / 4 + 128);
        }
    }
}
/* The colour kernels use fused multiply-adds, then truncate and saturate. */
static void rgba_rows(void) {
    int y, u, v, i;
    for (y = 0; y < 256; y++)
        for (u = 0; u < 256; u++)
            for (v = 0; v < 256; v += 1) {
                u8 ys[4] = {y, y, y, y}, us[4] = {u, u, u, u}, vs[4] = {v, v, v, v}, alpha = 200, out[64];
                f32 cb = u - 128.0f, cr = v - 128.0f;
                int r = clamp(fused(1.4026f, cr, y)), g = clamp(fused(-0.34414f, cb, fused(-0.71414f, cr, y))), b = clamp(fused(1.772f, cb, y));
                JpegDecConvTileRow444ToRGBA8(out, ys, us, vs, &alpha);
                for (i = 0; i < 4; i++)
                    expect(out[2 * i] == 200 && out[2 * i + 1] == r && out[2 * i + 0x20] == g && out[2 * i + 0x21] == b,
                           "y %d u %d v %d: %d %d %d, console %d %d %d", y, u, v, out[2 * i + 1], out[2 * i + 0x20], out[2 * i + 0x21], r, g, b);
            }
}
static void yuy2_rows(void) {
    int n, i;
    for (n = 0; n < 200000; n++) {
        u8 y[16], u[8], v[8], out[32];
        u8 *d = out, *a = y, *b = u, *c = v;
        for (i = 0; i < 16; i++) y[i] = n < 256 ? n : rnd();
        for (i = 0; i < 8; i++) { u[i] = n < 256 ? n : rnd(); v[i] = n < 256 ? n : rnd(); }
        JpegDecConvRow422ToYUY2(d - 2, a, b, c, 4); /* the kernels step before each access */
        for (i = 0; i < 4; i++) {
            expect(out[2 * i] == clamp(fused(y[2 + i], 0.8595f, 16.5f)), "422 luma %d: %d", y[2 + i], out[2 * i]);
            expect(out[4 * (i / 2) + 1 + (i % 2) * 2] == clamp(fused(i % 2 ? v[2 + i / 2] : u[2 + i / 2], i % 2 ? 0.878f : 0.8757f, 16.5f)), "422 chroma");
        }
        JpegDecConvRow444ToYUY2(out - 2, y, u, v, 2);
        expect(out[0] == clamp(fused(y[2], 0.8595f, 16.5f)) && out[2] == clamp(fused(y[3], 0.8595f, 16.5f)), "444 luma");
        expect(out[1] == clamp(fused((u[2] + u[3]) * 0.5f, 0.8757f, 16.5f)) && out[3] == clamp(fused((v[2] + v[3]) * 0.5f, 0.878f, 16.5f)),
               "444 chroma %d %d, %d %d: %d %d", u[2], u[3], v[2], v[3], out[1], out[3]);
    }
}
int main(void) {
    run("thp: bit reader on a synthetic stream", bit_reader);
    run("thp: inverse DCT", idct);
    run("thp: YCbCr to RGBA rows", rgba_rows);
    run("thp: YCbCr to YUY2 rows", yuy2_rows);
    return 0;
}
#endif
