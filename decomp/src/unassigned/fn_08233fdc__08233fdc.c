/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08233fdc — S605 CM4 image, flash 0x08233FDC, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08233fdc__08233fdc.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldr r0, [r4]
 *   cbz r0, .L8233ff4_08233fdc
 *   bl ext_081e2a50
 *   ldr r3, [pc, #0x10]
 *   ldrb r0, [r3]
 *   bl ext_081e2850
 *   movs r3, #0
 *   str r3, [r4]
 *   .L8233ff4_08233fdc:
 *   pop {r4, pc}
 *   .word 0x1423585c  @ pool +0x1c
 *   .word 0x14235860  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e2850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e2a50(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08233fdc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0x1423585cu;
    r0 = *(uint32_t *)(uintptr_t)r4;
    if (r0 == 0) {
        goto L8233ff4_08233fdc;
    }
    r0 = ext_081e2a50(r0, r1, r2, r3);
    r3 = 0x14235860u;
    r0 = (uint32_t)*(uint8_t *)(uintptr_t)r3;
    r0 = ext_081e2850(r0, r1, r2, r3);
    r3 = 0;
    *(uint32_t *)(uintptr_t)r4 = r3;
L8233ff4_08233fdc:
    return r0;
}
