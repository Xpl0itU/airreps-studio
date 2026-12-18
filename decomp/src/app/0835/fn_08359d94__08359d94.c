/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08359d94 — S705 CM4 image, flash 0x08359D94, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08359d94__08359d94.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r2, #1
 *   movs r1, #0
 *   bl ext_0835a544
 *   cbz r0, .L8359dae_08359d94
 *   ldrh r2, [r0]
 *   movs r4, #1
 *   strb r4, [r0, r2]
 *   movs r1, #7
 *   bl ext_08356fc8
 *   mov r0, r4
 *   .L8359dae_08359d94:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08356fc8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835a544(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08359d94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0835a544(a0, 0, 1, a3);
    if (r0 != 0) {
        uint32_t r2 = *(uint16_t *)(uintptr_t)r0;
        uint32_t r4 = 1;
        *(uint8_t *)((uint8_t *)(uintptr_t)r0 + r2) = (uint8_t)r4;
        (void)ext_08356fc8(r0, 7, r2, a3);
        r0 = r4;
    }
    return r0;
}
