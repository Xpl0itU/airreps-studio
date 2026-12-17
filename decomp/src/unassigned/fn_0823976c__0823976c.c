/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0823976c — S605 CM4 image, flash 0x0823976C, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0823976c__0823976c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082392e0
 *   cbz r0, .L8239780_0823976c
 *   movs r0, #0
 *   bl ext_08239608
 *   mvn.w r0, #1
 *   .L823977e_0823976c:
 *   pop {r3, pc}
 *   .L8239780_0823976c:
 *   movs r0, #1
 *   b .L823977e_0823976c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082392e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08239608(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823976c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082392e0(a0, a1, a2, a3);
    if (r0 == 0)
        return 1;
    r0 = 0;
    (void)ext_08239608(r0, a1, a2, a3);
    return ~1u;
}
