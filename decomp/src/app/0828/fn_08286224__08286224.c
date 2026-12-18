/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08286224 — S605 CM4 image, flash 0x08286224, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08286224__08286224.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbz r0, .L828623c_08286224
 *   bl ext_082861e0
 *   movs r3, #0
 *   str r3, [r4, #0x30]
 *   strb.w r3, [r4, #0x34]
 *   strh r3, [r4, #0xc]
 *   strh r3, [r4, #0x10]
 *   strb r3, [r4, #0x1c]
 *   .L828623c_08286224:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082861e0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08286224(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4;
    r4 = r0;
    if (r0 == 0)
        goto L828623c_08286224;
    r0 = ext_082861e0(r0, r1, r2, r3);
    r3 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x30) = r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x34) = (uint8_t)r3;
    *(uint16_t *)((uint8_t *)(uintptr_t)r4 + 0xc) = (uint16_t)r3;
    *(uint16_t *)((uint8_t *)(uintptr_t)r4 + 0x10) = (uint16_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x1c) = (uint8_t)r3;
L828623c_08286224:
    return r0;
}
