/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082d93e0 — S705 CM4 image, flash 0x082D93E0, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082d93e0__082d93e0.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldrb.w r3, [r3, #0xb5c]
 *   cbz r3, .L82d93f6_082d93e0
 *   ldr r3, [pc, #0x10]
 *   ldr r1, [pc, #0x14]
 *   ldrh r3, [r3, #0x30]
 *   movs r2, #1
 *   mov r0, r2
 *   b.w ext_081fd324
 *   .L82d93f6_082d93e0:
 *   bx lr
 *   .word 0x04026c30  @ pool +0x18
 *   .word 0x14245812  @ pool +0x1c
 *   .word 0x060ce166  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd324(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d93e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x04026c30;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xb5c);
    if (r3 == 0) {
        return a0;
    }
    r3 = 0x14245812;
    uint32_t r1 = 0x060ce166;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 0x30);
    uint32_t r2 = 1;
    uint32_t r0 = r2;
    return ext_081fd324(r0, r1, r2, r3);
}
