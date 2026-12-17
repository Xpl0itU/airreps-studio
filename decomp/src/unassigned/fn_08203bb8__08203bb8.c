/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08203bb8 — S605 CM4 image, flash 0x08203BB8, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08203bb8__08203bb8.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r0, [r3]
 *   cbz r0, .L8203bcc_08203bb8
 *   ldr r3, [pc, #0x14]
 *   subs r0, r0, r3
 *   asrs r3, r0, #3
 *   ldr r0, [pc, #0x10]
 *   muls r0, r3, r0
 *   uxtb r0, r0
 *   bx lr
 *   .L8203bcc_08203bb8:
 *   movs r0, #0xff
 *   bx lr
 *   .word 0x14232348  @ pool +0x18
 *   .word 0x0830bd68  @ pool +0x1c
 *   .word 0xaaaaaaab  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08203bb8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r3;
    r3 = 0x14232348u;
    r0 = *(uint32_t *)(uintptr_t)r3;
    if (r0 == 0) {
        goto L8203bcc_08203bb8;
    }
    r3 = 0x0830bd68u;
    r0 = r0 - r3;
    r3 = (uint32_t)((int32_t)r0 >> 3);
    r0 = 0xaaaaaaabu;
    r0 = r3 * r0;
    r0 = r0 & 0xffu;
    return r0;
L8203bcc_08203bb8:
    r0 = 0xff;
    return r0;
}
