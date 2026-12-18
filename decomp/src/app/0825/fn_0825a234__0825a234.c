/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0825a234 — S605 CM4 image, flash 0x0825A234, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825a234__0825a234.c.
 *
 * Original disassembly:
 *   movs r1, #0
 *   push {r3, lr}
 *   mov r0, r1
 *   bl ext_0822ae00
 *   cbz r0, .L825a244_0825a234
 *   subs r0, #1
 *   uxtb r0, r0
 *   .L825a244_0825a234:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822ae00(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825a234(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1;
    r1 = 0;
    r0 = r1;
    r0 = ext_0822ae00(r0, r1, a2, a3);
    if (r0 == 0) {
        return r0;
    }
    r0 = r0 - 1u;
    r0 = r0 & 0xffu;
    return r0;
}
