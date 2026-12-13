/*
 * func_0828d230 — S865 CM4 image, flash 0x0828D230, 36 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x0828d230  push {r3, r4, r5, lr}
 *   0x0828d232  ldr r5, [pc, #0x20]
 *   0x0828d234  ldrb r3, [r5]
 *   0x0828d236  cmp r3, r0
 *   0x0828d238  mov r4, r0
 *   0x0828d23a  beq #0x828d252
 *   0x0828d23c  mov r3, r0
 *   0x0828d23e  ldr r1, [pc, #0x18]
 *   0x0828d240  ldr r0, [pc, #0x18]
 *   0x0828d242  movs r2, #1
 *   0x0828d244  bl #0x81fc2e4
 *   0x0828d248  strb r4, [r5]
 *   0x0828d24a  pop.w {r3, r4, r5, lr}
 *   0x0828d24e  b.w #0x8284dc0
 *   0x0828d252  pop {r3, r4, r5, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0828d230(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t1;
    uint32_t c2;
    t1 = *(uint8_t *)(((uint8_t *)(uintptr_t)0x14208786u));
    if (t1 == a0) {
        return a0;
    }
    c2 = ext_081fc2e4(0x0832DCA7u, 0x0602E2C0u, 0x00000001u, a0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x14208786u)) = (uint8_t)a0;
    return c2;
}
