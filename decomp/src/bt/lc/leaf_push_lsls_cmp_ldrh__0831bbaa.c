/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_push_lsls_cmp_ldrh__0831bbaa — S865 CM4 image, flash 0x0831BBAA, 14 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0831bbaa__0831bbaa.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r3, r4, r5, r6, r7, lr}
 *   lsls r2, r0, #0x14
 *   cmp r3, #0xfd
 *   ldrh r1, [r0, r4]
 *   movs r2, #0xff
 *   ldrh r0, [r0, r4]
 *   pop {r0, r1, r2, r3, r4, r5, r6, r7, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_push_lsls_cmp_ldrh__0831bbaa(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0; /* r4 on entry, not an argument */
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;

    /* push {r0, r1, r2, r3, r4, r5, r6, r7, lr} keeps the entry registers */
    r2 = a0 << 0x14; /* lsls r2, r0, #0x14 */
    (void)a3; /* cmp r3, #0xfd — flags only, result discarded */
    r1 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + r4);
    r2 = 0xff;
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + r4);

    /* pop {r0, r1, r2, r3, r4, r5, r6, r7, pc} restores r0 and returns */
    (void)r0;
    (void)r1;
    (void)r2;
    return a0;
}
