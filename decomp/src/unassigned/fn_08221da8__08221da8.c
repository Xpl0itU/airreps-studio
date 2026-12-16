/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08221da8 — S705 CM4 image, flash 0x08221DA8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08221da8__08221da8.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   ldr r4, [pc, #0x1c]
 *   ldr r1, [pc, #0x1c]
 *   ldrb r3, [r4, #0x1d]
 *   str r3, [sp]
 *   ldr r3, [pc, #0x1c]
 *   ldr r0, [pc, #0x1c]
 *   ldrb.w r3, [r3, #0x27]
 *   movs r2, #2
 *   bl ext_08302348
 *   ldrb r0, [r4, #0x1d]
 *   add sp, #8
 *   pop {r4, pc}
 *   .word 0x14234bd2  @ pool +0x20
 *   .word 0x060857b8  @ pool +0x24
 *   .word 0x14234ba2  @ pool +0x28
 *   .word 0x08330a30  @ pool +0x2c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08221da8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x14234bd2;
    uint32_t r1 = 0x060857b8;
    uint32_t r3 = *(uint8_t *)(uintptr_t)(r4 + 0x1d);
    uint32_t sp0 = r3;
    (void)sp0;
    uint32_t r3p = 0x14234ba2;
    uint32_t r3b = *(uint8_t *)(uintptr_t)(r3p + 0x27);
    (void)ext_08302348(0x08330a30, r1, 2, r3b);
    return *(uint8_t *)(uintptr_t)(r4 + 0x1d);
}
