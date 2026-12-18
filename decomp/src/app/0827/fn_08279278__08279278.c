/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08279278 — S705 CM4 image, flash 0x08279278, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08279278__08279278.c.
 *
 * Original disassembly:
 *   mov r1, r0
 *   ubfx.w r0, r0, #0, #0x17
 *   ldr r3, [pc, #0xc]
 *   ldrh.w r2, [r1, #0x42]
 *   orr.w r0, r0, #0x5c800000
 *   b.w ext_0827ef2c
 *   .word 0x082791cd  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827ef2c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08279278(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t r0 = a0 & 0x7fffff;
    uint32_t r2 = *(uint16_t *)((uint8_t *)(uintptr_t)r1 + 0x42);
    r0 |= 0x5c800000;
    return ext_0827ef2c(r0, r1, r2, 0x082791cd);
}
