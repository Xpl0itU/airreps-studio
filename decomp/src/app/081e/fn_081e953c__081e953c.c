/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 60 seeded input cases (68 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081e953c — S705 CM4 image, flash 0x081E953C, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081e953c__081e953c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x10]
 *   ldrb r2, [r3]
 *   cbz r2, .L81e954a_081e953c
 *   ldr r3, [r3, #4]
 *   cbz r3, .L81e954a_081e953c
 *   blx r3
 *   .L81e954a_081e953c:
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x14230854  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e953c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t *r3 = (uint8_t *)(uintptr_t)0x14230854;
    uint32_t r2 = *(uint8_t *)r3;
    if (r2 != 0) {
        uint32_t target = *(uint32_t *)(r3 + 4);
        if (target != 0) {
            ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)target)(a0, a1, r2, target);
        }
    }
    return 0;
}
