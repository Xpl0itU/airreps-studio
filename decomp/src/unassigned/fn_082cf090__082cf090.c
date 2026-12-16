/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082cf090 — S705 CM4 image, flash 0x082CF090, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082cf090__082cf090.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [r0, #0xc]
 *   mov r4, r0
 *   cbnz r3, .L82cf0a4_082cf090
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x14]
 *   movw.w r2, #0x38b
 *   bl ext_0826404c
 *   .L82cf0a4_082cf090:
 *   movs r3, #0
 *   ldr r0, [r4, #0xc]
 *   str r3, [r4, #0xc]
 *   pop {r4, pc}
 *   .word 0x0832862c  @ pool +0x1c
 *   .word 0x0832677d  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826404c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cf090(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    uint32_t r0 = a0;
    if (r3 == 0) {
        uint32_t r1 = 0x0832862c;
        r0 = 0x0832677d;
        uint32_t r2 = 0x38b;
        r0 = ext_0826404c(r0, r1, r2, r3);
    }
    r3 = 0;
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0xc);
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0xc) = r3;
    return r0;
}
