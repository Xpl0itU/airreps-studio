/*
 * func_08272104 — S865 CM4 image, flash 0x08272104, 34 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x08272104  push {r4, r5, r6, lr}
 *   0x08272106  mov r4, r0
 *   0x08272108  mov r5, r1
 *   0x0827210a  mov r6, r2
 *   0x0827210c  bl #0x8234638
 *   0x08272110  ldr r3, [pc, #0x14]
 *   0x08272112  cmp r0, r3
 *   0x08272114  bne #0x8272124
 *   0x08272116  mov r2, r6
 *   0x08272118  mov r1, r5
 *   0x0827211a  mov r0, r4
 *   0x0827211c  pop.w {r4, r5, r6, lr}
 *   0x08272120  b.w #0x81fd558
 *   0x08272124  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08234638(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08272104(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c1;
    c1 = ext_08234638(a0, a1, a2, a3);
    if (c1 != 0x03FFFFF5u) {
        return c1;
    }
    return a0;
}
