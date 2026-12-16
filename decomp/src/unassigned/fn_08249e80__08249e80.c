/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08249e80 — S705 CM4 image, flash 0x08249E80, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08249e80__08249e80.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldrb r0, [r3, #1]
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   bx lr
 *   .word 0x1423aaa0  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08249e80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423aaa0;
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1);

    r0 = r0 - 0;
    if (r0 != 0)
        r0 = 1;
    return r0;
}
