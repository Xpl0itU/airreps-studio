/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08267d28 — S705 CM4 image, flash 0x08267D28, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08267d28__08267d28.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   bl ext_081fc2f0
 *   ldr r3, [pc, #0xc]
 *   movs r2, #1
 *   strb r2, [r3]
 *   pop {r3, pc}
 *   .word 0x06042f66  @ pool +0x14
 *   .word 0x08307935  @ pool +0x18
 *   .word 0x14240f1c  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2f0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08267d28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0;
    uint32_t r1 = 0x06042f66u;
    uint32_t r0 = 0x08307935u;
    r0 = ext_081fc2f0(r0, r1, r2, a3);
    uint32_t r3 = 0x14240f1cu;
    r2 = 1;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    return r0;
}
