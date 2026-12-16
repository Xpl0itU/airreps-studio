/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082916ac — S705 CM4 image, flash 0x082916AC, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082916ac__082916ac.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08291674
 *   cbnz r0, .L82916c4_082916ac
 *   ldr r3, [pc, #0x10]
 *   ldrb r3, [r3, #8]
 *   tst.w r3, #0xbf
 *   ite eq
 *   moveq r0, #1
 *   movne r0, #0
 *   .L82916c2_082916ac:
 *   pop {r3, pc}
 *   .L82916c4_082916ac:
 *   movs r0, #0
 *   b .L82916c2_082916ac
 *   .word 0x14241458  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08291674(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082916ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08291674(a0, a1, a2, a3);
    uint32_t r3;
    if (r0 != 0) {
        return 0;
    }
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)0x14241458 + 8);
    if ((r3 & 0xbf) == 0) {
        r0 = 1;
    } else {
        r0 = 0;
    }
    return r0;
}
