/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * app_fn_08295434 — S865 CM4 image, flash 0x08295434, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08295434__08295434.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082953fc
 *   cbnz r0, .L829544c_08295434
 *   ldr r3, [pc, #0x10]
 *   ldrb r3, [r3, #8]
 *   tst.w r3, #0xbf
 *   ite eq
 *   moveq r0, #1
 *   movne r0, #0
 *   .L829544a_08295434:
 *   pop {r3, pc}
 *   .L829544c_08295434:
 *   movs r0, #0
 *   b .L829544a_08295434
 *   .word 0x1424193c  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082953fc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_08295434(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082953fc(a0, a1, a2, a3);
    uint32_t r3;

    if (r0 != 0) {
        goto L829544c_08295434;
    }
    /* ldr r3, [pc, #0x10] then ldrb r3, [r3, #8] */
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)0x1424193cu + 8);
    if ((r3 & 0xbf) == 0) {
        r0 = 1;
    } else {
        r0 = 0;
    }

L829544a_08295434:
    return r0;

L829544c_08295434:
    r0 = 0;
    goto L829544a_08295434;
}
