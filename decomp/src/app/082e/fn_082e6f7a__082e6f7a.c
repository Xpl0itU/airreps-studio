/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082e6f7a — S605 CM4 image, flash 0x082E6F7A, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082e6f7a__082e6f7a.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [r0, #0x14]
 *   ldr r0, [r0, #0x1c]
 *   bl ext_082e976c
 *   subs r0, r4, r0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082e976c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082e6f7a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r4;
    r4 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x14);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x1c);
    r0 = ext_082e976c(r0, a1, a2, a3);
    r0 = r4 - r0;
    return r0;
}
