/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08222188 — S705 CM4 image, flash 0x08222188, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08222188__08222188.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08222cc4
 *   cbz r0, .L8222192_08222188
 *   ldr r0, [r0, #0xc]
 *   .L8222192_08222188:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08222cc4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08222188(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08222cc4(a0, a1, a2, a3);
    if (r0 == 0) {
        goto L8222192_08222188;
    }
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0xc);
L8222192_08222188:
    return r0;
}
