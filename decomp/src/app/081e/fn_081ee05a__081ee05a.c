/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081ee05a — S705 CM4 image, flash 0x081EE05A, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081ee05a__081ee05a.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbz r0, .L81ee074_081ee05a
 *   cbnz r2, .L81ee06e_081ee05a
 *   bl ext_081ecd38
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   .L81ee06a_081ee05a:
 *   uxtb r0, r0
 *   .L81ee06c_081ee05a:
 *   pop {r3, pc}
 *   .L81ee06e_081ee05a:
 *   bl ext_081ee018
 *   b .L81ee06a_081ee05a
 *   .L81ee074_081ee05a:
 *   movs r0, #1
 *   b .L81ee06c_081ee05a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ecd38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ee018(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ee05a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return 1;
    }
    if (a2 != 0) {
        uint32_t r0 = ext_081ee018(a0, a1, a2, a3);
        return r0 & 0xffu;
    }
    uint32_t r0 = ext_081ecd38(a0, a1, a2, a3);
    if (r0 != 0) {
        r0 = 1;
    }
    return r0 & 0xffu;
}
