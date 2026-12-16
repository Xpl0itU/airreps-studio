/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08241ae4 — S705 CM4 image, flash 0x08241AE4, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08241ae4__08241ae4.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldr r3, [r4]
 *   cbnz r3, .L8241afc_08241ae4
 *   ldr r2, [pc, #0x14]
 *   str r2, [sp]
 *   ldr r0, [pc, #0x14]
 *   mov r2, r3
 *   movs r1, #0xa
 *   bl ext_08301fd8
 *   str r0, [r4]
 *   .L8241afc_08241ae4:
 *   add sp, #8
 *   pop {r4, pc}
 *   .word 0x1423a85c  @ pool +0x1c
 *   .word 0x08241c45  @ pool +0x20
 *   .word 0x0830ea67  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301fd8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08241ae4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x1423a85c;
    uint32_t r3 = *(uint32_t *)(uintptr_t)r4;
    if (r3 != 0) {
        goto L8241afc_08241ae4;
    }
    {
        uint32_t sp0 = 0x08241c45;
        uint32_t r0 = ext_08301fd8(0x0830ea67, 0xa, r3, r3);
        (void)sp0;
        *(uint32_t *)(uintptr_t)r4 = r0;
        return r0;
    }
L8241afc_08241ae4:
    return a0;
}
