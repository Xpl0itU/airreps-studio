/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc15@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * struct_init_fields__081cc1d4 — S865 CM4 image, flash 0x081CC1D4, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081cc1d4__081cc1d4.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   str r3, [r0, #0x48]
 *   movs r3, #1
 *   strb.w r3, [r0, #0x20]
 *   movs r3, #3
 *   strb r3, [r0, #0x19]
 *   strb r3, [r0, #0xf]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t struct_init_fields__081cc1d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;

    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x48) = r3;
    r3 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x20) = (uint8_t)r3;
    r3 = 3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x19) = (uint8_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xf) = (uint8_t)r3;
    return a0;
}
