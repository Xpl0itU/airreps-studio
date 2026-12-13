/*
 * func_081fe83c — S865 CM4 image, flash 0x081FE83C, 60 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x081fe83c  push {r3, r4, r5, lr}
 *   0x081fe83e  ldr r4, [pc, #0x38]
 *   0x081fe840  ldr r1, [pc, #0x38]
 *   0x081fe842  ldr r0, [pc, #0x3c]
 *   0x081fe844  movs r2, #0
 *   0x081fe846  bl #0x8309260
 *   0x081fe84a  ldrb r3, [r4]
 *   0x081fe84c  lsls r3, r3, #0x1c
 *   0x081fe84e  bpl #0x81fe874
 *   0x081fe850  ldr r3, [r4, #4]
 *   0x081fe852  cbz r3, #0x81fe874
 *   0x081fe854  ldr r0, [r3, #8]
 *   0x081fe856  movs r1, #0x50
 *   0x081fe858  bl #0x829552c
 *   0x081fe85c  mov r5, r0
 *   0x081fe85e  cbnz r0, #0x81fe874
 *   0x081fe860  mov r2, r0
 *   0x081fe862  ldr r1, [pc, #0x20]
 *   0x081fe864  ldr r0, [pc, #0x18]
 *   0x081fe866  bl #0x8309260
 *   0x081fe86a  ldrb r3, [r4]
 *   0x081fe86c  str r5, [r4, #4]
 *   0x081fe86e  bic r3, r3, #8
 *   0x081fe872  strb r3, [r4]
 *   0x081fe874  movs r0, #0
 *   0x081fe876  pop {r3, r4, r5, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0829552c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081fe83c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t m1;
    uint32_t m2;
    uint32_t c3;
    uint32_t t4;
    uint32_t t5;
    uint32_t t6;
    uint32_t m7;
    uint32_t c8;
    uint32_t c9;
    uint32_t t10;
    m1 = 0x0605EA56u;
    m2 = 0x00000000u;
    c3 = ext_08309260(0x08338C50u, m1, m2, a3);
    t4 = *(uint8_t *)(((uint8_t *)(uintptr_t)0x14231EE8u));
    if ((int32_t)(t4 << 28) >= 0) {
        return 0x00000000u;
    }
    t5 = *(uint32_t *)(((uint8_t *)(uintptr_t)0x14231EE8u + 4));
    if (t5 == 0) {
        return 0x00000000u;
    }
    t6 = *(uint32_t *)(((uint8_t *)(uintptr_t)t5 + 8));
    m7 = 0x00000050u;
    c8 = ext_0829552c(t6, m7, m2, t5);
    if (c8 != 0) {
        return 0x00000000u;
    }
    c9 = ext_08309260(0x08338C50u, 0x0605EA9Fu, c8, a3);
    t10 = *(uint8_t *)(((uint8_t *)(uintptr_t)0x14231EE8u));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0x14231EE8u + 4)) = (uint32_t)c8;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x14231EE8u)) = (uint8_t)(t10 & ~0x00000008u);
    return 0x00000000u;
}
