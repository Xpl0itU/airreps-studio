/*
 * func_0821477c — S865 CM4 image, flash 0x0821477C, 36 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x0821477c  push {r4, lr}
 *   0x0821477e  bl #0x8214650
 *   0x08214782  cbz r0, #0x821479e
 *   0x08214784  ldr r1, [pc, #0x18]
 *   0x08214786  ldr r0, [r0]
 *   0x08214788  bl #0x828cc18
 *   0x0821478c  mov r3, r0
 *   0x0821478e  cbz r0, #0x821479e
 *   0x08214790  pop.w {r4, lr}
 *   0x08214794  ldr r1, [pc, #0xc]
 *   0x08214796  ldr r0, [pc, #0x10]
 *   0x08214798  movs r2, #1
 *   0x0821479a  b.w #0x8309260
 *   0x0821479e  pop {r4, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08214650(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828cc18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0821477c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c1;
    uint32_t t2;
    uint32_t c3;
    c1 = ext_08214650(a0, a1, a2, a3);
    if (c1 == 0) {
        return c1;
    }
    t2 = *(uint32_t *)(((uint8_t *)(uintptr_t)c1));
    c3 = ext_0828cc18(t2, 0x08310EF9u, a2, a3);
    if (c3 == 0) {
        return c3;
    }
    return 0x08339484u;
}
