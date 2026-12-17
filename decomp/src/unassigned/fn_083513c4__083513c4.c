/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_083513c4 — S605 CM4 image, flash 0x083513C4, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_083513c4__083513c4.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldrb.w r3, [r4, #0x20]
 *   cbnz r3, .L83513d4_083513c4
 *   movs r0, #3
 *   bl ext_083425ac
 *   .L83513d4_083513c4:
 *   movs r3, #0xff
 *   str r3, [r4, #0x1c]
 *   movs r3, #0
 *   str r3, [r4, #0x14]
 *   pop {r4, pc}
 *   .word 0x0402445c  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083425ac(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_083513c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x0402445cu;
    uint32_t r0 = a0;

    if (*(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x20) != 0) {
        goto L83513d4_083513c4;
    }
    r0 = 3;
    r0 = ext_083425ac(r0, a1, a2, a3);
L83513d4_083513c4:;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x1c) = 0xff;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x14) = 0;
    return r0;
}
