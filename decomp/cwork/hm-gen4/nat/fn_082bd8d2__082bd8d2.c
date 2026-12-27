/*
 * fn_082bd8d2 — S865 CM4 image, flash 0x082BD8D2, 972 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend) from
 * the original:
 *   0x082bd8d2  ldrb r3, [r4, #1]
 *   0x082bd8d4  lsls r1, r3, #0x1e
 *   0x082bd8d6  bpl #0x82bd8f4
 *   0x082bd8d8  movs r4, #1
 *   0x082bd8da  movs r2, #0xd
 *   0x082bd8dc  mov r1, r5
 *   0x082bd8de  mov r0, r8
 *   0x082bd8e0  strb.w r4, [r6, #0x256]
 *   0x082bd8e4  bl #0x82d32dc
 *   0x082bd8e8  ldr r0, [r7]
 *   0x082bd8ea  bl #0x82bb994
 *   0x082bd8ee  movs r3, #3
 *   0x082bd8f0  strb r3, [r5]
 *   0x082bd8f2  b #0x82bd816
 *   0x082bd8f4  movs r3, #3
 *   0x082bd8f6  strb r3, [r5]
 *   0x082bd8f8  b #0x82bd7f8
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082bb994(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d32dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb994(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d32dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082bd8d2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v4 = 0;
    uint32_t t1;
    uint32_t v5 = 0;
    uint32_t v5 = 0;
    uint32_t v8 = 0;
    uint32_t v6 = 0;
    uint32_t m2;
    uint32_t m3;
    uint32_t m4;
    uint32_t c5;
    uint32_t v7 = 0;
    uint32_t t6;
    uint32_t c7;
    t1 = *(uint8_t *)(((uint8_t *)(uintptr_t)v4 + 1));
    if ((int32_t)(t1 << 30) >= 0) {
        *(uint8_t *)(((uint8_t *)(uintptr_t)v5)) = (uint8_t)0x00000003u;
        return a0;
    }
    *(uint8_t *)(((uint8_t *)(uintptr_t)v6 + 598)) = (uint8_t)0x00000001u;
    m2 = v5;
    m3 = 0x0000000Du;
    m4 = t1;
    c5 = ext_082d32dc(v8, m2, m3, m4);
    t6 = *(uint32_t *)(((uint8_t *)(uintptr_t)v7));
    c7 = ext_082bb994(t6, m2, m3, m4);
    *(uint8_t *)(((uint8_t *)(uintptr_t)v5)) = (uint8_t)0x00000003u;
    return c7;
}
