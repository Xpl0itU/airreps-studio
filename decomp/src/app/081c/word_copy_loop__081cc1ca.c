/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 44 seeded input cases (84 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * word_copy_loop__081cc1ca — S865 CM4 image, flash 0x081CC1CA, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081cc1ca__081cc1ca.c.
 *
 * Original disassembly:
 *   .L81cc1ca_081cc1ca:
 *   ldr r3, [r0, #0x28]
 *   lsls r3, r3, #0x1a
 *   bpl .L81cc1ca_081cc1ca
 *   str r1, [r0, #4]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t word_copy_loop__081cc1ca(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;

L81cc1ca_081cc1ca:
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x28);
    r3 = r3 << 0x1a;
    if ((int32_t)r3 >= 0) {
        goto L81cc1ca_081cc1ca;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = a1;
    return a0;
}
