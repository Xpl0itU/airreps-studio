/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081cd37e — S605 CM4 image, flash 0x081CD37E, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081cd37e__081cd37e.c.
 *
 * Original disassembly:
 *   cbz r0, .L81cd398_081cd37e
 *   cmp r0, #3
 *   beq .L81cd392_081cd37e
 *   cmp r0, #1
 *   beq .L81cd396_081cd37e
 *   cmp r0, #7
 *   ite eq
 *   moveq r0, #3
 *   movne r0, #0xff
 *   bx lr
 *   .L81cd392_081cd37e:
 *   movs r0, #1
 *   bx lr
 *   .L81cd396_081cd37e:
 *   movs r0, #2
 *   .L81cd398_081cd37e:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cd37e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0u) {
        goto L81cd398_081cd37e;
    }
    if (a0 == 3u) {
        goto L81cd392_081cd37e;
    }
    if (a0 == 1u) {
        goto L81cd396_081cd37e;
    }
    if (a0 == 7u) {
        return 3;
    }
    return 0xff;
L81cd392_081cd37e:
    return 1;
L81cd396_081cd37e:
    return 2;
L81cd398_081cd37e:
    return a0;
}
