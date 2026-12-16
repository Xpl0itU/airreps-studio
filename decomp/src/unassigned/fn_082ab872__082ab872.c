/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082ab872 — S705 CM4 image, flash 0x082AB872, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082ab872__082ab872.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r1, #2
 *   adds r0, #0xc
 *   bl ext_08301408
 *   cbz r0, .L82ab88a_082ab872
 *   movs r3, #0xc
 *   strh r3, [r0]
 *   movs r2, #0
 *   movs r3, #0xe
 *   strb r3, [r0, #4]
 *   strb r2, [r0, #8]
 *   .L82ab88a_082ab872:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301408(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082ab872(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08301408(a0 + 0xc, 2, a2, a3);
    if (r0 != 0) {
        uint32_t r3 = 0xc;
        *(uint16_t *)(uintptr_t)r0 = (uint16_t)r3;
        uint32_t r2 = 0;
        r3 = 0xe;
        *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 4) = (uint8_t)r3;
        *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 8) = (uint8_t)r2;
    }
    return r0;
}
