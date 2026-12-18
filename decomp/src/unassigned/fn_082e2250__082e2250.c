/*
 * Conversion proof (Task ET, 2026-12-18): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_082e2250 — S705 CM4 image, flash 0x082E2250, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate regenerated externally (OpenRouter route; Task ET regeneration of the Task EK stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s705-regen/fn_082e2250__082e2250.c.
 *
 * Original disassembly:
 *   cbz r0, .L82e225c_082e2250
 *   ldrb r0, [r1, #5]
 *   lsrs r0, r0, #6
 *   subs r3, r0, #1
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   .L82e225c_082e2250:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e2250(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;

    if (r0 != 0) {
        uint32_t r3;

        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 5);
        r0 >>= 6;
        r3 = r0 - 1;
        r0 = 0u - r3;
        uint32_t carry = (r3 == 0u) ? 1u : 0u;
        r0 = r0 + r3 + carry;
    }

    return r0;
}
