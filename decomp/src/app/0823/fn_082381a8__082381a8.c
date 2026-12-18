/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082381a8 — S605 CM4 image, flash 0x082381A8, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082381a8__082381a8.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_081d9b10
 *   bl ext_081d99d4
 *   str r0, [r4]
 *   movs r0, #0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d99d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d9b10(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082381a8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_081d9b10(a0, a1, a2, a3);
    r0 = ext_081d99d4(r0, a1, a2, a3);
    *(uint32_t *)(uintptr_t)r4 = r0;
    return 0;
}
