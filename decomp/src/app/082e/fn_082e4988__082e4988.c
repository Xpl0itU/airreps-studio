/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082e4988 — S605 CM4 image, flash 0x082E4988, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082e4988__082e4988.c.
 *
 * Original disassembly:
 *   cmp r0, #2
 *   push {r3, lr}
 *   beq .L82e499c_082e4988
 *   cmp r0, #1
 *   bls .L82e49a0_082e4988
 *   ldr r1, [pc, #0x10]
 *   movs r2, #0
 *   movs r0, #2
 *   bl ext_081fde44
 *   .L82e499c_082e4988:
 *   movs r0, #0
 *   .L82e499e_082e4988:
 *   pop {r3, pc}
 *   .L82e49a0_082e4988:
 *   movs r0, #0x2c
 *   b .L82e499e_082e4988
 *   .word 0x06056886  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fde44(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082e4988(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    if (a0 == 2) goto L82e499c_082e4988;
    if (a0 <= 1) goto L82e49a0_082e4988;
    r0 = 2;
    r1 = 0x06056886u;
    r2 = 0;
    (void)ext_081fde44(r0, r1, r2, a3);
L82e499c_082e4988:
    r0 = 0;
L82e499e_082e4988:
    return r0;
L82e49a0_082e4988:
    r0 = 0x2c;
    goto L82e499e_082e4988;
}
