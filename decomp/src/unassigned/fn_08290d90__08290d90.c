/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08290d90 — S705 CM4 image, flash 0x08290D90, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08290d90__08290d90.c.
 *
 * Original disassembly:
 *   mov r1, r0
 *   push {r3, lr}
 *   ldr r2, [pc, #0xc]
 *   movs r0, #0
 *   bl ext_08281bec
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   pop {r3, pc}
 *   .word 0x08290a6d  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281bec(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08290d90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08281bec(0, a0, 0x08290a6d, a3);
    if (r0 != 0) {
        r0 = 1;
    }
    return r0;
}
