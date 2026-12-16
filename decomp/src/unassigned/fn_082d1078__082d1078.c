/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082d1078 — S705 CM4 image, flash 0x082D1078, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082d1078__082d1078.c.
 *
 * Original disassembly:
 *   cmp r0, #0xb
 *   push {r4, lr}
 *   mov r4, r0
 *   bls .L82d108a_082d1078
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0x7a
 *   bl ext_0826404c
 *   .L82d108a_082d1078:
 *   ldr r3, [pc, #0xc]
 *   ldrb r0, [r3, r4]
 *   pop {r4, pc}
 *   .word 0x08328d22  @ pool +0x18
 *   .word 0x0832677d  @ pool +0x1c
 *   .word 0x040052da  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826404c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d1078(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    if ((uint32_t)a0 > 0xb) {
        (void)ext_0826404c(0x0832677d, 0x08328d22, 0x7a, a3);
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)0x040052da + r4);
}
