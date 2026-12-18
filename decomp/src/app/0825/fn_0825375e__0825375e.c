/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0825375e — S705 CM4 image, flash 0x0825375E, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0825375e__0825375e.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   movs r3, #0xff
 *   add.w r0, sp, #7
 *   strb.w r3, [sp, #7]
 *   bl ext_08253f44
 *   ldrb.w r0, [sp, #7]
 *   add sp, #0xc
 *   ldr.w pc, [sp], #4
 *   mov r2, r1
 *   movw.w r1, #0xffff
 *   b.w ext_08253580
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08253580(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08253f44(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825375e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t slot = 0;
    uint32_t r3 = 0xff;
    uint32_t r0 = (uint32_t)(uintptr_t)&slot;
    slot = (uint8_t)r3;
    (void)ext_08253f44(r0, a1, a2, a3);
    r0 = slot;
    return r0;
    uint32_t r2 = a1;
    uint32_t r1 = 0xffff;
    return ext_08253580(r0, r1, r2, a3);
}
