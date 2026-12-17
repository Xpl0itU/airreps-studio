/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0820ef7c — S605 CM4 image, flash 0x0820EF7C, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0820ef7c__0820ef7c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0821acf0
 *   ldrh r0, [r0, #4]
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821acf0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820ef7c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0821acf0(a0, a1, a2, a3);
    return (uint32_t)*(uint16_t *)((uint8_t *)(uintptr_t)r0 + 4);
}
