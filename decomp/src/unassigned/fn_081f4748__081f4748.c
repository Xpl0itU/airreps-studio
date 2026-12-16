/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081f4748 — S705 CM4 image, flash 0x081F4748, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081f4748__081f4748.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbz r0, .L81f4762_081f4748
 *   ldr r1, [r0, #4]
 *   ldrb r0, [r0, #2]
 *   bl ext_081f4554
 *   ldr r0, [r4, #4]
 *   cbz r0, .L81f4762_081f4748
 *   bl ext_081ed104
 *   movs r3, #0
 *   str r3, [r4, #4]
 *   .L81f4762_081f4748:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ed104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4554(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f4748(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a1;
    uint32_t r0 = a0;
    if (a0 == 0) {
        return r0;
    }
    r1 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 2);
    (void)ext_081f4554(r0, r1, a2, a3);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    if (r0 != 0) {
        (void)ext_081ed104(r0, r1, a2, a3);
        *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = 0;
    }
    return r0;
}
