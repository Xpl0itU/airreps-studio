/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082aa0ec — S605 CM4 image, flash 0x082AA0EC, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082aa0ec__082aa0ec.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r4, r0
 *   mov r5, r1
 *   adds r0, #0xe
 *   movs r1, #2
 *   bl ext_083050e8
 *   cbz r0, .L82aa108_082aa0ec
 *   mov r3, r0
 *   movs r2, #0xc
 *   strh.w r2, [r3], #0xc
 *   strb r5, [r0, #0xc]
 *   strb r4, [r3, #1]
 *   .L82aa108_082aa0ec:
 *   pop {r3, r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083050e8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082aa0ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r5 = a1;
    uint32_t r0 = a0 + 0xe;
    uint32_t r1 = 2;
    uint32_t r2;
    uint32_t r3;
    r0 = ext_083050e8(r0, r1, a2, a3);
    if (r0 == 0) {
        return r0;
    }
    r3 = r0;
    r2 = 0xc;
    *(uint16_t *)(uintptr_t)r3 = (uint16_t)r2;
    r3 = r3 + 0xc;
    *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0xc) = (uint8_t)r5;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1) = (uint8_t)r4;
    return r0;
}
