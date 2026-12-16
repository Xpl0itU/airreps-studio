/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08270eb4 — S705 CM4 image, flash 0x08270EB4, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08270eb4__08270eb4.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0
 *   ldr r1, [pc, #0x18]
 *   ldr r0, [pc, #0x1c]
 *   bl ext_081fc2c4
 *   ldr r3, [pc, #0x18]
 *   ldrb.w r2, [r3, #0x15c]
 *   cbz r2, .L8270ece_08270eb4
 *   ldrh.w r0, [r3, #0x136]
 *   .L8270ecc_08270eb4:
 *   pop {r3, pc}
 *   .L8270ece_08270eb4:
 *   movs r0, #0x1f
 *   b .L8270ecc_08270eb4
 *   .word 0x06047e6a  @ pool +0x20
 *   .word 0x08307987  @ pool +0x24
 *   .word 0x14241034  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2c4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08270eb4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    (void)ext_081fc2c4(0x08307987u, 0x06047e6au, 0, a3);
    r3 = 0x14241034u;
    if (*(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x15c) != 0) {
        return *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 0x136);
    }
    return 0x1f;
}
