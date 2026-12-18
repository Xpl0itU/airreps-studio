/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08281a5c — S705 CM4 image, flash 0x08281A5C, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08281a5c__08281a5c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08271534
 *   cbz r0, .L8281a72_08281a5c
 *   ldr r3, [r0, #0x30]
 *   cbnz r3, .L8281a74_08281a5c
 *   ldr r3, [r0, #0x34]
 *   ldr r0, [pc, #0xc]
 *   cmp r3, #0
 *   it eq
 *   moveq r0, #0
 *   .L8281a72_08281a5c:
 *   pop {r3, pc}
 *   .L8281a74_08281a5c:
 *   ldr r0, [pc, #0]
 *   b .L8281a72_08281a5c
 *   .word 0x03fffffa  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08271534(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08281a5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08271534(a0, a1, a2, a3);
    if (r0 == 0) {
        goto L8281a72_08281a5c;
    }
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x30);
    if (r3 != 0) {
        goto L8281a74_08281a5c;
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x34);
    r0 = 0x03fffffa;
    if (r3 == 0) {
        r0 = 0;
    }
    goto L8281a72_08281a5c;
L8281a74_08281a5c:
    r0 = 0x03fffffa;
L8281a72_08281a5c:
    return r0;
}
