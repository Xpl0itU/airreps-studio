/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082e49a8 — S605 CM4 image, flash 0x082E49A8, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082e49a8__082e49a8.c.
 *
 * Original disassembly:
 *   cmp.w r0, #0x208
 *   push {r3, lr}
 *   mov r3, r0
 *   bls .L82e49c0_082e49a8
 *   movs r0, #2
 *   ldr r1, [pc, #0xc]
 *   movs r2, #1
 *   bl ext_081fde44
 *   movs r0, #0
 *   .L82e49be_082e49a8:
 *   pop {r3, pc}
 *   .L82e49c0_082e49a8:
 *   ldr r0, [pc, #4]
 *   b .L82e49be_082e49a8
 *   .word 0x060d467b  @ pool +0x1c
 *   .word 0x04290368  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fde44(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082e49a8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    if (a0 <= 0x208u) goto L82e49c0_082e49a8;
    r0 = 2;
    r1 = 0x060d467bu;
    r2 = 1;
    (void)ext_081fde44(r0, r1, r2, r3);
    r0 = 0;
L82e49be_082e49a8:
    return r0;
L82e49c0_082e49a8:
    r0 = 0x04290368u;
    goto L82e49be_082e49a8;
}
