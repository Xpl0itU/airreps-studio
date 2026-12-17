/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0835aa24 — S605 CM4 image, flash 0x0835AA24, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835aa24__0835aa24.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldrb r3, [r0, #8]
 *   tst.w r3, #0xfd
 *   ite eq
 *   moveq r3, #2
 *   movne r3, #1
 *   mov r1, r0
 *   strb r3, [r0, #0xc]
 *   ldr r0, [pc, #8]
 *   bl ext_08342ebc
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x14245968  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342ebc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835aa24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 8);
    uint32_t r1;
    uint32_t r0;
    if ((r3 & 0xfd) == 0) {
        r3 = 2;
    } else {
        r3 = 1;
    }
    r1 = a0;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = (uint8_t)r3;
    r0 = 0x14245968;
    (void)ext_08342ebc(r0, r1, a2, a3);
    return 0;
}
