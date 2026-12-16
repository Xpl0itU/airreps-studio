/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08201040 — S705 CM4 image, flash 0x08201040, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08201040__08201040.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r1, r0
 *   movs r0, #1
 *   bl ext_081fed5c
 *   cbz r0, .L8201052_08201040
 *   ldr r0, [r0, #0x1c]
 *   ubfx.w r0, r0, #8, #1
 *   .L8201052_08201040:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fed5c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08201040(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r1 = r0;
    r0 = 1;
    r0 = ext_081fed5c(r0, r1, r2, r3);
    if (r0 == 0) {
        return r0;
    }
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x1c);
    r0 = (r0 >> 8) & 1u;
L8201052_08201040:
    return r0;
}
