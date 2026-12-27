/*
 * fn_081d9f4c — S865 CM4 image, flash 0x081D9F4C, 276 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend) from
 * the original:
 *   0x081d9f4c  add.w r3, r5, r4, lsl #2
 *   0x081d9f50  movs r0, #0xb
 *   0x081d9f52  ldr r3, [r3, #4]
 *   0x081d9f54  cmp r3, #0
 *   0x081d9f56  beq.w #0x81d9dde
 *   0x081d9f5a  blx r3
 *   0x081d9f5c  b #0x81d9d16
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d9f4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v5 = 0;
    uint32_t v4 = 0;
    uint32_t t1;
    uint32_t c2;
    t1 = *(uint32_t *)(((uint8_t *)(uintptr_t)(v5 + (v4 << 2)) + 4));
    c2 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)t1)(0x0000000Bu, a1, a2, t1);
    return c2;
}
