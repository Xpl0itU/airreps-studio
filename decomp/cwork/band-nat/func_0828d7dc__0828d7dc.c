/*
 * func_0828d7dc — S865 CM4 image, flash 0x0828D7DC, 36 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x0828d7dc  push {r4, lr}
 *   0x0828d7de  mov r3, r0
 *   0x0828d7e0  mov r4, r0
 *   0x0828d7e2  ldr r1, [pc, #0x1c]
 *   0x0828d7e4  ldr r0, [pc, #0x1c]
 *   0x0828d7e6  movs r2, #1
 *   0x0828d7e8  bl #0x81fc310
 *   0x0828d7ec  cbz r4, #0x828d7fe
 *   0x0828d7ee  mov r1, r4
 *   0x0828d7f0  ldr r2, [pc, #0x14]
 *   0x0828d7f2  pop.w {r4, lr}
 *   0x0828d7f6  movs r3, #0x5f
 *   0x0828d7f8  movs r0, #7
 *   0x0828d7fa  b.w #0x828298c
 *   0x0828d7fe  pop {r4, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0828d7dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c1;
    c1 = ext_081fc310(0x0830F7CEu, 0x06036496u, 0x00000001u, a0);
    if (a0 == 0) {
        return c1;
    }
    return 0x00000007u;
}
