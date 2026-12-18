/*
 * Conversion proof (Task CV, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue-full.json, decomp/cwork/adjudication-residue.json.
 * leaf_movs_str_str_strb__081cc200 — S865 CM4 image, flash 0x081CC200, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_081cc200__081cc200.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   str r3, [r0, #0x24]
 *   str r3, [r0, #0x48]
 *   strb r3, [r0, #0x18]
 *   strb r3, [r0, #0x19]
 *   strb.w r3, [r0, #0x20]
 *   ldrb r2, [r0, #0xe]
 *   and.w r2, r2, #2
 *   strb r2, [r0, #0xe]
 *   strb r3, [r0, #0xf]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_movs_str_str_strb__081cc200(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r2;

    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x24) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x48) = r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x18) = (uint8_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x19) = (uint8_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x20) = (uint8_t)r3;
    r2 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xe);
    r2 = r2 & 2;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xe) = (uint8_t)r2;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xf) = (uint8_t)r3;
    return a0;
}
