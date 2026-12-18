/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081f6e84 — S705 CM4 image, flash 0x081F6E84, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081f6e84__081f6e84.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_081f6bcc
 *   cbz r0, .L81f6ea0_081f6e84
 *   ldr r0, [r0, #4]
 *   cbz r0, .L81f6e96_081f6e84
 *   bl ext_081ed104
 *   .L81f6e96_081f6e84:
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_081f6b78
 *   .L81f6ea0_081f6e84:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ed104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f6b78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f6bcc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f6e84(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_081f6bcc(a0, a1, a2, a3);
    if (r0 == 0) {
        return 0;
    }
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4);
    if (r0 != 0) {
        (void)ext_081ed104(r0, a1, a2, a3);
    }
    return ext_081f6b78(r4, a1, a2, a3);
}
