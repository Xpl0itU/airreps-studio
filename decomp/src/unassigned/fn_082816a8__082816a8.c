/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082816a8 — S605 CM4 image, flash 0x082816A8, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082816a8__082816a8.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x14]
 *   ldr r3, [r4]
 *   cbnz r3, .L82816b6_082816a8
 *   bl ext_081fd120
 *   str r0, [r4]
 *   .L82816b6_082816a8:
 *   ldr r0, [r4]
 *   pop.w {r4, lr}
 *   b.w ext_081fd126
 *   .word 0x142413bc  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd120(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd126(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082816a8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x142413bc;
    uint32_t r3 = *(uint32_t *)(uintptr_t)r4;
    uint32_t r0 = a0;
    if (r3 == 0) {
        r0 = ext_081fd120(a0, a1, a2, r3);
        *(uint32_t *)(uintptr_t)r4 = r0;
    }
    r0 = *(uint32_t *)(uintptr_t)r4;
    return ext_081fd126(r0, a1, a2, r3);
}
