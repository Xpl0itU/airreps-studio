/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0826189c — S705 CM4 image, flash 0x0826189C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0826189c__0826189c.c.
 *
 * Original disassembly:
 *   mov r1, r0
 *   push {r3, lr}
 *   mov r0, r2
 *   cbnz r1, .L82618b2_0826189c
 *   cbz r3, .L82618ae_0826189c
 *   ldr r1, [pc, #0x10]
 *   movs r2, #4
 *   bl ext_08301508
 *   .L82618ae_0826189c:
 *   movs r0, #4
 *   b .L82618b4_0826189c
 *   .L82618b2_0826189c:
 *   movs r0, #0
 *   .L82618b4_0826189c:
 *   pop {r3, pc}
 *   .word 0x142088b8  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301508(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826189c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;

    r1 = r0;
    r0 = r2;
    if (r1 != 0)
        goto L82618b2_0826189c;
    if (r3 == 0)
        goto L82618ae_0826189c;
    r1 = 0x142088b8;
    r2 = 4;
    (void)ext_08301508(r0, r1, r2, r3);
L82618ae_0826189c:
    r0 = 4;
    goto L82618b4_0826189c;
L82618b2_0826189c:
    r0 = 0;
L82618b4_0826189c:
    return r0;
}
