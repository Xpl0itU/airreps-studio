/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08243ab4 — S705 CM4 image, flash 0x08243AB4, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08243ab4__08243ab4.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   movs r2, #0
 *   strb r2, [r3, #0xb]
 *   b.w ext_08243a40
 *   .word 0x1423a8c0  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08243a40(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08243ab4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423a8c0u;
    uint32_t r2 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xb) = 0;
    return ext_08243a40(a0, a1, r2, r3);
}
