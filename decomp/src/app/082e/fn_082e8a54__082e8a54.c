/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 57 seeded input cases (71 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082e8a54 — S705 CM4 image, flash 0x082E8A54, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082e8a54__082e8a54.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   push {r4, lr}
 *   .L82e8a58_082e8a54:
 *   cmp r3, r2
 *   blt .L82e8a5e_082e8a54
 *   pop {r4, pc}
 *   .L82e8a5e_082e8a54:
 *   ldrsh.w r4, [r1, r3, lsl #1]
 *   strh.w r4, [r0, r3, lsl #1]
 *   adds r3, #1
 *   b .L82e8a58_082e8a54
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e8a54(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    int16_t r4 = 0;
L82e8a58_082e8a54:
    if ((int32_t)r3 >= (int32_t)a2) {
        return a0;
    }
L82e8a5e_082e8a54:
    r4 = *(int16_t *)((uint8_t *)(uintptr_t)a1 + (r3 << 1));
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + (r3 << 1)) = (uint16_t)r4;
    r3 = r3 + 1;
    goto L82e8a58_082e8a54;
}
