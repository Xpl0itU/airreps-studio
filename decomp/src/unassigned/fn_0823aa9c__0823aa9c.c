/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0823aa9c — S605 CM4 image, flash 0x0823AA9C, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0823aa9c__0823aa9c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x18]
 *   ldr r0, [r3]
 *   cbz r0, .L823aab2_0823aa9c
 *   movs r3, #0
 *   mov r2, r3
 *   mov r1, r3
 *   bl ext_083053e8
 *   movs r0, #0
 *   .L823aab0_0823aa9c:
 *   pop {r3, pc}
 *   .L823aab2_0823aa9c:
 *   mov.w r0, #-1
 *   b .L823aab0_0823aa9c
 *   .word 0x142360c0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083053e8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823aa9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3 = 0x142360c0;

    r0 = *(uint32_t *)(uintptr_t)r3;
    if (r0 == 0) {
        goto L823aab2_0823aa9c;
    }
    r3 = 0;
    r2 = r3;
    r1 = r3;
    (void)ext_083053e8(r0, r1, r2, r3);
    return 0;
L823aab0_0823aa9c:
    return r0;
L823aab2_0823aa9c:
    r0 = 0xffffffffu;
    goto L823aab0_0823aa9c;
}
