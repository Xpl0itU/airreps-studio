/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0821a7b0 — S705 CM4 image, flash 0x0821A7B0, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0821a7b0__0821a7b0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r3, r0
 *   mov r4, r0
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #1
 *   bl ext_08302348
 *   cmp r4, #0
 *   ldr r0, [pc, #0x10]
 *   it eq
 *   moveq r0, #0
 *   pop {r4, pc}
 *   .word 0x0607dbf2  @ pool +0x1c
 *   .word 0x0833122c  @ pool +0x20
 *   .word 0x03fffff1  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821a7b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r3 = a0;
    uint32_t r1 = 0x0607dbf2;
    uint32_t r0 = 0x0833122c;
    (void)ext_08302348(r0, r1, 1, r3);
    r0 = 0x03fffff1;
    if (r4 == 0) {
        r0 = 0;
    }
    return r0;
}
