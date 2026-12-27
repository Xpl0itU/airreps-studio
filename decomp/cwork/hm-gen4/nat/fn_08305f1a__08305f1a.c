/*
 * fn_08305f1a — S865 CM4 image, flash 0x08305F1A, 168 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend) from
 * the original:
 *   0x08305f1a  ldr r3, [r4]
 *   0x08305f1c  orr r3, r3, #0x20
 *   0x08305f20  str r3, [r4]
 *   0x08305f22  movs r3, #0x78
 *   0x08305f24  ldr r0, [pc, #0xa0]
 *   0x08305f26  strb.w r3, [r4, #0x45]
 *   0x08305f2a  b #0x8305ef4
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08305f1a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v4 = 0;
    uint32_t t1;
    t1 = *(uint32_t *)(((uint8_t *)(uintptr_t)v4));
    *(uint32_t *)(((uint8_t *)(uintptr_t)v4)) = (uint32_t)(t1 | 0x00000020u);
    *(uint8_t *)(((uint8_t *)(uintptr_t)v4 + 69)) = (uint8_t)0x00000078u;
    return 0x083386E5u;
}
