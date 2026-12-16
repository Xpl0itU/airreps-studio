/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08258720 — S705 CM4 image, flash 0x08258720, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08258720__08258720.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x18]
 *   ldr r4, [r3]
 *   cbz r4, .L825872e_08258720
 *   ldrb.w r0, [r4, #0x31]
 *   .L825872c_08258720:
 *   pop {r4, pc}
 *   .L825872e_08258720:
 *   ldr r0, [pc, #0x10]
 *   ldr r1, [pc, #0x10]
 *   mov r2, r4
 *   bl ext_08302348
 *   mov r0, r4
 *   b .L825872c_08258720
 *   .word 0x1423ade0  @ pool +0x1c
 *   .word 0x08330db0  @ pool +0x20
 *   .word 0x060b77fd  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08258720(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4;
    r3 = 0x1423ade0u;
    r4 = *(uint32_t *)(uintptr_t)0x1423ade0;
    if (r4 == 0) goto L825872e_08258720;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x31);
    return r0;
L825872e_08258720:
    r0 = 0x08330db0u;
    r1 = 0x060b77fdu;
    r2 = r4;
    r0 = ext_08302348(r0, r1, r2, r3);
    r0 = r4;
    return r0;
}
