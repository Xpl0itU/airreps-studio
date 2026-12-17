/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08207704 — S605 CM4 image, flash 0x08207704, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08207704__08207704.c.
 *
 * Original disassembly:
 *   cmp r0, #1
 *   push {r3, lr}
 *   bls .L8207718_08207704
 *   ldr r0, [pc, #0x14]
 *   ldr r1, [pc, #0x14]
 *   movs r2, #0
 *   bl ext_08305298
 *   ldr r0, [pc, #0x10]
 *   .L8207716_08207704:
 *   pop {r3, pc}
 *   .L8207718_08207704:
 *   ldr r3, [pc, #0x10]
 *   strb r0, [r3]
 *   movs r0, #0
 *   b .L8207716_08207704
 *   .word 0x08334c04  @ pool +0x1c
 *   .word 0x0606885c  @ pool +0x20
 *   .word 0x03fffff1  @ pool +0x24
 *   .word 0x142328e0  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08207704(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;

    if (r0 <= 1u) {
        r3 = 0x142328e0;
        *(uint8_t *)(uintptr_t)r3 = (uint8_t)r0;
        r0 = 0;
        return r0;
    }
    r0 = 0x08334c04;
    r1 = 0x0606885c;
    r2 = 0;
    (void)ext_08305298(r0, r1, r2, r3);
    r0 = 0x03fffff1;
    return r0;
}
