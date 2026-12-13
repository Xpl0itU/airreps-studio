/*
 * func_08273b50 — S865 CM4 image, flash 0x08273B50, 96 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x08273b50  push {r3, r4, r5, lr}
 *   0x08273b52  ldr r1, [pc, #0x5c]
 *   0x08273b54  mov r3, r0
 *   0x08273b56  mov r4, r0
 *   0x08273b58  movs r2, #1
 *   0x08273b5a  ldr r0, [pc, #0x58]
 *   0x08273b5c  bl #0x81fc2e4
 *   0x08273b60  ldr r1, [pc, #0x54]
 *   0x08273b62  ldr r0, [pc, #0x58]
 *   0x08273b64  orr r2, r4, #0x100
 *   0x08273b68  bl #0x8281ef2
 *   0x08273b6c  mov r5, r0
 *   0x08273b6e  cbnz r0, #0x8273b7e
 *   0x08273b70  ldr r2, [pc, #0x4c]
 *   0x08273b72  movw r3, #0x282
 *   0x08273b76  add.w r1, r2, #0x4d
 *   0x08273b7a  bl #0x81fc7fc
 *   0x08273b7e  movs r1, #0
 *   0x08273b80  mov r0, r5
 *   0x08273b82  bl #0x8281eba
 *   0x08273b86  mov.w r3, #0x284
 *   0x08273b8a  mov r1, r0
 *   0x08273b8c  ldr r2, [pc, #0x34]
 *   0x08273b8e  movs r0, #0x11
 *   0x08273b90  bl #0x828298c
 *   0x08273b94  ldr r3, [pc, #0x30]
 *   0x08273b96  add.w r3, r3, r4, lsr #3
 *   0x08273b9a  movs r0, #1
 *   0x08273b9c  and r4, r4, #7
 *   0x08273ba0  lsls r0, r4
 *   0x08273ba2  ldrb.w r4, [r3, #0x13c]
 *   0x08273ba6  bic.w r4, r4, r0
 *   0x08273baa  strb.w r4, [r3, #0x13c]
 *   0x08273bae  pop {r3, r4, r5, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281eba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828298c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08273b50(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t m1;
    uint32_t m2;
    uint32_t m3;
    uint32_t c4;
    uint32_t m5;
    uint32_t m6;
    uint32_t m7;
    uint32_t c8;
    uint32_t m9;
    uint32_t m10;
    uint32_t c11;
    uint32_t m12;
    uint32_t c13;
    uint32_t t14;
    uint32_t m15;
    uint32_t m16;
    uint32_t m17;
    uint32_t c18;
    uint32_t m19;
    uint32_t m20;
    uint32_t c21;
    uint32_t m22;
    uint32_t c23;
    uint32_t t24;
    m1 = 0x0830F803u;
    m2 = 0x060489D7u;
    m3 = 0x00000001u;
    c4 = ext_081fc2e4(m1, m2, m3, a0);
    m5 = 0x14241650u;
    m6 = 0x08273871u;
    m7 = (a0 | 0x00000100u);
    c8 = ext_08281ef2(m5, m6, m7, a3);
    if (c8 != 0) {
        m9 = c8;
        m10 = 0x00000000u;
        c11 = ext_08281eba(m9, m10, m7, a3);
        m12 = 0x00000011u;
        c13 = ext_0828298c(m12, c11, 0x0832C4D9u, 0x00000284u);
        t14 = *(uint8_t *)(((uint8_t *)(uintptr_t)(0x14241518u + (a0 >> 3)) + 316));
        *(uint8_t *)(((uint8_t *)(uintptr_t)(0x14241518u + (a0 >> 3)) + 316)) = (uint8_t)(t14 & ~(0x00000001u << ((a0 & 0x00000007u) & 31u)));
        return (0x00000001u << ((a0 & 0x00000007u) & 31u));
    }
    m15 = c8;
    m16 = (0x060D6F2Bu + 0x0000004Du);
    m17 = 0x060D6F2Bu;
    c18 = ext_081fc7fc(m15, m16, m17, 0x0282u);
    m19 = c8;
    m20 = 0x00000000u;
    c21 = ext_08281eba(m19, m20, m17, a3);
    m22 = 0x00000011u;
    c23 = ext_0828298c(m22, c21, 0x0832C4D9u, 0x00000284u);
    t24 = *(uint8_t *)(((uint8_t *)(uintptr_t)(0x14241518u + (a0 >> 3)) + 316));
    *(uint8_t *)(((uint8_t *)(uintptr_t)(0x14241518u + (a0 >> 3)) + 316)) = (uint8_t)(t24 & ~(0x00000001u << ((a0 & 0x00000007u) & 31u)));
    return (0x00000001u << ((a0 & 0x00000007u) & 31u));
}
