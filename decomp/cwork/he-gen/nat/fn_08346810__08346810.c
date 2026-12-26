/*
 * fn_08346810 — S865 CM4 image, flash 0x08346810, 18 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend) from
 * the original:
 *   0x08346810  push {r4, lr}
 *   0x08346812  ldr r0, [pc, #0x10]
 *   0x08346814  mov r4, lr
 *   0x08346816  bl #0x8346f84
 *   0x0834681a  cbz r0, #0x8346820
 *   0x0834681c  str r4, [r0, #-0x8]
 *   0x08346820  pop {r4, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08346f84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08346f84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08346810(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t m1;
    uint32_t c2;
    m1 = 0x14241AC0u;
    c2 = ext_08346f84(m1, a1, a2, a3);
    if (c2 == 0) {
        return c2;
    }
    *(uint32_t *)(((uint8_t *)(uintptr_t)c2 + -8)) = (uint32_t)0;
    return c2;
}
