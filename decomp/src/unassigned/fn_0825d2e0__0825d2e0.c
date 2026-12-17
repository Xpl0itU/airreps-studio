/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825d2e0 — S605 CM4 image, flash 0x0825D2E0, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825d2e0__0825d2e0.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r3, [r3]
 *   cbz r3, .L825d2ec_0825d2e0
 *   strb.w r0, [r3, #0x27]
 *   bx lr
 *   .L825d2ec_0825d2e0:
 *   mov r3, r0
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #1
 *   b.w ext_08305298
 *   .word 0x1423aea4  @ pool +0x18
 *   .word 0x060bbb25  @ pool +0x1c
 *   .word 0x08334f30  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825d2e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423aea4;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3);
    if (r3 != 0) {
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x27) = (uint8_t)a0;
        return a0;
    }
    r3 = a0;
    uint32_t r1 = 0x060bbb25;
    uint32_t r0 = 0x08334f30;
    uint32_t r2 = 1;
    return ext_08305298(r0, r1, r2, r3);
}
