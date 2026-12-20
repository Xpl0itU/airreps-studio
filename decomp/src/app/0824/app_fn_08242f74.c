/*
 * app_fn_08242f74 -- S865 stock function at 0x08242F74.
 *
 * C conversion (Task FQ, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FQ run, 2026-12-19): byte ladder across GCC
 * 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0 (no byte-identical build); semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 1/1 (full). FP observation tier: hard-float build, result register s0 compared bit-exact (Task FQ FP_HARD extension; negative control at +1 ULP FAILs).
 * Candidate generated locally by a hand-written natural C candidate (FP hand route);
 * source of record for the proof is
 * cwork/fp-band1/hand/fn_08242f74__08242f74.c.
 */
#include <stdint.h>
#include <stddef.h>

static inline float _f32(uint32_t b)
{   float f; __builtin_memcpy(&f, &b, 4); return f; }

float fn_08242f74(int32_t a0)
{
    return (float)a0 * _f32(0x3D79DB23u);
}
