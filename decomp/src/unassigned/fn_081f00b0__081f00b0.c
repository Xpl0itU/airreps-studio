/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f00b0 — S605 CM4 image, flash 0x081F00B0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f00b0__081f00b0.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldr r3, [r3]
 *   cbz r3, .L81f00ca_081f00b0
 *   ldrb r1, [r3, #5]
 *   cmp r1, r0
 *   beq .L81f00ca_081f00b0
 *   subs r2, r0, #1
 *   uxtb r2, r2
 *   cmp r2, #0xfd
 *   ite hi
 *   strbhi r0, [r3, #4]
 *   strbls r1, [r3, #4]
 *   strb r0, [r3, #5]
 *   .L81f00ca_081f00b0:
 *   bx lr
 *   .word 0x14230ca0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081f00b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14230ca0;
    if (r3 == 0) {
        return a0;
    }
    uint32_t r1 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 5);
    if (r1 == a0) {
        return a0;
    }
    uint32_t r2 = (a0 - 1) & 0xff;
    if (r2 > 0xfd) {
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 4) = (uint8_t)a0;
    } else {
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 4) = (uint8_t)r1;
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 5) = (uint8_t)a0;
    return a0;
}
