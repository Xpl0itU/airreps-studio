/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0821ec5c — S605 CM4 image, flash 0x0821EC5C, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0821ec5c__0821ec5c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_0821ebf4
 *   cbz r0, .L821ec76_0821ec5c
 *   ldr r4, [r0]
 *   .L821ec66_0821ec5c:
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   mov r3, r4
 *   movs r2, #1
 *   bl ext_08305298
 *   mov r0, r4
 *   pop {r4, pc}
 *   .L821ec76_0821ec5c:
 *   mov r4, r0
 *   b .L821ec66_0821ec5c
 *   .word 0x06081d0d  @ pool +0x20
 *   .word 0x083353c8  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821ebf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821ec5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4;
    uint32_t r0 = ext_0821ebf4(a0, a1, a2, a3);
    if (r0 == 0) {
        r4 = r0;
    } else {
        r4 = *(uint32_t *)(uintptr_t)r0;
    }
    (void)ext_08305298(0x083353c8u, 0x06081d0du, 1u, r4);
    return r4;
}
