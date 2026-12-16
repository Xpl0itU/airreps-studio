/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08203098 — S705 CM4 image, flash 0x08203098, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08203098__08203098.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r0, [r3]
 *   cbz r0, .L82030ac_08203098
 *   ldr r3, [pc, #0x14]
 *   subs r0, r0, r3
 *   asrs r3, r0, #3
 *   ldr r0, [pc, #0x10]
 *   muls r0, r3, r0
 *   uxtb r0, r0
 *   bx lr
 *   .L82030ac_08203098:
 *   movs r0, #0xff
 *   bx lr
 *   .word 0x142323c4  @ pool +0x18
 *   .word 0x08307f5c  @ pool +0x1c
 *   .word 0xaaaaaaab  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08203098(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142323c4;
    uint32_t r0 = *(uint32_t *)(uintptr_t)r3;
    if (r0 == 0)
        goto L82030ac_08203098;
    r3 = 0x08307f5c;
    r0 = r0 - r3;
    r3 = (uint32_t)((int32_t)r0 >> 3);
    r0 = 0xaaaaaaab;
    r0 = r3 * r0;
    r0 = r0 & 0xff;
    return r0;
L82030ac_08203098:
    return 0xff;
}
