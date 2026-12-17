/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0829998a — S605 CM4 image, flash 0x0829998A, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0829998a__0829998a.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r5, r0
 *   mov r4, r1
 *   add.w r0, r2, #0xc
 *   movs r1, #2
 *   bl ext_083050e8
 *   cbz r0, .L82999a4_0829998a
 *   movs r3, #0xc
 *   strh r3, [r0]
 *   strb r5, [r0, #0xa]
 *   strb r4, [r0, #0xb]
 *   .L82999a4_0829998a:
 *   pop {r3, r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083050e8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0829998a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = a0;
    uint32_t r4 = a1;
    uint32_t r0 = ext_083050e8(a2 + 0xcu, 2, a2, a3);
    if (r0 != 0) {
        uint32_t r3 = 0xcu;
        *(uint16_t *)(uintptr_t)r0 = (uint16_t)r3;
        *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0xa) = (uint8_t)r5;
        *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0xb) = (uint8_t)r4;
    }
    return r0;
}
