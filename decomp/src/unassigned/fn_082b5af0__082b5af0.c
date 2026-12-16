/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082b5af0 — S705 CM4 image, flash 0x082B5AF0, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082b5af0__082b5af0.c.
 *
 * Original disassembly:
 *   cmn.w r0, #0x1f
 *   blt .L82b5b00_082b5af0
 *   cmp r0, #0x1f
 *   bgt .L82b5b06_082b5af0
 *   lsls r0, r0, #1
 *   sxtb r0, r0
 *   bx lr
 *   .L82b5b00_082b5af0:
 *   mvn.w r0, #0x3e
 *   bx lr
 *   .L82b5b06_082b5af0:
 *   movs r0, #0x3f
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082b5af0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if ((int32_t)a0 < -0x1f) {
        return ~0x3eu;
    }
    if ((int32_t)a0 > 0x1f) {
        return 0x3f;
    }
    uint32_t r0 = a0 << 1;
    r0 = (uint32_t)(int32_t)(int8_t)r0;
    return r0;
}
