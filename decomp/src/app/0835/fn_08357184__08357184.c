/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08357184 — S605 CM4 image, flash 0x08357184, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08357184__08357184.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_083570f0
 *   ldr r2, [pc, #0x10]
 *   movs r3, #0xff
 *   str r3, [r2, #0x1c]
 *   movs r3, #0
 *   str r3, [r2, #0x14]
 *   ldr r2, [pc, #8]
 *   str r3, [r2]
 *   str r3, [r2, #4]
 *   pop {r3, pc}
 *   .word 0x0402445c  @ pool +0x18
 *   .word 0xb0010700  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083570f0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08357184(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_083570f0(a0, a1, a2, a3);
    uint32_t r2 = 0x0402445cu;
    uint32_t r3 = 0xff;

    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x1c) = r3;
    r3 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x14) = r3;
    r2 = 0xb0010700u;
    *(uint32_t *)(uintptr_t)r2 = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = r3;
    return r0;
}
