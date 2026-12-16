/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0827f1a2 — S705 CM4 image, flash 0x0827F1A2, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch-quarantine/fn_0827f1a2__0827f1a2.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0x10
 *   bl ext_0827fa80
 *   clz.w r0, r0
 *   lsrs r0, r0, #5
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827fa80(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827f1a2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0827fa80(a0, a1, 0x10u, a3);
    (void)a2;
    r0 = (r0 == 0) ? 32u : (uint32_t)__builtin_clz(r0);
    r0 = r0 >> 5;
    return r0;
}
