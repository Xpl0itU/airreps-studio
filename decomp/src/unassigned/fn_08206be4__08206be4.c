/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08206be4 — S705 CM4 image, flash 0x08206BE4, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08206be4__08206be4.c.
 *
 * Original disassembly:
 *   cmp r0, #1
 *   push {r3, lr}
 *   bls .L8206bf8_08206be4
 *   ldr r0, [pc, #0x14]
 *   ldr r1, [pc, #0x14]
 *   movs r2, #0
 *   bl ext_08302348
 *   ldr r0, [pc, #0x10]
 *   .L8206bf6_08206be4:
 *   pop {r3, pc}
 *   .L8206bf8_08206be4:
 *   ldr r3, [pc, #0x10]
 *   strb r0, [r3]
 *   movs r0, #0
 *   b .L8206bf6_08206be4
 *   .word 0x08330a84  @ pool +0x1c
 *   .word 0x06068079  @ pool +0x20
 *   .word 0x03fffff1  @ pool +0x24
 *   .word 0x1423295c  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08206be4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    if (a0 <= 1) {
        *(uint8_t *)(uintptr_t)0x1423295c = (uint8_t)a0;
        r0 = 0;
    } else {
        (void)ext_08302348(0x08330a84, 0x06068079, 0, a3);
        r0 = 0x03fffff1;
    }
    return r0;
}
