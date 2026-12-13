/*
 * func_0828be94 — S865 CM4 image, flash 0x0828BE94, 48 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x0828be94  push {r4, lr}
 *   0x0828be96  mov r3, r0
 *   0x0828be98  mov r4, r0
 *   0x0828be9a  ldr r1, [pc, #0x28]
 *   0x0828be9c  ldr r0, [pc, #0x28]
 *   0x0828be9e  movs r2, #1
 *   0x0828bea0  bl #0x81fc2e4
 *   0x0828bea4  cbz r4, #0x828bec2
 *   0x0828bea6  movs r2, #0x68
 *   0x0828bea8  movs r1, #0
 *   0x0828beaa  mov r0, r4
 *   0x0828beac  bl #0x828380c
 *   0x0828beb0  mov r1, r4
 *   0x0828beb2  ldr r2, [pc, #0x18]
 *   0x0828beb4  pop.w {r4, lr}
 *   0x0828beb8  mov.w r3, #0x144
 *   0x0828bebc  movs r0, #8
 *   0x0828bebe  b.w #0x828298c
 *   0x0828bec2  pop {r4, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0828be94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c1;
    uint32_t c2;
    c1 = ext_081fc2e4(0x0832D44Fu, 0x0602FDEDu, 0x00000001u, a0);
    if (a0 == 0) {
        return c1;
    }
    c2 = ext_0828380c(a0, 0x00000000u, 0x00000068u, a3);
    return 0x00000008u;
}
