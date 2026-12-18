/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082fe76c — S705 CM4 image, flash 0x082FE76C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082fe76c__082fe76c.c.
 *
 * Original disassembly:
 *   uxtb r1, r1
 *   .L82fe76e_082fe76c:
 *   mov r3, r0
 *   ldrb.w r2, [r0], #1
 *   cbz r2, .L82fe77e_082fe76c
 *   cmp r2, r1
 *   bne .L82fe76e_082fe76c
 *   .L82fe77a_082fe76c:
 *   mov r0, r3
 *   bx lr
 *   .L82fe77e_082fe76c:
 *   cmp r1, #0
 *   it ne
 *   movne r3, #0
 *   b .L82fe77a_082fe76c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082fe76c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1 & 0xff;
    uint32_t r2;
    uint32_t r3;
L82fe76e_082fe76c:
    r3 = r0;
    r2 = *(uint8_t *)(uintptr_t)r0;
    r0 += 1;
    if (r2 == 0) {
        goto L82fe77e_082fe76c;
    }
    if (r2 != r1) {
        goto L82fe76e_082fe76c;
    }
L82fe77a_082fe76c:
    r0 = r3;
    return r0;
L82fe77e_082fe76c:
    if (r1 != 0) {
        r3 = 0;
    }
    goto L82fe77a_082fe76c;
}
