/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081cbec0 — S605 CM4 image, flash 0x081CBEC0, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081cbec0__081cbec0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x1c]
 *   add.w r3, r1, r1, lsl #1
 *   add r3, r4
 *   mov r1, r2
 *   ldrb r0, [r3, r0]
 *   bl ext_081ccde0
 *   cmp r0, #0
 *   ite ne
 *   mvnne.w r0, #3
 *   moveq r0, #0
 *   pop {r4, pc}
 *   .word 0x083081b8  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ccde0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081cbec0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x083081b8u;
    uint32_t r3 = a1 + (a1 << 1);
    r3 = r3 + r4;
    uint32_t r1 = a2;
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + a0);
    r0 = ext_081ccde0(r0, r1, a2, a3);
    if (r0 != 0)
        return ~3u;
    return 0;
}
