/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08335764 — S705 CM4 image, flash 0x08335764, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08335764__08335764.c.
 *
 * Original disassembly:
 *   add.w r3, r0, #8
 *   mov.w r2, #-1
 *   strd.w r2, r3, [r0, #8]
 *   str r3, [r0, #4]
 *   str r3, [r0, #0x10]
 *   movs r3, #0
 *   str r3, [r0]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08335764(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0 + 8;
    uint32_t r2 = 0xffffffffu;
    (void)a1;
    (void)a2;
    (void)a3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8) = r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10) = r3;
    r3 = 0;
    *(uint32_t *)(uintptr_t)a0 = r3;
    return a0;
}
