/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08241790 — S605 CM4 image, flash 0x08241790, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08241790__08241790.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r0, #0x44
 *   bl ext_08306288
 *   mov r4, r0
 *   cbz r0, .L82417aa_08241790
 *   movs r2, #0x44
 *   movs r1, #0
 *   bl ext_083051c8
 *   mov r0, r4
 *   bl ext_08241754
 *   .L82417aa_08241790:
 *   mov r0, r4
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08241754(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083051c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306288(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08241790(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x44;
    r0 = ext_08306288(r0, a1, a2, a3);
    uint32_t r4 = r0;
    if (r0 != 0) {
        uint32_t r1 = 0;
        uint32_t r2 = 0x44;
        r0 = ext_083051c8(r0, r1, r2, a3);
        r0 = r4;
        r0 = ext_08241754(r4, r1, r2, a3);
    }
    return r4;
}
