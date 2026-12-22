#ifndef DOL_AXFX_HOST_H
#define DOL_AXFX_HOST_H

/* C forms of the delay lines in the AXFX reverb assembly, for host builds. The including file
 * defines AXFX_HOST_LINE as its delay line type. Points and lengths are byte offsets. */

static f32 *axfx_line_at(AXFX_HOST_LINE *line, s32 offset) {
    return (f32 *)((u8 *)line->inputs + offset);
}

/* Stores a value and gives the delayed one, which also stays in lastOutput. */
static f32 axfx_line_step(AXFX_HOST_LINE *line, f32 value) {
    *axfx_line_at(line, line->inPoint) = value;
    line->inPoint += 4;
    if (line->inPoint == line->length) line->inPoint = 0;
    line->lastOutput = *axfx_line_at(line, line->outPoint);
    line->outPoint += 4;
    if (line->outPoint == line->length) line->outPoint = 0;
    return line->lastOutput;
}

static f32 axfx_comb(AXFX_HOST_LINE *line, f32 coef, f32 in) {
    return axfx_line_step(line, coef * line->lastOutput + in);
}

static f32 axfx_all_pass(AXFX_HOST_LINE *line, f32 coef, f32 in) {
    f32 last = line->lastOutput;
    f32 value = coef * last + in;

    axfx_line_step(line, value);
    return last - coef * value;
}

#endif
