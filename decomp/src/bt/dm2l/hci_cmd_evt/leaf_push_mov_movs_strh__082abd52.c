/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_push_mov_movs_strh__082abd52 — S865 CM4 image, flash 0x082ABD52, 16 bytes.
 * Module: bt/dm2l/hci_cmd_evt [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082abd52__082abd52.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r3, r2
 *   movs r4, #0xc
 *   strh.w r4, [r3], #0xc
 *   strb r1, [r2, #0xc]
 *   strb r0, [r3, #1]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_push_mov_movs_strh__082abd52(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a2;
    uint32_t r4 = 0xc;

    *(uint16_t *)(uintptr_t)r3 = (uint16_t)r4; /* strh.w r4, [r3], #0xc */
    r3 = r3 + 0xc;
    *(uint8_t *)((uint8_t *)(uintptr_t)a2 + 0xc) = (uint8_t)a1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1) = (uint8_t)a0;
    return a0;
}
