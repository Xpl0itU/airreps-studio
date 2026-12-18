/*
 * Conversion proof (Task DM, 2026-12-15): C-byte — byte-identical: gcc13@-Os float-abi=hard, gcc13@-O1 float-abi=hard, gcc15@-Os float-abi=hard, gcc15@-O1 float-abi=hard (FP-register-aware build, -mfloat-abi=hard; section bytes equal the original exactly)
 * Proof tools: decomp/cwork/tools/verify_dm_batch.py byteprobe; record: decomp/cwork/adjudication-dm-batch.json.
 * leaf_vmov_bic_vmov_bx__08303ab0 — S865 CM4 image, flash 0x08303AB0.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate source: decomp/cwork/dm/fn_08303ab0__08303ab0.c.
 *
 * Original disassembly:
 *   vmov.w r3, s0
 *   bic.w r3, r3, #0x80000000
 *   vmov.w s0, r3
 *   bx lr
 */
#include <stdint.h>
#include <string.h>

float leaf_vmov_bic_vmov_bx__08303ab0(float x)
{
    uint32_t u;
    memcpy(&u, &x, sizeof(u));
    u &= 0x7fffffffu;
    memcpy(&x, &u, sizeof(x));
    return x;
}
