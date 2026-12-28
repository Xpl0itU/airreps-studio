/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc15@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * struct_init_fields__082d3134 — S865 CM4 image, flash 0x082D3134, 14 bytes.
 * Module: bt/dm2l/dm2l_core [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082d3134__082d3134.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r4, #1
 *   strb r4, [r0, #0xc]
 *   strb r1, [r0, #0xd]
 *   strb r2, [r0, #0xe]
 *   strb r3, [r0, #0xf]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t struct_init_fields__082d3134(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 1;

    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = (uint8_t)r4;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xd) = (uint8_t)a1;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xe) = (uint8_t)a2;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xf) = (uint8_t)a3;
    return a0;
}
