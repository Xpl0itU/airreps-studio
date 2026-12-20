/*
 * app_fn_0825db68 -- S865 stock function at 0x0825DB68.
 *
 * C conversion (Task FR, 2026-12-20) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FR run, 2026-12-20): byte ladder across GCC
 * 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0 (no byte-identical build); semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 1/1 (full). FP observation tier: hard-float build, result register s0 compared bit-exact (Task FQ FP_HARD extension).
 * Candidate generated locally by a hand-written natural C candidate (FP hand route);
 * source of record for the proof is
 * cwork/fp-band1/hand/fn_0825db68__0825db68.c.
 */
#include <stdint.h>
#include <math.h>

void fn_0825db68(const float *a, const float *b, float *out)
{
    float s5 = b[1], s6 = b[0], s9 = b[2], s11 = b[3];
    float s10 = a[0], s8 = a[1], s15 = a[2], s7 = a[3];
    float s13 = s10 * s5;
    float s12 = -(s5 * s8);
    float s14;
    s13 = __builtin_fmaf(s6, s8, s13);
    s12 = __builtin_fmaf(s10, s6, s12);
    s13 = __builtin_fmaf(-s9, s7, s13);
    s14 = s5 * s7;
    s12 = __builtin_fmaf(-s15, s9, s12);
    s13 = __builtin_fmaf(s15, s11, s13);
    s14 = __builtin_fmaf(s6, s15, s14);
    s15 = -(s15 * s5);
    s14 = __builtin_fmaf(s10, s9, s14);
    s15 = __builtin_fmaf(s6, s7, s15);
    s12 = __builtin_fmaf(-s7, s11, s12);
    s15 = __builtin_fmaf(s8, s9, s15);
    s14 = __builtin_fmaf(-s8, s11, s14);
    s15 = __builtin_fmaf(s10, s11, s15);
    out[0] = s12;
    out[1] = s13;
    out[2] = s14;
    out[3] = s15;
}
