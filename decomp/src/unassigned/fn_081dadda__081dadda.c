/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081dadda — S605 CM4 image, flash 0x081DADDA, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081dadda__081dadda.c.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   mov r5, r0
 *   mov r6, r2
 *   movs r4, #3
 *   .L81dade2_081dadda:
 *   mov r1, r6
 *   mov r0, r5
 *   bl ext_081dc76c
 *   cbnz r0, .L81dadf0_081dadda
 *   subs r4, #1
 *   bne .L81dade2_081dadda
 *   .L81dadf0_081dadda:
 *   sxtb r0, r0
 *   pop {r4, r5, r6, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081dc76c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081dadda(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 3;
    uint32_t r0;
    do {
        r0 = ext_081dc76c(a0, a2, a2, a3);
        if (r0 != 0) {
            break;
        }
        r4--;
    } while (r4 != 0);
    return (uint32_t)(int32_t)(int8_t)r0;
}
