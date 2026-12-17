/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08242370 — S605 CM4 image, flash 0x08242370, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08242370__08242370.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   strb r0, [r3, #4]
 *   cbz r0, .L824237a_08242370
 *   b.w ext_08242330
 *   .L824237a_08242370:
 *   b.w ext_082422f0
 *   .word 0x1423a770  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082422f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08242330(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08242370(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423a770;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 4) = (uint8_t)a0;
    if (a0 != 0) {
        return ext_08242330(a0, a1, a2, a3);
    }
    return ext_082422f0(a0, a1, a2, a3);
}
