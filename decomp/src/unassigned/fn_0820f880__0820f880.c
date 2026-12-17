/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0820f880 — S605 CM4 image, flash 0x0820F880, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0820f880__0820f880.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbnz r0, .L820f894_0820f880
 *   ldr r1, [pc, #0x10]
 *   mov.w r2, #0x12a
 *   add.w r0, r1, #0x4d
 *   bl ext_082661f8
 *   .L820f894_0820f880:
 *   ldrb r0, [r4, #0xa]
 *   pop {r4, pc}
 *   .word 0x06073410  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082661f8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820f880(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = a0;
    if (r0 == 0) {
        uint32_t r1 = 0x06073410u;
        uint32_t r2 = 0x12au;
        r0 = r1 + 0x4du;
        (void)ext_082661f8(r0, r1, r2, a3);
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0xa);
}
