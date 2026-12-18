/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0827b3c0 — S605 CM4 image, flash 0x0827B3C0, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0827b3c0__0827b3c0.c.
 *
 * Original disassembly:
 *   ubfx.w r0, r0, #0, #0x17
 *   push {r3, lr}
 *   orr.w r0, r0, #0x5c800000
 *   bl ext_08281070
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281070(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827b3c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 & 0x7fffff;
    r0 = r0 | 0x5c800000;
    r0 = ext_08281070(r0, a1, a2, a3);
    r0 = r0 - 0;
    if (r0 != 0) {
        r0 = 1;
    }
    return r0;
}
