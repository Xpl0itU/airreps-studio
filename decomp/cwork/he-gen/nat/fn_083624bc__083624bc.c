/*
 * fn_083624bc — S865 CM4 image, flash 0x083624BC, 38 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend) from
 * the original:
 *   0x083624bc  ldr r3, [pc, #0x24]
 *   0x083624be  push {r4, lr}
 *   0x083624c0  movs r4, #4
 *   0x083624c2  str r4, [r3]
 *   0x083624c4  ldr r3, [pc, #0x20]
 *   0x083624c6  str.w lr, [r3]
 *   0x083624ca  ldrh r3, [r2]
 *   0x083624cc  add r3, r2
 *   0x083624ce  strb r0, [r3, #-0x3]
 *   0x083624d2  strb r1, [r3, #-0x2]
 *   0x083624d6  pop.w {r4, lr}
 *   0x083624da  movs r1, #6
 *   0x083624dc  mov r0, r2
 *   0x083624de  b.w #0x835ee90
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_083624bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t1;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0x14246034u)) = (uint32_t)0x00000004u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0x14246030u)) = (uint32_t)0;
    t1 = *(uint16_t *)(((uint8_t *)(uintptr_t)a2));
    *(uint8_t *)(((uint8_t *)(uintptr_t)(t1 + a2) + -3)) = (uint8_t)a0;
    *(uint8_t *)(((uint8_t *)(uintptr_t)(t1 + a2) + -2)) = (uint8_t)a1;
    return a2;
}
