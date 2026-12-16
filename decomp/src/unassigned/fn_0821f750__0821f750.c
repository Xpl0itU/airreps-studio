/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0821f750 — S705 CM4 image, flash 0x0821F750, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0821f750__0821f750.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   movs r3, #0
 *   add r2, sp, #4
 *   movs r1, #8
 *   str r3, [sp, #4]
 *   bl ext_0821ece8
 *   ldr r0, [sp, #4]
 *   add sp, #0xc
 *   ldr.w pc, [sp], #4
 *   mov r2, r1
 *   movs r1, #4
 *   b.w ext_0821ef14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821ece8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ef14(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821f750(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t slot = a1;
    uint32_t r3 = 0;
    uint32_t r2 = (uint32_t)(uintptr_t)&slot;
    uint32_t r1 = 8;
    slot = r3;
    (void)ext_0821ece8(a0, r1, r2, r3);
    uint32_t r0 = slot;
    r2 = r1;
    r1 = 4;
    if (0) {
        return ext_0821ef14(r0, r1, r2, r3);
    }
    return r0;
}
