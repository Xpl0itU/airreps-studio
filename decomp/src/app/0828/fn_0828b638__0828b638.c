/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0828b638 — S605 CM4 image, flash 0x0828B638, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0828b638__0828b638.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x18]
 *   ldr r0, [pc, #0x18]
 *   movs r2, #0
 *   bl ext_081fcde4
 *   ldr r3, [pc, #0x14]
 *   ldr r0, [pc, #0x18]
 *   ldrb r3, [r3]
 *   cmp r3, #0
 *   it eq
 *   moveq r0, #0
 *   pop {r3, pc}
 *   .word 0x0602ea74  @ pool +0x1c
 *   .word 0x08329abf  @ pool +0x20
 *   .word 0x14208516  @ pool +0x24
 *   .word 0x08329b48  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fcde4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828b638(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    r1 = *(uint32_t *)(uintptr_t)0x0828b654;
    r0 = *(uint32_t *)(uintptr_t)0x0828b658;
    r2 = 0;
    r0 = ext_081fcde4(r0, r1, r2, r3);
    r3 = *(uint32_t *)(uintptr_t)0x0828b65c;
    r0 = *(uint32_t *)(uintptr_t)0x0828b660;
    r3 = *(uint8_t *)(uintptr_t)r3;
    if (r3 == 0) {
        r0 = 0;
    }
    return r0;
}
