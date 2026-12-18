/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082f9b26 — S705 CM4 image, flash 0x082F9B26, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082f9b26__082f9b26.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movw.w r3, #0x7fff
 *   cmp r0, r3
 *   beq .L82f9b3a_082f9b26
 *   movs r2, #3
 *   bl ext_082f8144
 *   sxtb r0, r0
 *   .L82f9b38_082f9b26:
 *   pop {r3, pc}
 *   .L82f9b3a_082f9b26:
 *   movs r0, #0
 *   b .L82f9b38_082f9b26
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082f8144(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082f9b26(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = 0x7fff;
    if (r0 == r3) {
        return 0;
    }
    uint32_t r2 = 3;
    r0 = ext_082f8144(r0, a1, r2, r3);
    return (uint32_t)(int32_t)(int8_t)r0;
}
