/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f8284 — S605 CM4 image, flash 0x081F8284, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f8284__081f8284.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbnz r0, .L81f828e_081f8284
 *   cbz r1, .L81f8292_081f8284
 *   .L81f828a_081f8284:
 *   movs r0, #3
 *   b .L81f829e_081f8284
 *   .L81f828e_081f8284:
 *   cmp r1, #0
 *   beq .L81f828a_081f8284
 *   .L81f8292_081f8284:
 *   bl ext_081f819c
 *   movs r3, #0
 *   cbz r0, .L81f829e_081f8284
 *   strb r3, [r0]
 *   mov r0, r3
 *   .L81f829e_081f8284:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f819c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f8284(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        if (a1 == 0) {
            return 3;
        }
    } else {
        if (a1 != 0) {
            return 3;
        }
    }
    uint32_t r0 = ext_081f819c(a0, a1, a2, a3);
    uint32_t r3 = 0;
    if (r0 == 0) {
        return r0;
    }
    *(uint8_t *)(uintptr_t)r0 = (uint8_t)r3;
    r0 = r3;
    return r0;
}
