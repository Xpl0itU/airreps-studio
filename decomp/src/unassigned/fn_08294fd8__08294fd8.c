/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08294fd8 — S705 CM4 image, flash 0x08294FD8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08294fd8__08294fd8.c.
 *
 * Original disassembly:
 *   cmp r0, #7
 *   push {r3, lr}
 *   bls .L8294fee_08294fd8
 *   cmp r0, #8
 *   beq .L8294ff2_08294fd8
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   mov.w r2, #0x118
 *   bl ext_0826404c
 *   .L8294fee_08294fd8:
 *   ldr r0, [pc, #0x10]
 *   .L8294ff0_08294fd8:
 *   pop {r3, pc}
 *   .L8294ff2_08294fd8:
 *   ldr r0, [pc, #0x10]
 *   b .L8294ff0_08294fd8
 *   .word 0x08326813  @ pool +0x20
 *   .word 0x0832677d  @ pool +0x24
 *   .word 0x14208c68  @ pool +0x28
 *   .word 0x14208c78  @ pool +0x2c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826404c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08294fd8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 <= 7) {
        return 0x14208c68;
    }
    if (a0 == 8) {
        return 0x14208c78;
    }
    (void)ext_0826404c(0x0832677d, 0x08326813, 0x118, a3);
    return 0x14208c68;
}
