/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081cccfc — S705 CM4 image, flash 0x081CCCFC, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081cccfc__081cccfc.c.
 *
 * Original disassembly:
 *   cmp r0, #0x15
 *   itttt ls
 *   ldrls r3, [pc, #0x10]
 *   ldrls.w r3, [r3, r0, lsl #2]
 *   movls r0, #0
 *   strbls r0, [r3, #7]
 *   it hi
 *   mvnhi.w r0, #1
 *   bx lr
 *   .word 0x083044ec  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cccfc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    (void)a2;
    (void)a3;
    if (a0 <= 0x15u) {
        uint32_t r3 = 0x083044ecu;
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + (a0 << 2));
        uint32_t r0 = 0u;
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 7) = (uint8_t)r0;
        return r0;
    }
    return 0xfffffffeu;
}
