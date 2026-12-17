/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082e9924 — S605 CM4 image, flash 0x082E9924, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082e9924__082e9924.c.
 *
 * Original disassembly:
 *   ldr r3, [r0, #0x1c]
 *   lsr.w r2, r3, r2
 *   subs r3, r3, r2
 *   cbz r1, .L82e9936_082e9924
 *   ldr r1, [r0, #0x20]
 *   add r3, r1
 *   str r3, [r0, #0x20]
 *   mov r3, r2
 *   .L82e9936_082e9924:
 *   str r3, [r0, #0x1c]
 *   b.w ext_082e9868
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082e9868(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082e9924(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3;
    (void)a3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x1c);
    {
        uint32_t sh = r2 & 0xffu;
        r2 = (sh >= 32u) ? 0u : (r3 >> sh);
    }
    r3 = r3 - r2;
    if (r1 != 0) {
        r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x20);
        r3 += r1;
        *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x20) = r3;
        r3 = r2;
    }
L82e9936_082e9924:
    *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x1c) = r3;
    return ext_082e9868(r0, r1, r2, r3);
}
