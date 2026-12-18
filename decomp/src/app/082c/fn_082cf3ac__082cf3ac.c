/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082cf3ac — S705 CM4 image, flash 0x082CF3AC, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082cf3ac__082cf3ac.c.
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

uint32_t fn_082cf3ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = (uint8_t)r4;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xd) = (uint8_t)a1;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xe) = (uint8_t)a2;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xf) = (uint8_t)a3;
    return a0;
}
