/*
 * app_fn_0825db34 -- S865 stock function at 0x0825DB34.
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
 * cwork/fp-band1/hand/fn_0825db34__0825db34.c.
 */
#include <stdint.h>

float fn_0825db34(float x)
{
    int32_t i = (int32_t)(2.0f * x);
    if (x < 0.0f)
        i = -i;
    const float *tab = (const float *)0x083179FCu;
    int32_t j = (i > 180) ? (i - 180) : (180 - i);
    return tab[j];
}
