/*
 * func_082176e0 — S865 CM4 image, flash 0x082176E0, 38 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x082176e0  push {r4, lr}
 *   0x082176e2  mov r4, r0
 *   0x082176e4  bl #0x820e51c
 *   0x082176e8  bl #0x82186b0
 *   0x082176ec  ldr r0, [r0, #4]
 *   0x082176ee  cbnz r0, #0x82176f8
 *   0x082176f0  mov r1, r0
 *   0x082176f2  mov r0, r4
 *   0x082176f4  bl #0x82174a8
 *   0x082176f8  movs r1, #0x45
 *   0x082176fa  bl #0x82175c0
 *   0x082176fe  pop.w {r4, lr}
 *   0x08217702  b.w #0x820e520
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e51c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082174a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082175c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082176e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c1;
    uint32_t c2;
    uint32_t t3;
    uint32_t c4;
    uint32_t m5;
    uint32_t c6;
    uint32_t c7;
    c1 = ext_0820e51c(a0, a1, a2, a3);
    c2 = ext_082186b0(c1, a1, a2, a3);
    t3 = *(uint32_t *)(((uint8_t *)(uintptr_t)c2 + 4));
    if (t3 != 0) {
        c4 = ext_082175c0(t3, 0x00000045u, a2, a3);
        return c4;
    }
    m5 = t3;
    c6 = ext_082174a8(a0, m5, a2, a3);
    c7 = ext_082175c0(c6, 0x00000045u, a2, a3);
    return c7;
}
