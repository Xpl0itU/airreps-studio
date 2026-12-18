/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0821e2b8 — S705 CM4 image, flash 0x0821E2B8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0821e2b8__0821e2b8.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_0821e244
 *   cbz r0, .L821e2d2_0821e2b8
 *   ldrb r4, [r0, #5]
 *   .L821e2c2_0821e2b8:
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   mov r3, r4
 *   movs r2, #1
 *   bl ext_08302348
 *   mov r0, r4
 *   pop {r4, pc}
 *   .L821e2d2_0821e2b8:
 *   mov r4, r0
 *   b .L821e2c2_0821e2b8
 *   .word 0x060817cc  @ pool +0x20
 *   .word 0x0833122c  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821e244(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821e2b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0821e244(a0, a1, a2, a3);
    uint32_t r4;
    if (r0 != 0) {
        r4 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 5);
    } else {
        r4 = r0;
    }
    uint32_t r1 = 0x060817cc;
    r0 = 0x0833122c;
    uint32_t r3 = r4;
    uint32_t r2 = 1;
    (void)ext_08302348(r0, r1, r2, r3);
    return r4;
}
