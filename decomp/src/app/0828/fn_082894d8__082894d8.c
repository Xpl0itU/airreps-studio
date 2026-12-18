/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082894d8 — S705 CM4 image, flash 0x082894D8, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082894d8__082894d8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x18]
 *   ldr r0, [pc, #0x18]
 *   movs r2, #0
 *   bl ext_081fc2c4
 *   ldr r3, [pc, #0x14]
 *   ldr r0, [pc, #0x18]
 *   ldrb r3, [r3]
 *   cmp r3, #0
 *   it eq
 *   moveq r0, #0
 *   pop {r3, pc}
 *   .word 0x0602e291  @ pool +0x1c
 *   .word 0x08325ba3  @ pool +0x20
 *   .word 0x14208b16  @ pool +0x24
 *   .word 0x08325c2c  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2c4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082894d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x0602e291;
    uint32_t r0 = 0x08325ba3;
    uint32_t r2 = 0;
    (void)ext_081fc2c4(r0, r1, r2, a3);
    uint32_t r3 = *(uint8_t *)(uintptr_t)0x14208b16;
    r0 = 0x08325c2c;
    if (r3 == 0)
        r0 = 0;
    return r0;
}
