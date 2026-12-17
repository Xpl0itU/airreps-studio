/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 59 seeded input cases (69 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081e957c — S605 CM4 image, flash 0x081E957C, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e957c__081e957c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x10]
 *   ldrb r2, [r3]
 *   cbz r2, .L81e958a_081e957c
 *   ldr r3, [r3, #4]
 *   cbz r3, .L81e958a_081e957c
 *   blx r3
 *   .L81e958a_081e957c:
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x1423031c  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e957c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    r3 = 0x1423031cu;
    r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3);
    if (r2 != 0) {
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
        if (r3 != 0) {
            r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
        }
    }
    r0 = 0;
    return r0;
}
