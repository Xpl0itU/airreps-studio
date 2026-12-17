/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082587a4 — S605 CM4 image, flash 0x082587A4, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082587a4__082587a4.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_08261ee0
 *   cbz r0, .L82587b8_082587a4
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_082585fc
 *   .L82587b8_082587a4:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082585fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08261ee0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082587a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4;
    r4 = r0;
    r0 = ext_08261ee0(r0, r1, r2, r3);
    if (r0 == 0) {
        return r0;
    }
    r0 = r4;
    return ext_082585fc(r0, r1, r2, r3);
}
