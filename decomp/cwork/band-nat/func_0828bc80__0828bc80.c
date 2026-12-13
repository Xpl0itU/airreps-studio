/*
 * func_0828bc80 — S865 CM4 image, flash 0x0828BC80, 48 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x0828bc80  push {r4, lr}
 *   0x0828bc82  ldr r1, [pc, #0x2c]
 *   0x0828bc84  movs r2, #0x3f
 *   0x0828bc86  movs r0, #8
 *   0x0828bc88  bl #0x82828f4
 *   0x0828bc8c  ldr r1, [pc, #0x24]
 *   0x0828bc8e  mov r4, r0
 *   0x0828bc90  mov r3, r0
 *   0x0828bc92  movs r2, #1
 *   0x0828bc94  ldr r0, [pc, #0x20]
 *   0x0828bc96  bl #0x81fc2e4
 *   0x0828bc9a  cbz r4, #0x828bcac
 *   0x0828bc9c  movs r2, #0x68
 *   0x0828bc9e  movs r1, #0
 *   0x0828bca0  mov r0, r4
 *   0x0828bca2  bl #0x828380c
 *   0x0828bca6  mov r0, r4
 *   0x0828bca8  bl #0x828bc5c
 *   0x0828bcac  mov r0, r4
 *   0x0828bcae  pop {r4, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082828f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828bc5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0828bc80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t m1;
    uint32_t m2;
    uint32_t c3;
    uint32_t m4;
    uint32_t m5;
    uint32_t m6;
    uint32_t c7;
    uint32_t m8;
    uint32_t m9;
    uint32_t c10;
    uint32_t c11;
    m1 = 0x0832DAB0u;
    m2 = 0x0000003Fu;
    c3 = ext_082828f4(0x00000008u, m1, m2, a3);
    m4 = 0x0602FF5Du;
    m5 = 0x00000001u;
    m6 = c3;
    c7 = ext_081fc2e4(0x0832D44Fu, m4, m5, m6);
    if (c3 == 0) {
        return c3;
    }
    m8 = 0x00000000u;
    m9 = 0x00000068u;
    c10 = ext_0828380c(c3, m8, m9, m6);
    c11 = ext_0828bc5c(c3, m8, m9, m6);
    return c3;
}
