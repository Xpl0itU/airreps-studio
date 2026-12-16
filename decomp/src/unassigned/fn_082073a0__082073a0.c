/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082073a0 — S705 CM4 image, flash 0x082073A0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082073a0__082073a0.c.
 *
 * Original disassembly:
 *   cbz r0, .L82073ac_082073a0
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0
 *   b.w ext_08301a38
 *   .L82073ac_082073a0:
 *   ldrh.w r0, [r1], #3
 *   b.w ext_0820730c
 *   .word 0x06068994  @ pool +0x14
 *   .word 0x08330a68  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820730c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301a38(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082073a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0)
        return ext_08301a38(0x08330a68, 0x06068994, 0, a3);
    uint16_t r0 = *(uint16_t *)(uintptr_t)a1;
    uint32_t r1 = a1 + 3;
    return ext_0820730c(r0, r1, a2, a3);
}
