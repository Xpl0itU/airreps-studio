/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * field16_load_off0xbc__0833a4be — S865 CM4 image, flash 0x0833A4BE, 10 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0833a4be__0833a4be.c.
 *
 * Original disassembly:
 *   ldrh.w r3, [r0, #0xbc]
 *   str r3, [r1]
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field16_load_off0xbc__0833a4be(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0xbc);

    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0) = r3;
    return 0;
}
