/*
 * fn_08342dd8 — S865 CM4 image, flash 0x08342DD8, 56 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend) from
 * the original:
 *   0x08342dd8  push {r4, lr}
 *   0x08342dda  mov r4, lr
 *   0x08342ddc  mrs r3, basepri_max
 *   0x08342de0  cmp r3, #0x10
 *   0x08342de2  str r3, [r0]
 *   0x08342de4  beq #0x8342e0c
 *   0x08342de6  movs r3, #0x10
 *   0x08342de8  msr basepri, r3
 *   0x08342dec  dmb sy
 *   0x08342df0  isb sy
 *   0x08342df4  ldr r0, [r0]
 *   0x08342df6  cbnz r0, #0x8342e0c
 *   0x08342df8  bl #0x8344220
 *   0x08342dfc  cmp r0, #2
 *   0x08342dfe  bne #0x8342e0c
 *   0x08342e00  ldr r3, [pc, #0xc]
 *   0x08342e02  ldr r2, [r3, #0x18]
 *   0x08342e04  ldr r3, [pc, #0xc]
 *   0x08342e06  str r2, [r3]
 *   0x08342e08  ldr r3, [pc, #0xc]
 *   0x08342e0a  str r4, [r3]
 *   0x08342e0c  movs r0, #0
 *   0x08342e0e  pop {r4, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08344220(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08344220(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08342dd8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t1;
    uint32_t m2;
    uint32_t c3;
    uint32_t t4;
    *(uint32_t *)(((uint8_t *)(uintptr_t)a0)) = (uint32_t)0;
    if (0 == 0x00000010u) {
        return 0x00000000u;
    }
    t1 = *(uint32_t *)(((uint8_t *)(uintptr_t)a0));
    if (t1 != 0) {
        return 0x00000000u;
    }
    m2 = 0x00000010u;
    c3 = ext_08344220(t1, a1, a2, m2);
    if (c3 != 0x00000002u) {
        return 0x00000000u;
    }
    t4 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xA2130200u + 24));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0x040244E0u)) = (uint32_t)t4;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0x040244DCu)) = (uint32_t)0;
    return 0x00000000u;
}
