/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0824449c — S705 CM4 image, flash 0x0824449C, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0824449c__0824449c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_0820e45c
 *   mov r3, r0
 *   cbz r4, .L82444b2_0824449c
 *   cmp r0, #3
 *   ite ls
 *   movls r3, #0
 *   movhi r3, #1
 *   strb r3, [r4]
 *   .L82444b2_0824449c:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e45c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824449c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_0820e45c(a0, a1, a2, a3);
    uint32_t r3 = r0;
    if (r4 != 0) {
        if (r0 <= 3)
            r3 = 0;
        else
            r3 = 1;
        *(uint8_t *)(uintptr_t)r4 = (uint8_t)r3;
    }
    return r0;
}
