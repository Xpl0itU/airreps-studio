/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * scan_loop__082aeac8 — S865 CM4 image, flash 0x082AEAC8, 26 bytes.
 * Module: bt/dm2l/hci_vcmd_vevt [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082aeac8__082aeac8.c.
 *
 * Original disassembly:
 *   ldrsb.w r2, [r0]
 *   ldrsb.w r3, [r1]
 *   cmp r2, r3
 *   bgt .L82aeade_082aeac8
 *   ite lt
 *   movlt.w r0, #-1
 *   movge r0, #0
 *   bx lr
 *   .L82aeade_082aeac8:
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__082aeac8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    int32_t r2 = (int32_t)*(int8_t *)((uint8_t *)(uintptr_t)a0 + 0);
    int32_t r3 = (int32_t)*(int8_t *)((uint8_t *)(uintptr_t)a1 + 0);

    if (r2 > r3) {
        goto L82aeade_082aeac8;
    }
    if (r2 < r3) {
        return 0xffffffffu;
    }
    return 0;

L82aeade_082aeac8:
    return 1;
}
