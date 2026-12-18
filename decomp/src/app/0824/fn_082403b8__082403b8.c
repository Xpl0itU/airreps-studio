/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082403b8 — S605 CM4 image, flash 0x082403B8, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082403b8__082403b8.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldr r0, [pc, #0x18]
 *   ldrb r1, [r4]
 *   bl ext_081e47d4
 *   ldrb r3, [r4]
 *   cbnz r3, .L82403d2_082403b8
 *   movs r0, #0x19
 *   bl ext_08305ab8
 *   movs r3, #1
 *   strb r3, [r4]
 *   .L82403d2_082403b8:
 *   pop {r4, pc}
 *   .word 0x1423a341  @ pool +0x1c
 *   .word 0x060a1146  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e47d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305ab8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082403b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x1423a341;
    uint32_t r0 = 0x060a1146;
    uint32_t r1 = *(uint8_t *)(uintptr_t)r4;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    r0 = ext_081e47d4(r0, r1, r2, r3);
    r3 = *(uint8_t *)(uintptr_t)r4;
    if (r3 != 0) {
        goto L82403d2_082403b8;
    }
    r0 = 0x19;
    r0 = ext_08305ab8(r0, r1, r2, r3);
    r3 = 1;
    *(uint8_t *)(uintptr_t)r4 = (uint8_t)r3;
L82403d2_082403b8:
    return r0;
}
