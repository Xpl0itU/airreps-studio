/*
 * func_0827502c — S865 CM4 image, flash 0x0827502C, 44 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x0827502c  push {r4, lr}
 *   0x0827502e  mov r4, r0
 *   0x08275030  cbz r0, #0x8275056
 *   0x08275032  mov r1, r0
 *   0x08275034  ldr r0, [pc, #0x20]
 *   0x08275036  bl #0x8281a08
 *   0x0827503a  mov r1, r4
 *   0x0827503c  movs r0, #2
 *   0x0827503e  ldr r2, [pc, #0x1c]
 *   0x08275040  movw r3, #0x183
 *   0x08275044  bl #0x828298c
 *   0x08275048  add.w r0, r4, #8
 *   0x0827504c  movs r1, #2
 *   0x0827504e  pop.w {r4, lr}
 *   0x08275052  b.w #0x826bd08
 *   0x08275056  pop {r4, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281a08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828298c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0827502c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c1;
    uint32_t c2;
    if (a0 == 0) {
        return a0;
    }
    c1 = ext_08281a08(0x14241688u, a0, a2, a3);
    c2 = ext_0828298c(0x00000002u, a0, 0x0832C5BFu, 0x0183u);
    return (a0 + 0x00000008u);
}
