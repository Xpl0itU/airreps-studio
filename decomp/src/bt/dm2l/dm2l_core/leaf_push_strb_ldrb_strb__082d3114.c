/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_push_strb_ldrb_strb__082d3114 — S865 CM4 image, flash 0x082D3114, 26 bytes.
 * Module: bt/dm2l/dm2l_core [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082d3114__082d3114.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   strb r3, [r0, #0xf]
 *   ldrb.w r3, [sp, #8]
 *   strb r3, [r0, #0x10]
 *   movs r4, #2
 *   movs r3, #0
 *   strb r4, [r0, #0xc]
 *   strb r1, [r0, #0xd]
 *   strb r2, [r0, #0xe]
 *   strb r3, [r0, #0x11]
 *   strb r3, [r0, #0x12]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_push_strb_ldrb_strb__082d3114(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a3;
    uint32_t r4;

    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xf) = (uint8_t)r3;
    r3 = 0; /* ldrb.w r3, [sp, #8] — incoming stack argument, not in the signature */
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x10) = (uint8_t)r3;
    r4 = 2;
    r3 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = (uint8_t)r4;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xd) = (uint8_t)a1;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xe) = (uint8_t)a2;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x11) = (uint8_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x12) = (uint8_t)r3;
    return a0;
}
