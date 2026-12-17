/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082395f8 — S605 CM4 image, flash 0x082395F8, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082395f8__082395f8.c.
 *
 * Original disassembly:
 *   ldrb r3, [r1]
 *   cmp r3, #1
 *   bne .L8239602_082395f8
 *   b.w ext_08239300
 *   .L8239602_082395f8:
 *   b.w ext_08239450
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08239300(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08239450(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082395f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)(uintptr_t)a1;
    if (r3 == 1)
        return ext_08239300(a0, a1, a2, a3);
    return ext_08239450(a0, a1, a2, a3);
}
