/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_ldr_cbz_str_movs__0823818a — S865 CM4 image, flash 0x0823818A, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0823818a__0823818a.c.
 *
 * Original disassembly:
 *   ldr r3, [r0]
 *   cbz r3, .L8238196_0823818a
 *   str r3, [r1]
 *   movs r0, #0
 *   str r3, [r2]
 *   bx lr
 *   .L8238196_0823818a:
 *   mvn.w r0, #2
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_cbz_str_movs__0823818a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0);

    if (r3 == 0) {
        goto L8238196_0823818a;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0) = r3;
    return 0;

L8238196_0823818a:
    return ~2u; /* mvn.w r0, #2 */
}
