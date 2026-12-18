/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_push_movs_strb_movs__08244de4 — S865 CM4 image, flash 0x08244DE4, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08244de4__08244de4.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r4, #0x15
 *   strb r4, [r0]
 *   movs r0, #0
 *   strb r0, [r1]
 *   movs r1, #0x7f
 *   strb r1, [r2]
 *   movs r2, #0x10
 *   strb r2, [r3]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_push_movs_strb_movs__08244de4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x15;

    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0) = (uint8_t)r4;
    *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 0) = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)a2 + 0) = 0x7f;
    *(uint8_t *)((uint8_t *)(uintptr_t)a3 + 0) = 0x10;
    return 0;
}
