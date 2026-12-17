/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 50 seeded input cases (78 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081d9254 — S605 CM4 image, flash 0x081D9254, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081d9254__081d9254.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr.w r3, [r3, #0xc4]
 *   movs r0, #2
 *   cbz r3, .L81d9260_081d9254
 *   bx r3
 *   .L81d9260_081d9254:
 *   b.w ext_083058e8
 *   .word 0x14209fc8  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083058e8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d9254(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14209fc8;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0xc4);
    uint32_t r0 = 2;
    if (r3 != 0) {
        return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, a1, a2, r3);
    }
    return ext_083058e8(r0, a1, a2, r3);
}
