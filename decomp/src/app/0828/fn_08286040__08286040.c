/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08286040 — S605 CM4 image, flash 0x08286040, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08286040__08286040.c.
 *
 * Original disassembly:
 *   cbz r1, .L8286054_08286040
 *   cbz r0, .L8286054_08286040
 *   ldrb r2, [r1, #0x1c]
 *   cmp r2, #2
 *   mov.w r2, #0
 *   strb r2, [r1, #0x1c]
 *   bne .L8286054_08286040
 *   b.w ext_08285fbc
 *   .L8286054_08286040:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08285fbc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08286040(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    if (r1 == 0)
        goto L8286054_08286040;
    if (r0 == 0)
        goto L8286054_08286040;
    r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r1 + 0x1c);
    {
        uint32_t old = r2;
        r2 = 0;
        *(uint8_t *)((uint8_t *)(uintptr_t)r1 + 0x1c) = (uint8_t)r2;
        if (old == 2)
            return ext_08285fbc(r0, r1, r2, r3);
    }
L8286054_08286040:
    return r0;
}
