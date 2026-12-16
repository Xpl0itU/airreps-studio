/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0833daec — S705 CM4 image, flash 0x0833DAEC, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833daec__0833daec.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0833d4f8
 *   clz.w r0, r0
 *   lsrs r0, r0, #5
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833d4f8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833daec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_0833d4f8(a0, a1, a2, a3);
    uint32_t n = 0;
    if (v == 0) {
        n = 32;
    } else {
        while ((v & 0x80000000u) == 0) {
            v <<= 1;
            n++;
        }
    }
    return n >> 5;
}
