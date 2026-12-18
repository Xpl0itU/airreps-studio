/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08285448 — S705 CM4 image, flash 0x08285448, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08285448__08285448.c.
 *
 * Original disassembly:
 *   ldrh r0, [r1, #2]
 *   cbnz r0, .L8285452_08285448
 *   ldrb r3, [r1]
 *   strb r3, [r2]
 *   bx lr
 *   .L8285452_08285448:
 *   ldr r0, [pc, #4]
 *   bx lr
 *   .word 0x03fffff1  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08285448(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 2);
    if (r0 != 0) {
        return 0x03fffff1U;
    }
    *(uint8_t *)(uintptr_t)a2 = *(uint8_t *)(uintptr_t)a1;
    return 0;
}
