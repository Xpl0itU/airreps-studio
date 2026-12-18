/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * scan_loop__082d3df0 — S865 CM4 image, flash 0x082D3DF0, 30 bytes.
 * Module: bt/dm2l/dm2l_core [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082d3df0__082d3df0.c.
 *
 * Original disassembly:
 *   ldr.w r0, [r0, #0x2ac]
 *   cbz r0, .L82d3e0c_082d3df0
 *   ldrb.w r3, [r0, #0x31]
 *   cmp r3, #1
 *   bne .L82d3e0a_082d3df0
 *   ldrb r3, [r0]
 *   cmp r3, #3
 *   ite eq
 *   ldrbeq r0, [r0, #0xe]
 *   ldrbne r0, [r0, #0xd]
 *   bx lr
 *   .L82d3e0a_082d3df0:
 *   movs r0, #0
 *   .L82d3e0c_082d3df0:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__082d3df0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x2ac);
    uint32_t r3;

    if (r0 == 0) {
        goto L82d3e0c_082d3df0;
    }
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x31);
    if (r3 != 1) {
        goto L82d3e0a_082d3df0;
    }
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0);
    if (r3 == 3) {
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0xe);
    } else {
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0xd);
    }
    return r0;

L82d3e0a_082d3df0:
    r0 = 0;

L82d3e0c_082d3df0:
    return r0;
}
