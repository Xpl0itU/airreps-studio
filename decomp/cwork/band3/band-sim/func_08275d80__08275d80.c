/*
 * func_08275d80 — S865 CM4 image, flash 0x08275D80, 308 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x08275d80  push {r0, r1, r2, r4, r5, r6, r7, lr}
 *   0x08275d82  mov r6, r0
 *   0x08275d84  mov r5, r1
 *   0x08275d86  bl #0x8297764
 *   0x08275d8a  mov r0, r6
 *   0x08275d8c  bl #0x8275274
 *   0x08275d90  mov r4, r0
 *   0x08275d92  orr r0, r6, #0x10000000
 *   0x08275d96  orr r0, r0, #0xe0000
 *   0x08275d9a  bl #0x8282b50
 *   0x08275d9e  cbnz r4, #0x8275df0
 *   0x08275da0  mov r0, r6
 *   0x08275da2  bl #0x8274ef8
 *   0x08275da6  mov r4, r0
 *   0x08275da8  cbz r0, #0x8275dde
 *   0x08275daa  ldrb r3, [r0, #7]
 *   0x08275dac  cmp r3, #1
 *   0x08275dae  bne #0x8275dcc
 *   0x08275db0  ldr r3, [r0]
 *   0x08275db2  ldrb r2, [r3, #0x19]
 *   0x08275db4  cbz r2, #0x8275dc6
 *   0x08275db6  movs r1, #4
 *   0x08275db8  strd r2, r1, [sp]
 *   0x08275dbc  ldr r0, [pc, #0xf4]
 *   0x08275dbe  ldr r1, [pc, #0xf8]
 *   0x08275dc0  movs r2, #3
 *   0x08275dc2  bl #0x81fc33c
 *   0x08275dc6  ldr r3, [r4]
 *   0x08275dc8  movs r2, #4
 *   0x08275dca  strb r2, [r3, #0x19]
 *   0x08275dcc  mov r0, r4
 *   0x08275dce  movs r1, #3
 *   0x08275dd0  bl #0x82755bc
 *   0x08275dd4  bl #0x8275c34
 *   0x08275dd8  movs r0, #0
 *   0x08275dda  add sp, #0xc
 *   0x08275ddc  pop {r4, r5, r6, r7, pc}
 *   0x08275dde  ldr r0, [pc, #0xd4]
 *   0x08275de0  ldr r1, [pc, #0xd8]
 *   0x08275de2  str r5, [sp]
 *   0x08275de4  mov r3, r6
 *   0x08275de6  movs r2, #2
 *   0x08275de8  bl #0x81fc33c
 *   0x08275dec  ldr r0, [pc, #0xd0]
 *   0x08275dee  b #0x8275dda
 *   0x08275df0  ldr r1, [pc, #0xd0]
 *   0x08275df2  ldr r0, [pc, #0xc0]
 *   0x08275df4  mov r3, r5
 *   0x08275df6  movs r2, #1
 *   0x08275df8  bl #0x81fc33c
 *   0x08275dfc  ldrb r7, [r4, #0x19]
 *   0x08275dfe  cbz r7, #0x8275e08
 *   0x08275e00  mov r0, r4
 *   0x08275e02  bl #0x82750e0
 *   0x08275e06  movs r7, #1
 *   0x08275e08  ldr r6, [pc, #0xbc]
 *   0x08275e0a  ldr.w r3, [r6, #0x18c]
 *   0x08275e0e  cmp r3, r4
 *   0x08275e10  bne #0x8275e18
 *   0x08275e12  mov r0, r4
 *   0x08275e14  bl #0x827801c
 *   0x08275e18  ldr r1, [r4, #0x2c]
 *   0x08275e1a  movs r3, #4
 *   0x08275e1c  strh r3, [r4, #0x14]
 *   0x08275e1e  cbz r1, #0x8275e2e
 *   0x08275e20  ldr r2, [pc, #0xa8]
 *   0x08275e22  mov.w r3, #0x448
 *   0x08275e26  subs r1, #0x13
 *   0x08275e28  movs r0, #1
 *   0x08275e2a  bl #0x82824b0
 *   0x08275e2e  movs r1, #2
 *   0x08275e30  add.w r0, r4, #8
 *   0x08275e34  bl #0x826bd08
 *   0x08275e38  mov r1, r5
 *   0x08275e3a  mov r0, r4
 *   0x08275e3c  bl #0x827a8a0
 *   0x08275e40  mov r1, r5
 *   0x08275e42  mov r0, r4
 *   0x08275e44  bl #0x827a830
 *   0x08275e48  cbz r7, #0x8275e4e
 *   0x08275e4a  bl #0x8275c34
 *   0x08275e4e  ldr r3, [pc, #0x80]
 *   0x08275e50  ldr r2, [r3]
 *   0x08275e52  cmp r2, r4
 *   0x08275e54  it eq
 *   0x08275e56  movs r2, #0
 *   0x08275e58  mov r1, r5
 *   0x08275e5a  mov r0, r4
 *   0x08275e5c  it eq
 *   0x08275e5e  str r2, [r3]
 *   0x08275e60  bl #0x82756cc
 *   0x08275e64  ldr.w r3, [r6, #0x174]
 *   0x08275e68  cmp r3, r4
 *   0x08275e6a  bne #0x8275ea4
 *   0x08275e6c  ldr r0, [pc, #0x64]
 *   0x08275e6e  movs r2, #0xc
 *   0x08275e70  movs r1, #0
 *   0x08275e72  bl #0x828380c
 *   0x08275e76  movs r5, #0
 *   0x08275e78  ldrh r3, [r4, #0x16]
 *   0x08275e7a  strh r5, [r4, #0x14]
 *   0x08275e7c  movs r2, #6
 *   0x08275e7e  add.w r1, r4, #0x23
 *   0x08275e82  ldr r0, [pc, #0x54]
 *   0x08275e84  strh.w r3, [r6, #0x1ca]
 *   0x08275e88  bl #0x8309de0
 *   0x08275e8c  ldrh r0, [r4, #0x16]
 *   0x08275e8e  orr r0, r0, #0x10000000
 *   0x08275e92  orr r0, r0, #0xf0000
 *   0x08275e96  bl #0x8282b50
 *   0x08275e9a  mov r0, r4
 *   0x08275e9c  bl #0x827502c
 *   0x08275ea0  mov r0, r5
 *   0x08275ea2  b #0x8275dda
 *   0x08275ea4  ldr.w r3, [r6, #0x180]
 *   0x08275ea8  cmp r3, r4
 *   0x08275eaa  bne #0x8275e76
 *   0x08275eac  ldr r0, [pc, #0x2c]
 *   0x08275eae  movs r2, #0xc
 *   0x08275eb0  movs r1, #0
 *   0x08275eb2  b #0x8275e72
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bd08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08274ef8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827502c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082750e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275274(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082755bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082756cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275c34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827801c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a8a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08297764(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08275d80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;
    uint32_t r8 = 0;
    uint32_t r9 = 0;
    uint32_t r10 = 0;
    uint32_t r11 = 0;
    uint32_t r12 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int _itfN = 0, _itfZ = 0, _itfC = 0, _itfV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08275d80;
L08275d80:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r5 = r1;
    r0 = ext_08297764(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_08275274(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r6 | 0x10000000u);
    r0 = (r0 | 0x000E0000u);
    r0 = ext_08282b50(r0, r1, r2, r3);
    if (r4 != 0) goto L08275df0;
L08275da0:
    r0 = r6;
    r0 = ext_08274ef8(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08275dde;
L08275daa:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 7));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08275dcc;
L08275db0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 25));
    if (r2 == 0) goto L08275dc6;
L08275db6:
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r1;
    r0 = 0x0830F803u;
    r1 = 0x0604BB47u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
L08275dc6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 25)) = (uint8_t)r2;
L08275dcc:
    r0 = r4;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082755bc(r0, r1, r2, r3);
    r0 = ext_08275c34(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08275dda:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08275dde:
    r0 = 0x0830F803u;
    r1 = 0x0604BAE3u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r5;
    r3 = r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r0 = 0x10000004u;
    goto L08275dda;
L08275df0:
    r1 = 0x0604BAA8u;
    r0 = 0x0830F803u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    if (r7 == 0) goto L08275e08;
L08275e00:
    r0 = r4;
    r0 = ext_082750e0(r0, r1, r2, r3);
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08275e08:
    r6 = 0x14241518u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 396));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08275e18;
L08275e12:
    r0 = r4;
    r0 = ext_0827801c(r0, r1, r2, r3);
L08275e18:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    if (r1 == 0) goto L08275e2e;
L08275e20:
    r2 = 0x0832C5F9u;
    r3 = 0x00000448u;
    { int64_t _d = (int64_t)(r1) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000013u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
L08275e2e:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000008u;
    r0 = ext_0826bd08(r0, r1, r2, r3);
    r1 = r5;
    r0 = r4;
    r0 = ext_0827a8a0(r0, r1, r2, r3);
    r1 = r5;
    r0 = r4;
    r0 = ext_0827a830(r0, r1, r2, r3);
    if (r7 == 0) goto L08275e4e;
L08275e4a:
    r0 = ext_08275c34(r0, r1, r2, r3);
L08275e4e:
    r3 = 0x1424143Cu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfZ) {
        r2 = 0x00000000u;
        _res = r2;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    r1 = r5;
    r0 = r4;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    }
    r0 = ext_082756cc(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 372));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08275ea4;
L08275e6c:
    r0 = 0x1424168Cu;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08275e72:
    r0 = ext_0828380c(r0, r1, r2, r3);
L08275e76:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r5;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x00000023u;
    r0 = 0x142416DCu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 458)) = (uint16_t)r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r0 = (r0 | 0x10000000u);
    r0 = (r0 | 0x000F0000u);
    r0 = ext_08282b50(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0827502c(r0, r1, r2, r3);
    r0 = r5;
    goto L08275dda;
L08275ea4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 384));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08275e76;
L08275eac:
    r0 = 0x14241698u;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08275e72;
    return r0;
}
