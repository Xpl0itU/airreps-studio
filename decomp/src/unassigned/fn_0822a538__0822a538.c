/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0822a538 — S705 CM4 image, flash 0x0822A538, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0822a538__0822a538.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x10]
 *   ldr r1, [pc, #0x10]
 *   ldr r3, [r4, #4]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #1
 *   bl ext_08302348
 *   ldr r0, [r4, #4]
 *   pop {r4, pc}
 *   .word 0x14235680  @ pool +0x14
 *   .word 0x06090af1  @ pool +0x18
 *   .word 0x083306b0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0822a538(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x14235680u;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
    (void)ext_08302348(0x083306b0u, 0x06090af1u, 1, r3);
    return *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
}
