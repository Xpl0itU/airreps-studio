/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0823816a — S705 CM4 image, flash 0x0823816A, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0823816a__0823816a.c.
 *
 * Original disassembly:
 *   ldr r3, [r0]
 *   cbz r3, .L8238176_0823816a
 *   str r3, [r1]
 *   movs r0, #0
 *   str r3, [r2]
 *   bx lr
 *   .L8238176_0823816a:
 *   mvn.w r0, #2
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0823816a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)a0;
    if (r3 == 0u)
        return 0xfffffffdu;
    *(uint32_t *)(uintptr_t)a1 = r3;
    *(uint32_t *)(uintptr_t)a2 = r3;
    return 0u;
}
