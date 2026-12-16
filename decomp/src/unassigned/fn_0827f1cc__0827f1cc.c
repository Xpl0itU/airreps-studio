/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0827f1cc — S705 CM4 image, flash 0x0827F1CC, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch-quarantine/fn_0827f1cc__0827f1cc.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_0827f1b4
 *   cbz r0, .L827f1de_0827f1cc
 *   ldrh r0, [r4, #0xe]
 *   clz.w r0, r0
 *   lsrs r0, r0, #5
 *   .L827f1de_0827f1cc:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827f1b4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827f1cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_0827f1b4(a0, a1, a2, a3);
    if (r0 == 0) {
        return 0;
    }
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r4 + 0xe);
    r0 = (r0 == 0) ? 32u : (uint32_t)__builtin_clz(r0);
    r0 = r0 >> 5;
    return r0;
}
