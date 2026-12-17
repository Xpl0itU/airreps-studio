/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0833eeae — S605 CM4 image, flash 0x0833EEAE, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0833eeae__0833eeae.c.
 *
 * Original disassembly:
 *   movs r0, #0x20
 *   ldr r3, [r2, #0x20]
 *   ldr r2, [r2, #0x1c]
 *   subs r3, r3, r2
 *   str r3, [r1]
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833eeae(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x20;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0x20);
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0x1c);
    r3 = r3 - r2;
    *(uint32_t *)(uintptr_t)a1 = r3;
    r0 = 0;
    return r0;
}
