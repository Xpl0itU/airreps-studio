/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * field16_store_off0__0828bf78 — S865 CM4 image, flash 0x0828BF78, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0828bf78__0828bf78.c.
 *
 * Original disassembly:
 *   movs r3, #0x40
 *   strh r3, [r0]
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field16_store_off0__0828bf78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x40;

    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0) = (uint16_t)r3;
    return 0;
}
