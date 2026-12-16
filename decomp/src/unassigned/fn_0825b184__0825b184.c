/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0825b184 — S705 CM4 image, flash 0x0825B184, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0825b184__0825b184.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r3, [r3]
 *   cbz r3, .L825b190_0825b184
 *   strb.w r0, [r3, #0x27]
 *   bx lr
 *   .L825b190_0825b184:
 *   mov r3, r0
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #1
 *   b.w ext_08302348
 *   .word 0x1423aec4  @ pool +0x18
 *   .word 0x060b98f7  @ pool +0x1c
 *   .word 0x08330db0  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825b184(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x1423aec4;
    if (r3 != 0) {
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x27) = (uint8_t)a0;
        return a0;
    }
    return ext_08302348(0x08330db0, 0x060b98f7, 1, a0);
}
