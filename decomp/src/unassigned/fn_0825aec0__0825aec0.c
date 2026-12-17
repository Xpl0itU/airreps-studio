/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825aec0 — S605 CM4 image, flash 0x0825AEC0, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825aec0__0825aec0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x14]
 *   ldr r2, [r3]
 *   cbz r2, .L825aecc_0825aec0
 *   ldrb r0, [r2, #1]
 *   .L825aeca_0825aec0:
 *   pop {r3, pc}
 *   .L825aecc_0825aec0:
 *   ldr r0, [pc, #0xc]
 *   ldr r1, [pc, #0x10]
 *   bl ext_08305298
 *   movs r0, #2
 *   b .L825aeca_0825aec0
 *   .word 0x1423ae04  @ pool +0x18
 *   .word 0x08334f30  @ pool +0x1c
 *   .word 0x060b9c02  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825aec0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1, r2, r3;
    r3 = 0x1423ae04u;
    r2 = *(uint32_t *)(uintptr_t)r3;
    if (r2 != 0) {
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 1);
        return r0;
    }
    r0 = 0x08334f30u;
    r1 = 0x060b9c02u;
    (void)ext_08305298(r0, r1, r2, r3);
    return 2;
}
