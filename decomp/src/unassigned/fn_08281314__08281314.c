/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08281314 — S605 CM4 image, flash 0x08281314, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08281314__08281314.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x10]
 *   movs r2, #0xc
 *   bl ext_08281be0
 *   clz.w r0, r0
 *   lsrs r0, r0, #5
 *   pop {r3, pc}
 *   .word 0x08328f68  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281be0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08281314(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x08328f68u;
    uint32_t r0 = ext_08281be0(a0, r1, 0xcu, a3);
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
