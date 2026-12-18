/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082d31d8 — S605 CM4 image, flash 0x082D31D8, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082d31d8__082d31d8.c.
 *
 * Original disassembly:
 *   cmp r0, #0xb
 *   push {r4, lr}
 *   mov r4, r0
 *   bls .L82d31ea_082d31d8
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0x7a
 *   bl ext_082661ac
 *   .L82d31ea_082d31d8:
 *   ldr r3, [pc, #0xc]
 *   ldrb r0, [r3, r4]
 *   pop {r4, pc}
 *   .word 0x0832cc3e  @ pool +0x18
 *   .word 0x0832a699  @ pool +0x1c
 *   .word 0x040052da  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082661ac(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d31d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = a0;
    if (a0 <= 0xbu) goto L82d31ea_082d31d8;
    r1 = 0x0832cc3eu;
    r0 = 0x0832a699u;
    r2 = 0x7a;
    (void)ext_082661ac(r0, r1, r2, r3);
L82d31ea_082d31d8:
    r3 = 0x040052dau;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + r4);
    return r0;
}
