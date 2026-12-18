/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08281302 — S605 CM4 image, flash 0x08281302, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08281302__08281302.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0x10
 *   bl ext_08281be0
 *   clz.w r0, r0
 *   lsrs r0, r0, #5
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281be0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08281302(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08281be0(a0, a1, 0x10u, a3);
    uint32_t clz = 0;
    if (r0 == 0u) {
        clz = 32u;
    } else {
        while ((r0 & 0x80000000u) == 0u) {
            r0 <<= 1;
            clz++;
        }
    }
    r0 = clz >> 5;
    return r0;
}
