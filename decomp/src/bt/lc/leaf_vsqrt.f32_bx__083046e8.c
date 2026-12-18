/*
 * Conversion proof (Task DM, 2026-12-15): C-byte — byte-identical: llvm-et@-Os float-abi=hard, llvm-et@-O2 float-abi=hard, llvm-et@-O1 float-abi=hard (FP-register-aware build, -mfloat-abi=hard; section bytes equal the original exactly)
 * Proof tools: decomp/cwork/tools/verify_dm_batch.py byteprobe; record: decomp/cwork/adjudication-dm-batch.json.
 * leaf_vsqrt.f32_bx__083046e8 — S865 CM4 image, flash 0x083046E8.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate source: decomp/cwork/dm/fn_083046e8__083046e8.c.
 *
 * Original disassembly:
 *   vsqrt.f32 s0, s0
 *   bx lr
 */
#include <math.h>

float leaf_vsqrt.f32_bx__083046e8(float x)
{
    return sqrtf(x);
}
