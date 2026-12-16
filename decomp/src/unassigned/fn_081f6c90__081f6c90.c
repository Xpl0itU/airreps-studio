/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081f6c90 — S705 CM4 image, flash 0x081F6C90, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081f6c90__081f6c90.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   ldr r5, [pc, #0x1c]
 *   ldr r4, [r5]
 *   cbnz r4, .L81f6caa_081f6c90
 *   movs r0, #0xa4
 *   bl ext_081ed0e8
 *   str r0, [r5]
 *   cbz r0, .L81f6cac_081f6c90
 *   movs r2, #0xa4
 *   mov r1, r4
 *   bl ext_08262838
 *   .L81f6caa_081f6c90:
 *   movs r0, #1
 *   .L81f6cac_081f6c90:
 *   pop {r3, r4, r5, pc}
 *   .word 0x142316c8  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ed0e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f6c90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = *(uint32_t *)(uintptr_t)0x142316c8;
    if (r4 != 0) {
        return 1;
    }
    uint32_t r0 = ext_081ed0e8(0xa4, a1, a2, a3);
    *(uint32_t *)(uintptr_t)0x142316c8 = r0;
    if (r0 == 0) {
        return 0;
    }
    (void)ext_08262838(r0, 0, 0xa4, a3);
    return 1;
}
