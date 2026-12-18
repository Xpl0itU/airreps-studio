/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081fca6c — S705 CM4 image, flash 0x081FCA6C, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081fca6c__081fca6c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x10]
 *   ldr r0, [r3]
 *   cbz r0, .L81fca7e_081fca6c
 *   bl ext_083015a8
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   .L81fca7e_081fca6c:
 *   pop {r3, pc}
 *   .word 0x14231d54  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083015a8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fca6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)(uintptr_t)0x14231d54;
    if (r0 != 0) {
        r0 = ext_083015a8(r0, a1, a2, a3);
        if (r0 != 0) {
            r0 = 1;
        } else {
            r0 = 0;
        }
    }
    return r0;
}
