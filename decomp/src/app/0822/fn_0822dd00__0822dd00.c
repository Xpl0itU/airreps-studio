/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0822dd00 — S605 CM4 image, flash 0x0822DD00, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0822dd00__0822dd00.c.
 *
 * Original disassembly:
 *   ldr r3, [r0]
 *   strh.w r3, [r1, #0x400]
 *   movs r3, #0x10
 *   str.w r3, [r1, #0x404]
 *   mov r0, r1
 *   b.w ext_0822bd0c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822bd0c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0822dd00(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0);
    *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 0x400) = (uint16_t)r3;
    r3 = 0x10u;
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0x404) = r3;
    uint32_t r0 = a1;
    return ext_0822bd0c(r0, a1, a2, r3);
}
