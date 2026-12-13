/*
 * func_0828b074 — S865 CM4 image, flash 0x0828B074, 36 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x0828b074  push {r3, r4, r5, lr}
 *   0x0828b076  ldr r5, [pc, #0x20]
 *   0x0828b078  ldrb r3, [r5]
 *   0x0828b07a  cmp r3, r0
 *   0x0828b07c  mov r4, r0
 *   0x0828b07e  beq #0x828b096
 *   0x0828b080  mov r3, r0
 *   0x0828b082  ldr r1, [pc, #0x18]
 *   0x0828b084  ldr r0, [pc, #0x18]
 *   0x0828b086  movs r2, #1
 *   0x0828b088  bl #0x81fc2e4
 *   0x0828b08c  strb r4, [r5]
 *   0x0828b08e  pop.w {r3, r4, r5, lr}
 *   0x0828b092  b.w #0x8284dc0
 *   0x0828b096  pop {r3, r4, r5, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0828b074(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t1;
    uint32_t c2;
    t1 = *(uint8_t *)(((uint8_t *)(uintptr_t)0x14208782u));
    if (t1 == a0) {
        return a0;
    }
    c2 = ext_081fc2e4(0x0832D44Fu, 0x0603020Bu, 0x00000001u, a0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x14208782u)) = (uint8_t)a0;
    return c2;
}
