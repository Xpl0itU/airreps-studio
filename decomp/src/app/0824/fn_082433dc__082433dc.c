/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082433dc — S605 CM4 image, flash 0x082433DC, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082433dc__082433dc.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   movs r4, #0
 *   ldr r0, [pc, #0x14]
 *   str r4, [sp]
 *   mov r3, r4
 *   mov r2, r4
 *   movs r1, #3
 *   ldr r0, [r0]
 *   bl ext_08305d18
 *   ldr r3, [pc, #8]
 *   strb r4, [r3]
 *   add sp, #8
 *   pop {r4, pc}
 *   .word 0x1423a828  @ pool +0x1c
 *   .word 0x1423a825  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305d18(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082433dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r4;
    uint32_t sp0;
    r4 = 0;
    sp0 = r4;
    (void)sp0;
    r0 = *(uint32_t *)(uintptr_t)0x1423a828;
    r0 = ext_08305d18(r0, 3, r4, r4);
    *(uint8_t *)(uintptr_t)0x1423a825 = (uint8_t)r4;
    return r0;
}
