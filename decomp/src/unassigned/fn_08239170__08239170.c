/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08239170 — S705 CM4 image, flash 0x08239170, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08239170__08239170.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x18]
 *   ldr r0, [r3]
 *   cbz r0, .L8239186_08239170
 *   movs r3, #0
 *   mov r2, r3
 *   mov r1, r3
 *   bl ext_08301448
 *   movs r0, #0
 *   .L8239184_08239170:
 *   pop {r3, pc}
 *   .L8239186_08239170:
 *   mov.w r0, #-1
 *   b .L8239184_08239170
 *   .word 0x142360f4  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301448(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08239170(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = 0x142360f4u;
    r0 = *(uint32_t *)(uintptr_t)r3;
    if (r0 == 0u)
        return 0xffffffffu;
    r3 = 0u;
    r2 = r3;
    r1 = r3;
    (void)ext_08301448(r0, r1, r2, r3);
    return 0u;
}
