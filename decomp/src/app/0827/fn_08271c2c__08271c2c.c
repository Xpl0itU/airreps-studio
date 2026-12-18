/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08271c2c — S605 CM4 image, flash 0x08271C2C, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08271c2c__08271c2c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r1
 *   movs r1, #0
 *   bl ext_0827fd5c
 *   cbz r0, .L8271c3e_08271c2c
 *   str r4, [r0, #8]
 *   movs r0, #0
 *   .L8271c3c_08271c2c:
 *   pop {r4, pc}
 *   .L8271c3e_08271c2c:
 *   ldr r0, [pc, #4]
 *   b .L8271c3c_08271c2c
 *   .word 0x03fffff1  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827fd5c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08271c2c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r0 = ext_0827fd5c(a0, 0, a2, a3);
    if (r0 != 0) {
        *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 8) = r4;
        return 0;
    }
    return 0x03fffff1u;
}
