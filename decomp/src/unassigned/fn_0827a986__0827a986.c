/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0827a986 — S605 CM4 image, flash 0x0827A986, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0827a986__0827a986.c.
 *
 * Original disassembly:
 *   adds r0, #4
 *   .L827a988_0827a986:
 *   ldr r0, [r0]
 *   cbz r0, .L827a992_0827a986
 *   ldrh r3, [r0, #0x16]
 *   cmp r3, r1
 *   bne .L827a988_0827a986
 *   .L827a992_0827a986:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827a986(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 + 4;
L827a988_0827a986:
    r0 = *(uint32_t *)(uintptr_t)r0;
    if (r0 == 0) {
        goto L827a992_0827a986;
    }
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0x16);
    if (r3 != a1) {
        goto L827a988_0827a986;
    }
L827a992_0827a986:
    return r0;
}
