/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f5a9c — S605 CM4 image, flash 0x081F5A9C, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f5a9c__081f5a9c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r1
 *   cbz r0, .L81f5aae_081f5a9c
 *   cbz r1, .L81f5aae_081f5a9c
 *   movs r1, #4
 *   bl ext_082fcee4
 *   movs r3, #0
 *   strb r3, [r4]
 *   .L81f5aae_081f5a9c:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082fcee4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f5a9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    if (a0 != 0 && r4 != 0) {
        uint32_t r0 = ext_082fcee4(a0, 4, a2, a3);
        uint32_t r3 = 0;
        *(uint8_t *)(uintptr_t)r4 = (uint8_t)r3;
        return r0;
    }
    return a0;
}
