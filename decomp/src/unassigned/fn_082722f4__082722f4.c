/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082722f4 — S705 CM4 image, flash 0x082722F4, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082722f4__082722f4.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r0, r2
 *   mov r4, r2
 *   bl ext_08271a54
 *   cbz r0, .L8272306_082722f4
 *   movs r1, #3
 *   bl ext_08271834
 *   .L8272306_082722f4:
 *   ldrh r0, [r4, #0x16]
 *   movs r1, #0x13
 *   bl ext_08271ff8
 *   movs r0, #0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08271834(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271a54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271ff8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082722f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a2;
    uint32_t r0 = ext_08271a54(a2, a1, a2, a3);
    if (r0 != 0) {
        r0 = ext_08271834(r0, 3, a2, a3);
    }
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r4 + 0x16);
    (void)ext_08271ff8(r0, 0x13, a2, a3);
    return 0;
}
