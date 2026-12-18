/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_ldr_tst_ite_mov__081cc344 — S865 CM4 image, flash 0x081CC344, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081cc344__081cc344.c.
 *
 * Original disassembly:
 *   ldr r3, [r0, #0x28]
 *   tst.w r3, #0xe
 *   ite eq
 *   moveq.w r0, #-1
 *   movne r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_tst_ite_mov__081cc344(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x28);
    uint32_t r0;

    if ((r3 & 0xe) == 0) {
        r0 = 0xffffffffu;
    } else {
        r0 = 0;
    }
    return r0;
}
