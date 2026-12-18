/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0823fe64 — S705 CM4 image, flash 0x0823FE64, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0823fe64__0823fe64.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r0, #0x44
 *   bl ext_08302698
 *   mov r4, r0
 *   cbz r0, .L823fe7e_0823fe64
 *   movs r2, #0x44
 *   movs r1, #0
 *   bl ext_08301cd8
 *   mov r0, r4
 *   bl ext_0823fe28
 *   .L823fe7e_0823fe64:
 *   mov r0, r4
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823fe28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301cd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302698(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823fe64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r0 = 0x44;
    r0 = ext_08302698(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) {
        r2 = 0x44;
        r1 = 0;
        r0 = ext_08301cd8(r0, r1, r2, r3);
        r0 = r4;
        r0 = ext_0823fe28(r0, r1, r2, r3);
    }
    return r4;
}
