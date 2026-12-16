/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082c82d4 — S705 CM4 image, flash 0x082C82D4, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082c82d4__082c82d4.c.
 *
 * Original disassembly:
 *   ldr r3, [r1]
 *   push {r4, lr}
 *   mov r4, r1
 *   cbnz r3, .L82c82e2_082c82d4
 *   bl ext_082c82b0
 *   str r0, [r4]
 *   .L82c82e2_082c82d4:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082c82b0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082c82d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)a1;
    uint32_t r4 = a1;
    uint32_t r0 = a0;
    if (r3 == 0) {
        r0 = ext_082c82b0(r0, a1, a2, r3);
        *(uint32_t *)(uintptr_t)r4 = r0;
    }
    return r0;
}
