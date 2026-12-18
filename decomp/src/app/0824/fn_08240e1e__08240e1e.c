/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08240e1e — S705 CM4 image, flash 0x08240E1E, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08240e1e__08240e1e.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0825b138
 *   cmp r0, #1
 *   beq .L8240e32_08240e1e
 *   cmp r0, #2
 *   ite ne
 *   movne r0, #0x23
 *   moveq r0, #0x32
 *   .L8240e30_08240e1e:
 *   pop {r3, pc}
 *   .L8240e32_08240e1e:
 *   movs r0, #0x2d
 *   b .L8240e30_08240e1e
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825b138(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08240e1e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0825b138(a0, a1, a2, a3);
    if (r0 == 1) {
        r0 = 0x2d;
    } else if (r0 != 2) {
        r0 = 0x23;
    } else {
        r0 = 0x32;
    }
    return r0;
}
