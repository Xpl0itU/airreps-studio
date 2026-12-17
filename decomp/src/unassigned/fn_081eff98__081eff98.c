/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081eff98 — S605 CM4 image, flash 0x081EFF98, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081eff98__081eff98.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldr r0, [r4]
 *   cbz r0, .L81effac_081eff98
 *   ldrb r0, [r0, #8]
 *   bl ext_081f582c
 *   ldr r3, [r4]
 *   cbz r0, .L81effae_081eff98
 *   ldrb r0, [r3, #8]
 *   .L81effac_081eff98:
 *   pop {r4, pc}
 *   .L81effae_081eff98:
 *   strb r0, [r3, #8]
 *   b .L81effac_081eff98
 *   .word 0x14230ca0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f582c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081eff98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)(uintptr_t)0x14230ca0;
    if (r0 == 0) {
        return r0;
    }
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 8);
    r0 = ext_081f582c(r0, a1, a2, a3);
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14230ca0;
    if (r0 != 0) {
        return *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 8);
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 8) = (uint8_t)r0;
    return r0;
}
