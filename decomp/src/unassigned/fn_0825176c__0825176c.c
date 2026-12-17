/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825176c — S605 CM4 image, flash 0x0825176C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825176c__0825176c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x18]
 *   ldrb r2, [r3]
 *   cmp r2, r0
 *   beq .L8251782_0825176c
 *   strb r0, [r3]
 *   ldr r3, [pc, #0x10]
 *   ldrb r3, [r3, #4]
 *   cbz r3, .L8251782_0825176c
 *   bl ext_08251670
 *   .L8251782_0825176c:
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x1423ab28  @ pool +0x1c
 *   .word 0x1423ab20  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08251670(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825176c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1, r2, r3;
    r0 = a0; r1 = a1; r2 = a2; r3 = 0x1423ab28;
    r2 = *(uint8_t *)(uintptr_t)r3;
    if (r2 == r0) {
        goto L8251782_0825176c;
    }
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r0;
    r3 = 0x1423ab20;
    r3 = *(uint8_t *)(uintptr_t)(r3 + 4);
    if (r3 == 0) {
        goto L8251782_0825176c;
    }
    (void)ext_08251670(r0, r1, r2, r3);
L8251782_0825176c:
    return 0;
}
