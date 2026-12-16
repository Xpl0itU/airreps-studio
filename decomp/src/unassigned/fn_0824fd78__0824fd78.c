/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0824fd78 — S705 CM4 image, flash 0x0824FD78, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0824fd78__0824fd78.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x18]
 *   ldrb r2, [r3]
 *   cmp r2, r0
 *   beq .L824fd8e_0824fd78
 *   strb r0, [r3]
 *   ldr r3, [pc, #0x10]
 *   ldrb r3, [r3, #4]
 *   cbz r3, .L824fd8e_0824fd78
 *   bl ext_0824fc7c
 *   .L824fd8e_0824fd78:
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x1423ab5c  @ pool +0x1c
 *   .word 0x1423ab54  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824fc7c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824fd78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423ab5c;
    uint32_t r2 = *(uint8_t *)(uintptr_t)r3;
    if (r2 != a0) {
        *(uint8_t *)(uintptr_t)r3 = (uint8_t)a0;
        uint32_t r3b = 0x1423ab54;
        r3 = *(uint8_t *)(uintptr_t)(r3b + 4);
        if (r3 != 0) {
            (void)ext_0824fc7c(a0, a1, r2, r3);
        }
    }
    return 0;
}
