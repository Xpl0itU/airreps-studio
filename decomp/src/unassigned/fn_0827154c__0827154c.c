/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0827154c — S705 CM4 image, flash 0x0827154C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0827154c__0827154c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_0827f548
 *   cbz r4, .L827155e_0827154c
 *   mov r0, r4
 *   bl ext_08271534
 *   mov r4, r0
 *   .L827155e_0827154c:
 *   bl ext_0827f564
 *   mov r0, r4
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08271534(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827f548(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827f564(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827154c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_0827f548(a0, a1, a2, a3);
    if (r4 != 0) {
        r0 = ext_08271534(r4, a1, a2, a3);
        r4 = r0;
    }
    (void)ext_0827f564(r0, a1, a2, a3);
    return r4;
}
