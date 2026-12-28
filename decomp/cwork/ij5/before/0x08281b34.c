/*
 * Conversion proof (Task CV, 2026-12-14): C-byte — byte-identical: gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue-full.json.
 * struct_init_fields__08281b34 — S865 CM4 image, flash 0x08281B34, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_08281b34__08281b34.c.
 *
 * Original disassembly:
 *   lsrs r3, r1, #8
 *   strb r3, [r0, #1]
 *   strb r1, [r0]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t struct_init_fields__08281b34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a1 >> 8;

    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1) = (uint8_t)r3;
    *(uint8_t *)(uintptr_t)a0 = (uint8_t)a1;
    return a0;
}
