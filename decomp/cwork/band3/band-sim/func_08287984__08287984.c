/*
 * func_08287984 — S865 CM4 image, flash 0x08287984, 272 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x08287984  push {r4, r5, r6, lr}
 *   0x08287986  mov r5, r0
 *   0x08287988  sub sp, #0x28
 *   0x0828798a  mov r4, r1
 *   0x0828798c  cbnz r1, #0x828799c
 *   0x0828798e  ldr r2, [pc, #0x104]
 *   0x08287990  movs r3, #0xb1
 *   0x08287992  add.w r1, r2, #0x50
 *   0x08287996  mov r0, r4
 *   0x08287998  bl #0x81fc7fc
 *   0x0828799c  ldr r1, [pc, #0xf8]
 *   0x0828799e  ldr r0, [pc, #0xfc]
 *   0x082879a0  mov r3, r5
 *   0x082879a2  movs r2, #1
 *   0x082879a4  bl #0x81fc310
 *   0x082879a8  cmp r5, #0x40
 *   0x082879aa  bne #0x82879d8
 *   0x082879ac  ldr r4, [r4]
 *   0x082879ae  cbnz r4, #0x82879be
 *   0x082879b0  ldr r2, [pc, #0xec]
 *   0x082879b2  movs r3, #0xb5
 *   0x082879b4  add.w r1, r2, #0x50
 *   0x082879b8  mov r0, r4
 *   0x082879ba  bl #0x81fc7fc
 *   0x082879be  movs r3, #0
 *   0x082879c0  mov r0, r4
 *   0x082879c2  strd r3, r3, [sp, #0x20]
 *   0x082879c6  str r4, [sp, #0x1c]
 *   0x082879c8  bl #0x82867b0
 *   0x082879cc  ldr r3, [r4, #0xc]
 *   0x082879ce  add r1, sp, #0x1c
 *   0x082879d0  movs r0, #7
 *   0x082879d2  blx r3
 *   0x082879d4  add sp, #0x28
 *   0x082879d6  pop {r4, r5, r6, pc}
 *   0x082879d8  cmp r5, #0x20
 *   0x082879da  bne #0x8287a78
 *   0x082879dc  ldr r5, [r4]
 *   0x082879de  cbnz r5, #0x82879ee
 *   0x082879e0  ldr r2, [pc, #0xc0]
 *   0x082879e2  movs r3, #0xbe
 *   0x082879e4  add.w r1, r2, #0x50
 *   0x082879e8  mov r0, r5
 *   0x082879ea  bl #0x81fc7fc
 *   0x082879ee  ldr r0, [r4, #4]
 *   0x082879f0  bl #0x8286ad4
 *   0x082879f4  mov r6, r0
 *   0x082879f6  cbnz r0, #0x8287a04
 *   0x082879f8  ldr r2, [pc, #0xac]
 *   0x082879fa  movs r3, #0xc0
 *   0x082879fc  add.w r1, r2, #0x50
 *   0x08287a00  bl #0x81fc7fc
 *   0x08287a04  ldr r1, [pc, #0xa4]
 *   0x08287a06  ldr r0, [pc, #0x94]
 *   0x08287a08  str r6, [sp]
 *   0x08287a0a  mov r3, r5
 *   0x08287a0c  movs r2, #2
 *   0x08287a0e  bl #0x81fc310
 *   0x08287a12  mov r0, r5
 *   0x08287a14  str r6, [r5, #0x10]
 *   0x08287a16  bl #0x82864fc
 *   0x08287a1a  ldr r0, [r4, #8]
 *   0x08287a1c  str r0, [r5, #0xc]
 *   0x08287a1e  cbnz r0, #0x8287a2c
 *   0x08287a20  ldr r2, [pc, #0x8c]
 *   0x08287a22  movs r3, #0xc5
 *   0x08287a24  add.w r1, r2, #0x50
 *   0x08287a28  bl #0x81fc7fc
 *   0x08287a2c  ldr r4, [r4, #0xc]
 *   0x08287a2e  cbnz r4, #0x8287a3e
 *   0x08287a30  ldr r2, [pc, #0x80]
 *   0x08287a32  movs r3, #0xc7
 *   0x08287a34  add.w r1, r2, #0x50
 *   0x08287a38  mov r0, r4
 *   0x08287a3a  bl #0x81fc7fc
 *   0x08287a3e  ldrb r2, [r4, #6]
 *   0x08287a40  ldrh r3, [r4]
 *   0x08287a42  str r2, [sp, #0x10]
 *   0x08287a44  ldrb r2, [r4, #5]
 *   0x08287a46  str r2, [sp, #0xc]
 *   0x08287a48  ldrb r2, [r4, #4]
 *   0x08287a4a  str r2, [sp, #8]
 *   0x08287a4c  ldrb r2, [r4, #3]
 *   0x08287a4e  str r2, [sp, #4]
 *   0x08287a50  ldrb r2, [r4, #2]
 *   0x08287a52  str r2, [sp]
 *   0x08287a54  ldr r1, [pc, #0x60]
 *   0x08287a56  ldr r0, [pc, #0x44]
 *   0x08287a58  movs r2, #6
 *   0x08287a5a  bl #0x81fc310
 *   0x08287a5e  ldrh r3, [r4]
 *   0x08287a60  strh r3, [r5, #0x14]
 *   0x08287a62  ldrb r3, [r4, #2]
 *   0x08287a64  strb r3, [r5, #0x16]
 *   0x08287a66  ldrb r3, [r4, #3]
 *   0x08287a68  strb r3, [r5, #0x17]
 *   0x08287a6a  ldrb r3, [r4, #4]
 *   0x08287a6c  strb r3, [r5, #0x18]
 *   0x08287a6e  ldrb r3, [r4, #5]
 *   0x08287a70  strb r3, [r5, #0x19]
 *   0x08287a72  ldrb r3, [r4, #6]
 *   0x08287a74  strb r3, [r5, #0x1a]
 *   0x08287a76  b #0x82879d4
 *   0x08287a78  mov r3, r5
 *   0x08287a7a  ldr r1, [pc, #0x40]
 *   0x08287a7c  ldr r0, [pc, #0x1c]
 *   0x08287a7e  movs r2, #1
 *   0x08287a80  bl #0x81fc33c
 *   0x08287a84  ldr r2, [pc, #0x38]
 *   0x08287a86  movs r3, #0xd4
 *   0x08287a88  add.w r1, r2, #0x50
 *   0x08287a8c  movs r0, #0
 *   0x08287a8e  bl #0x81fc7fc
 *   0x08287a92  b #0x82879d4
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082864fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082867b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08286ad4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08287984(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08287984;
L08287984:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r4 = r1;
    if (r1 != 0) goto L0828799c;
L0828798e:
    r2 = 0x060E1AF0u;
    r3 = 0x000000B1u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000050u;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0828799c:
    r1 = 0x0603A824u;
    r0 = 0x0830F7BFu;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000040u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082879d8;
L082879ac:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    if (r4 != 0) goto L082879be;
L082879b0:
    r2 = 0x060E1B66u;
    r3 = 0x000000B5u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000050u;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082879be:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    *(volatile uint32_t *)((_frame + 1000)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r4;
    r0 = ext_082867b0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000001Cu;
    r0 = 0x00000007u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L082879d4:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082879d8:
    { int64_t _d = (int64_t)(r5) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000020u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08287a78;
L082879dc:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    if (r5 != 0) goto L082879ee;
L082879e0:
    r2 = 0x060E1BD8u;
    r3 = 0x000000BEu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000050u;
    r0 = r5;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082879ee:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = ext_08286ad4(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L08287a04;
L082879f8:
    r2 = 0x060E1C4Au;
    r3 = 0x000000C0u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000050u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08287a04:
    r1 = 0x0603A7DCu;
    r0 = 0x0830F7BFu;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r6;
    r3 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint32_t)r6;
    r0 = ext_082864fc(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint32_t)r0;
    if (r0 != 0) goto L08287a2c;
L08287a20:
    r2 = 0x060E1CB8u;
    r3 = 0x000000C5u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000050u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08287a2c:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    if (r4 != 0) goto L08287a3e;
L08287a30:
    r2 = 0x060E1D35u;
    r3 = 0x000000C7u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000050u;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08287a3e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r1 = 0x0603A76Au;
    r0 = 0x0830F7BFu;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 22)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 23)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 24)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 25)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 26)) = (uint8_t)r3;
    goto L082879d4;
L08287a78:
    r3 = r5;
    r1 = 0x0603A72Fu;
    r0 = 0x0830F7BFu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r2 = 0x060E1DABu;
    r3 = 0x000000D4u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000050u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    goto L082879d4;
    return r0;
}
