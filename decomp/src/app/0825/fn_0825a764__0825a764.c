/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825a764 — S605 CM4 image, flash 0x0825A764, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825a764__0825a764.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x18]
 *   ldr r4, [r3]
 *   cbz r4, .L825a772_0825a764
 *   ldrb.w r0, [r4, #0x31]
 *   .L825a770_0825a764:
 *   pop {r4, pc}
 *   .L825a772_0825a764:
 *   ldr r0, [pc, #0x10]
 *   ldr r1, [pc, #0x10]
 *   mov r2, r4
 *   bl ext_08305298
 *   mov r0, r4
 *   b .L825a770_0825a764
 *   .word 0x1423adb4  @ pool +0x1c
 *   .word 0x08334f30  @ pool +0x20
 *   .word 0x060b984b  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825a764(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1, r2, r3, r4;
    r3 = 0x1423adb4u;
    r4 = *(uint32_t *)(uintptr_t)r3;
    if (r4 != 0) {
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x31);
        return r0;
    }
    r0 = 0x08334f30u;
    r1 = 0x060b984bu;
    r2 = r4;
    (void)ext_08305298(r0, r1, r2, r3);
    return r4;
}
