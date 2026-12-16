/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08294d98 — S705 CM4 image, flash 0x08294D98, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08294d98__08294d98.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08302728
 *   ldrb r3, [r0]
 *   ldr r2, [pc, #0xc]
 *   movs r1, #0xc
 *   subs r3, #0x30
 *   mla.w r3, r1, r3, r2
 *   ldrb r0, [r3, #8]
 *   pop {r3, pc}
 *   .word 0x142415d0  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302728(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08294d98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08302728(a0, a1, a2, a3);
    uint32_t r3 = *(uint8_t *)(uintptr_t)r0;
    uint32_t r2 = 0x142415d0;
    uint32_t r1 = 0xc;
    r3 = r3 - 0x30;
    r3 = r1 * r3 + r2;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 8);
    return r0;
}
