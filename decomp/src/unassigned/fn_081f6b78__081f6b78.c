/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081f6b78 — S705 CM4 image, flash 0x081F6B78, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081f6b78__081f6b78.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   cbz r0, .L81f6b92_081f6b78
 *   bl ext_081f6d24
 *   mov r4, r0
 *   cbz r0, .L81f6b90_081f6b78
 *   bl ext_081f6d14
 *   mov r0, r4
 *   bl ext_081f6c86
 *   movs r0, #0
 *   .L81f6b90_081f6b78:
 *   pop {r4, pc}
 *   .L81f6b92_081f6b78:
 *   movs r0, #3
 *   b .L81f6b90_081f6b78
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f6c86(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f6d14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f6d24(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f6b78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return 3;
    }
    uint32_t r4 = ext_081f6d24(a0, a1, a2, a3);
    if (r4 == 0) {
        return 0;
    }
    (void)ext_081f6d14(r4, a1, a2, a3);
    (void)ext_081f6c86(r4, a1, a2, a3);
    return 0;
}
