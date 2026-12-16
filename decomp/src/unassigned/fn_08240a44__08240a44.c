/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08240a44 — S705 CM4 image, flash 0x08240A44, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08240a44__08240a44.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   strb r0, [r3, #4]
 *   cbz r0, .L8240a4e_08240a44
 *   b.w ext_08240a04
 *   .L8240a4e_08240a44:
 *   b.w ext_082409c4
 *   .word 0x1423a7a4  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082409c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08240a04(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08240a44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)0x1423a7a4u + 4) = (uint8_t)a0;
    if (a0 != 0)
        return ext_08240a04(a0, a1, a2, a3);
    return ext_082409c4(a0, a1, a2, a3);
}
