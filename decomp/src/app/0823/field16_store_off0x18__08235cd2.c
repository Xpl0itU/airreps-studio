/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc15@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * field16_store_off0x18__08235cd2 — S865 CM4 image, flash 0x08235CD2, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08235cd2__08235cd2.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   strh r3, [r0, #0x18]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field16_store_off0x18__08235cd2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x18) = (uint16_t)r3;
    return a0;
}
