/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08275284 — S705 CM4 image, flash 0x08275284, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08275284__08275284.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldr r1, [r4, #0x10]
 *   cbz r1, .L827529c_08275284
 *   movs r2, #0
 *   movw.w r3, #0x1d7
 *   mov r0, r2
 *   bl ext_0827e728
 *   movs r3, #0
 *   str r3, [r4, #0x10]
 *   .L827529c_08275284:
 *   pop {r4, pc}
 *   .word 0x14240f68  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827e728(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08275284(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x14240f68;
    uint32_t r0 = a0;
    uint32_t r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x10);
    if (r1 != 0) {
        r0 = ext_0827e728(0, r1, 0, 0x1d7);
        *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x10) = 0;
    }
    return r0;
}
