/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081ddd0e — S605 CM4 image, flash 0x081DDD0E, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081ddd0e__081ddd0e.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r1, #1
 *   movs r0, #0
 *   bl ext_081de32c
 *   bl ext_081ded18
 *   movs r1, #0
 *   mov r0, r1
 *   bl ext_081de32c
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de32c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ded18(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ddd0e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1;

    r1 = 1;
    r0 = 0;
    r0 = ext_081de32c(r0, r1, a2, a3);
    r0 = ext_081ded18(r0, r1, a2, a3);
    r1 = 0;
    r0 = r1;
    r0 = ext_081de32c(r0, r1, a2, a3);
    r0 = 0;
    return r0;
}
