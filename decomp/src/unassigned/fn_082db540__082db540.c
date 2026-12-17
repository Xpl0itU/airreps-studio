/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082db540 — S605 CM4 image, flash 0x082DB540, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082db540__082db540.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldrb.w r3, [r3, #0xb5c]
 *   cbz r3, .L82db556_082db540
 *   ldr r3, [pc, #0x10]
 *   ldr r1, [pc, #0x14]
 *   ldrh r3, [r3, #0x30]
 *   movs r2, #1
 *   mov r0, r2
 *   b.w ext_081fde44
 *   .L82db556_082db540:
 *   bx lr
 *   .word 0x04026c30  @ pool +0x18
 *   .word 0x142457f2  @ pool +0x1c
 *   .word 0x060d0394  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fde44(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082db540(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)0x04026c30u + 0xb5c);
    if (r3 != 0) {
        uint32_t r3b = 0x142457f2u;
        uint32_t r1 = 0x060d0394u;
        r3b = *(uint16_t *)((uint8_t *)(uintptr_t)r3b + 0x30);
        uint32_t r2 = 1;
        uint32_t r0 = r2;
        return ext_081fde44(r0, r1, r2, r3b);
    }
    return a0;
}
