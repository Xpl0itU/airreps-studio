/*
 * func_08212b9c — S865 CM4 image, flash 0x08212B9C, 34 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x08212b9c  push {r4, lr}
 *   0x08212b9e  ldr r3, [pc, #0x20]
 *   0x08212ba0  ldr r3, [r3]
 *   0x08212ba2  cbz r3, #0x8212bbc
 *   0x08212ba4  ldr r4, [r3, #4]
 *   0x08212ba6  cbz r4, #0x8212bbc
 *   0x08212ba8  ldr r0, [pc, #0x18]
 *   0x08212baa  bl #0x820e4b2
 *   0x08212bae  ldr r1, [pc, #0x14]
 *   0x08212bb0  uxth r2, r0
 *   0x08212bb2  mov r0, r4
 *   0x08212bb4  pop.w {r4, lr}
 *   0x08212bb8  b.w #0x8288c94
 *   0x08212bbc  pop {r4, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08212b9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t1;
    uint32_t t2;
    uint32_t c3;
    t1 = *(uint32_t *)(((uint8_t *)(uintptr_t)0x1423300Cu));
    if (t1 == 0) {
        return a0;
    }
    t2 = *(uint32_t *)(((uint8_t *)(uintptr_t)t1 + 4));
    if (t2 == 0) {
        return a0;
    }
    c3 = ext_0820e4b2(0x08310E87u, a1, a2, t1);
    return t2;
}
