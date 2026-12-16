/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082444c4 — S705 CM4 image, flash 0x082444C4, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082444c4__082444c4.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x10]
 *   ldr r1, [pc, #0x10]
 *   ldrb r3, [r4, #1]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #1
 *   bl ext_08302348
 *   ldrb r0, [r4, #1]
 *   pop {r4, pc}
 *   .word 0x1423a8f4  @ pool +0x14
 *   .word 0x060a2061  @ pool +0x18
 *   .word 0x08330db0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082444c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x1423a8f4u;
    uint32_t r1 = 0x060a2061u;
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 1);
    uint32_t r0 = 0x08330db0u;
    uint32_t r2 = 1;
    (void)ext_08302348(r0, r1, r2, r3);
    return *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 1);
}
