/*
 * func_081e63e0 — S865 CM4 image, flash 0x081E63E0, 34 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x081e63e0  push {r0, r1, r2, r4, r5, lr}
 *   0x081e63e2  mov r3, r0
 *   0x081e63e4  mov r4, r1
 *   0x081e63e6  mov r5, r2
 *   0x081e63e8  movs r1, #5
 *   0x081e63ea  ldr r2, [pc, #0x18]
 *   0x081e63ec  mov r0, sp
 *   0x081e63ee  bl #0x83062e0
 *   0x081e63f2  mov r3, r5
 *   0x081e63f4  mov r2, r4
 *   0x081e63f6  mov r1, sp
 *   0x081e63f8  ldr r0, [pc, #0xc]
 *   0x081e63fa  bl #0x81e6a38
 *   0x081e63fe  add sp, #0xc
 *   0x081e6400  pop {r4, r5, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e6a38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081e63e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame_nat[512]; (void)_frame_nat;
    uint32_t m1;
    uint32_t m2;
    uint32_t m3;
    uint32_t c4;
    uint32_t c5;
    m1 = 0x00000005u;
    m2 = 0x0830EA0Du;
    m3 = a0;
    c4 = ext_083062e0((uint32_t)(uintptr_t)_frame_nat, m1, m2, m3);
    c5 = ext_081e6a38(0x0830EA10u, (uint32_t)(uintptr_t)_frame_nat, a1, a2);
    return c5;
}
