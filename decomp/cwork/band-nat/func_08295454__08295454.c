/*
 * func_08295454 — S865 CM4 image, flash 0x08295454, 50 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x08295454  push {r4, lr}
 *   0x08295456  mov r4, r0
 *   0x08295458  cbz r0, #0x8295484
 *   0x0829545a  ldrb r3, [r0, #0xd]
 *   0x0829545c  cmp r3, #1
 *   0x0829545e  bne #0x829546a
 *   0x08295460  ldr r0, [r0, #4]
 *   0x08295462  bl #0x827522c
 *   0x08295466  movs r3, #0
 *   0x08295468  strb r3, [r4, #0xd]
 *   0x0829546a  movs r2, #0x14
 *   0x0829546c  movs r1, #0
 *   0x0829546e  mov r0, r4
 *   0x08295470  bl #0x828380c
 *   0x08295474  mov r1, r4
 *   0x08295476  ldr r2, [pc, #0x10]
 *   0x08295478  pop.w {r4, lr}
 *   0x0829547c  movs r3, #0xb0
 *   0x0829547e  movs r0, #0xd
 *   0x08295480  b.w #0x828298c
 *   0x08295484  pop {r4, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827522c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08295454(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t1;
    uint32_t c2;
    uint32_t t3;
    uint32_t c4;
    uint32_t c5;
    if (a0 == 0) {
        return a0;
    }
    t1 = *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 13));
    if (t1 != 0x00000001u) {
        c2 = ext_0828380c(a0, 0x00000000u, 0x00000014u, t1);
        return 0x0000000Du;
    }
    t3 = *(uint32_t *)(((uint8_t *)(uintptr_t)a0 + 4));
    c4 = ext_0827522c(t3, a1, a2, t1);
    *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 13)) = (uint8_t)0x00000000u;
    c5 = ext_0828380c(a0, 0x00000000u, 0x00000014u, 0x00000000u);
    return 0x0000000Du;
}
