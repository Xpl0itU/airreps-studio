/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * field32_load_off0x11c__082e6088 — S865 CM4 image, flash 0x082E6088, 14 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082e6088__082e6088.c.
 *
 * Original disassembly:
 *   mov.w r3, #-0x50000000
 *   ldr.w r0, [r3, #0x11c]
 *   and.w r0, r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field32_load_off0x11c__082e6088(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xb0000000u;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x11c);

    r0 = r0 & 1u;
    return r0;
}
