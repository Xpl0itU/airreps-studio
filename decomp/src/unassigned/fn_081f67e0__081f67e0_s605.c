/*
 * Conversion proof (Task EU, 2026-12-18): C-byte — byte-identical: gcc13@-Os, gcc13@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-regen-full.json, decomp/cwork/adjudication-s605-regen.json.
 * fn_081f67e0 — S605 CM4 image, flash 0x081F67E0, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate regenerated externally (OpenRouter route; Task EU regeneration of the Task EO stay set) from the original disassembly and proof-gated by Task EU; candidate source: decomp/cwork/s605-regen/fn_081f67e0__081f67e0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   mov r0, r1
 *   bl ext_081f7f30
 *   cbz r4, .L81f67f4_081f67e0
 *   cbz r0, .L81f67f2_081f67e0
 *   ldrb r3, [r0, #1]
 *   adds r0, r4, r3
 *   pop {r4, pc}
 *   mov r0, r4
 *   b .L81f67f2_081f67e0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f7f30(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f67e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    r4 = r0;
    r0 = r1;
    r0 = ext_081f7f30(r0, r1, r2, r3);
    if (r4 == 0) {
        goto L81f67f4_081f67e0;
    }
    if (r0 == 0) {
        goto L81f67f2_081f67e0;
    }
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 1);
    r0 = r4 + r3;
L81f67f2_081f67e0:
    return r0;
L81f67f4_081f67e0:
    r0 = r4;
    goto L81f67f2_081f67e0;
}
