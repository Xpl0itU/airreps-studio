/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0824e1d4 — S605 CM4 image, flash 0x0824E1D4, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0824e1d4__0824e1d4.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldrb r3, [r1, #1]
 *   ldr r0, [r0]
 *   subs r3, #2
 *   cmp r3, #1
 *   ite ls
 *   movls r3, #0
 *   movhi r3, #1
 *   strb r3, [r0, #4]
 *   bl ext_0824de94
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824de94(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824e1d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 1);
    uint32_t r0 = *(uint32_t *)(uintptr_t)a0;
    r3 = r3 - 2u;
    if (r3 <= 1u) {
        r3 = 0;
    } else {
        r3 = 1;
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 4) = (uint8_t)r3;
    r0 = ext_0824de94(r0, a1, a2, r3);
    r0 = 0;
    return r0;
}
