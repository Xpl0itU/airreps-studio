/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0826185c — S705 CM4 image, flash 0x0826185C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0826185c__0826185c.c.
 *
 * Original disassembly:
 *   mov r1, r0
 *   push {r3, lr}
 *   mov r0, r2
 *   cbnz r1, .L8261872_0826185c
 *   cbz r3, .L826186e_0826185c
 *   ldr r1, [pc, #0x10]
 *   movs r2, #0x64
 *   bl ext_08301508
 *   .L826186e_0826185c:
 *   movs r0, #0x64
 *   b .L8261874_0826185c
 *   .L8261872_0826185c:
 *   movs r0, #0
 *   .L8261874_0826185c:
 *   pop {r3, pc}
 *   .word 0x14208900  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301508(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826185c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;

    r1 = r0;
    r0 = r2;
    if (r1 != 0)
        goto L8261872_0826185c;
    if (r3 == 0)
        goto L826186e_0826185c;
    r1 = 0x14208900;
    r2 = 0x64;
    (void)ext_08301508(r0, r1, r2, r3);
L826186e_0826185c:
    r0 = 0x64;
    goto L8261874_0826185c;
L8261872_0826185c:
    r0 = 0;
L8261874_0826185c:
    return r0;
}
