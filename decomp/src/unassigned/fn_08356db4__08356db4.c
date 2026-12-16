/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08356db4 — S705 CM4 image, flash 0x08356DB4, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08356db4__08356db4.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldrh r3, [r0]
 *   add r3, r0
 *   mov r1, r0
 *   ldrb.w r0, [r3, #-0x2]
 *   ldr r3, [pc, #0x10]
 *   add.w r0, r0, r0, lsl #1
 *   add.w r0, r3, r0, lsl #2
 *   bl ext_0833f270
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x14245850  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833f270(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08356db4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)(uintptr_t)a0;
    r3 = r3 + a0;
    uint32_t r1 = a0;
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 - 2);
    uint32_t r3_2 = 0x14245850u;
    r0 = r0 + (r0 << 1);
    r0 = r3_2 + (r0 << 2);
    (void)ext_0833f270(r0, r1, a2, r3_2);
    return 0;
}
