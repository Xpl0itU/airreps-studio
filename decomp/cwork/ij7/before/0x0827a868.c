/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_ldr_ldrh_ands_itt__0827a868 — S865 CM4 image, flash 0x0827A868, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0827a868__0827a868.c.
 *
 * Original disassembly:
 *   ldr r3, [r0, #0xc]
 *   ldrh.w r3, [r3, #0x40]
 *   ands.w r0, r3, #0x4000
 *   itt ne
 *   mvnne r3, r3
 *   ubfxne.w r0, r3, #0xf, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_ldrh_ands_itt__0827a868(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    uint32_t r0;

    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 0x40);
    r0 = r3 & 0x4000u;
    if (r0 != 0) {
        r3 = ~r3; /* mvnne r3, r3 */
        r0 = (r3 >> 0xf) & 1u; /* ubfxne.w r0, r3, #0xf, #1 */
    }
    return r0;
}
