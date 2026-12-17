/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08207ec0 — S605 CM4 image, flash 0x08207EC0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08207ec0__08207ec0.c.
 *
 * Original disassembly:
 *   cbz r0, .L8207ecc_08207ec0
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0
 *   b.w ext_08304fa8
 *   .L8207ecc_08207ec0:
 *   ldrh.w r0, [r1], #3
 *   b.w ext_08207e2c
 *   .word 0x06069177  @ pool +0x14
 *   .word 0x08334be8  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08207e2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08304fa8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08207ec0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;

    if (r0 == 0) {
        r0 = *(uint16_t *)(uintptr_t)r1;
        r1 = r1 + 3;
        return ext_08207e2c(r0, r1, r2, r3);
    }
    r1 = 0x06069177;
    r0 = 0x08334be8;
    r2 = 0;
    return ext_08304fa8(r0, r1, r2, r3);
}
