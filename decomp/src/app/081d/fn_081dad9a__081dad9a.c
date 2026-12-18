/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081dad9a — S705 CM4 image, flash 0x081DAD9A, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081dad9a__081dad9a.c.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   mov r5, r0
 *   mov r6, r2
 *   movs r4, #3
 *   .L81dada2_081dad9a:
 *   mov r1, r6
 *   mov r0, r5
 *   bl ext_081dc72c
 *   cbnz r0, .L81dadb0_081dad9a
 *   subs r4, #1
 *   bne .L81dada2_081dad9a
 *   .L81dadb0_081dad9a:
 *   sxtb r0, r0
 *   pop {r4, r5, r6, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081dc72c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081dad9a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = a0;
    uint32_t r6 = a2;
    uint32_t r4 = 3;
    uint32_t r0;
    do {
        r0 = ext_081dc72c(r5, r6, a2, a3);
        if (r0 != 0) {
            break;
        }
        r4 = r4 - 1;
    } while (r4 != 0);
    return (uint32_t)(int32_t)(int8_t)r0;
}
