/*
 * func_081ff3cc — S865 CM4 image, flash 0x081FF3CC, 316 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x081ff3cc  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x081ff3d0  sub sp, #0x28
 *   0x081ff3d2  movs r3, #0
 *   0x081ff3d4  str r3, [sp, #0x18]
 *   0x081ff3d6  strh.w r3, [sp, #0x1c]
 *   0x081ff3da  mov r5, r0
 *   0x081ff3dc  cbnz r0, #0x81ff3f0
 *   0x081ff3de  ldr r1, [pc, #0x128]
 *   0x081ff3e0  mov r2, r0
 *   0x081ff3e2  ldr r0, [pc, #0x128]
 *   0x081ff3e4  bl #0x8309260
 *   0x081ff3e8  ldr r0, [pc, #0x124]
 *   0x081ff3ea  add sp, #0x28
 *   0x081ff3ec  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x081ff3f0  movs r2, #6
 *   0x081ff3f2  mov r1, r0
 *   0x081ff3f4  add r0, sp, #0x18
 *   0x081ff3f6  bl #0x820c214
 *   0x081ff3fa  mov r2, r0
 *   0x081ff3fc  cbnz r0, #0x81ff402
 *   0x081ff3fe  ldr r1, [pc, #0x114]
 *   0x081ff400  b #0x81ff3e2
 *   0x081ff402  ldr r3, [r5, #8]
 *   0x081ff404  str r3, [sp, #0x14]
 *   0x081ff406  ldrb r3, [r5]
 *   0x081ff408  str r3, [sp, #0x10]
 *   0x081ff40a  ldrb r3, [r5, #1]
 *   0x081ff40c  str r3, [sp, #0xc]
 *   0x081ff40e  ldrb r3, [r5, #2]
 *   0x081ff410  str r3, [sp, #8]
 *   0x081ff412  ldrb r3, [r5, #3]
 *   0x081ff414  str r3, [sp, #4]
 *   0x081ff416  ldrb r3, [r5, #4]
 *   0x081ff418  str r3, [sp]
 *   0x081ff41a  ldrb r3, [r5, #5]
 *   0x081ff41c  ldr r1, [pc, #0xf8]
 *   0x081ff41e  ldr r0, [pc, #0xec]
 *   0x081ff420  movs r2, #7
 *   0x081ff422  bl #0x8309260
 *   0x081ff426  ldr r3, [pc, #0xf4]
 *   0x081ff428  ldr r0, [r3]
 *   0x081ff42a  str r0, [sp, #0x20]
 *   0x081ff42c  ldrh r3, [r3, #4]
 *   0x081ff42e  strh.w r3, [sp, #0x24]
 *   0x081ff432  movs r2, #6
 *   0x081ff434  add r1, sp, #0x20
 *   0x081ff436  mov r0, r5
 *   0x081ff438  bl #0x820c214
 *   0x081ff43c  cbz r0, #0x81ff458
 *   0x081ff43e  mov r1, r5
 *   0x081ff440  movs r0, #1
 *   0x081ff442  bl #0x81fed7c
 *   0x081ff446  mov r4, r0
 *   0x081ff448  cbnz r0, #0x81ff45a
 *   0x081ff44a  mov r2, r0
 *   0x081ff44c  ldr r1, [pc, #0xd0]
 *   0x081ff44e  ldr r0, [pc, #0xbc]
 *   0x081ff450  bl #0x8309260
 *   0x081ff454  ldr r0, [pc, #0xcc]
 *   0x081ff456  b #0x81ff3ea
 *   0x081ff458  mov r4, r0
 *   0x081ff45a  bl #0x820c25e
 *   0x081ff45e  ldr.w r8, [pc, #0xd8]
 *   0x081ff462  ldr.w sb, [pc, #0xcc]
 *   0x081ff466  movs r6, #0
 *   0x081ff468  mov.w sl, #0x34
 *   0x081ff46c  ldr.w r3, [r8]
 *   0x081ff470  ldrb r3, [r3]
 *   0x081ff472  adds r3, #1
 *   0x081ff474  cmp r3, r6
 *   0x081ff476  bls #0x81ff4d2
 *   0x081ff478  cbz r6, #0x81ff486
 *   0x081ff47a  ldr.w r4, [sb]
 *   0x081ff47e  mul r0, sl, r6
 *   0x081ff482  adds r0, #0x78
 *   0x081ff484  add r4, r0
 *   0x081ff486  cbnz r4, #0x81ff48c
 *   0x081ff488  adds r6, #1
 *   0x081ff48a  b #0x81ff46c
 *   0x081ff48c  ldrb r3, [r4, #0x12]
 *   0x081ff48e  cmp r3, #0
 *   0x081ff490  beq #0x81ff488
 *   0x081ff492  ldr r3, [r5, #8]
 *   0x081ff494  adds r3, #1
 *   0x081ff496  ittt eq
 *   0x081ff498  ldrb.w r3, [r4, #0x24]
 *   0x081ff49c  orr r3, r3, #8
 *   0x081ff4a0  strb.w r3, [r4, #0x24]
 *   0x081ff4a4  mov r0, r4
 *   0x081ff4a6  ldr r7, [r5, #8]
 *   0x081ff4a8  bl #0x81febb0
 *   0x081ff4ac  ldr r3, [r4, #0x2c]
 *   0x081ff4ae  ldr r2, [r4, #0x20]
 *   0x081ff4b0  ldr r1, [r4, #0x1c]
 *   0x081ff4b2  bic.w r3, r3, r7
 *   0x081ff4b6  str r3, [r4, #0x2c]
 *   0x081ff4b8  ldr r3, [r4, #0x18]
 *   0x081ff4ba  orrs r3, r2
 *   0x081ff4bc  bic.w r3, r3, r1
 *   0x081ff4c0  ldr r2, [r4, #0x30]
 *   0x081ff4c2  ands r3, r7
 *   0x081ff4c4  orrs r3, r2
 *   0x081ff4c6  str r3, [r4, #0x30]
 *   0x081ff4c8  mov r0, r4
 *   0x081ff4ca  bl #0x81febb0
 *   0x081ff4ce  cmp r6, #0
 *   0x081ff4d0  bne #0x81ff488
 *   0x081ff4d2  movs r3, #0
 *   0x081ff4d4  ldr r2, [pc, #0x50]
 *   0x081ff4d6  ldr r0, [pc, #0x54]
 *   0x081ff4d8  movs r1, #1
 *   0x081ff4da  bl #0x82011d4
 *   0x081ff4de  bl #0x820c262
 *   0x081ff4e2  ldr r3, [pc, #0x4c]
 *   0x081ff4e4  ldr r4, [r3]
 *   0x081ff4e6  cbnz r4, #0x81ff4f6
 *   0x081ff4e8  ldr r1, [pc, #0x48]
 *   0x081ff4ea  ldr r0, [pc, #0x20]
 *   0x081ff4ec  mov r2, r4
 *   0x081ff4ee  bl #0x8309260
 *   0x081ff4f2  movs r0, #0
 *   0x081ff4f4  b #0x81ff3ea
 *   0x081ff4f6  ldr r3, [r4, #8]
 *   0x081ff4f8  cmp r3, #0
 *   0x081ff4fa  bne #0x81ff4f2
 *   0x081ff4fc  ldr r3, [r4, #0xc]
 *   0x081ff4fe  ldr r0, [pc, #0x24]
 *   0x081ff500  cmp r3, #0
 *   0x081ff502  it ne
 *   0x081ff504  movs r0, #0
 *   0x081ff506  b #0x81ff3ea
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081febb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fed7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082011d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c25e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c262(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081ff3cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ff3cc;
L081ff3cc:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    *(volatile uint16_t *)((_frame + 980)) = (uint16_t)r3;
    r5 = r0;
    if (r0 != 0) goto L081ff3f0;
L081ff3de:
    r1 = 0x0605FBC5u;
    r2 = r0;
L081ff3e2:
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0xF8200002u;
L081ff3ea:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ff3f0:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L081ff402;
L081ff3fe:
    r1 = 0x0605FC02u;
    goto L081ff3e2;
L081ff402:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r1 = 0x0605FC42u;
    r0 = 0x08338C50u;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x0832E6A6u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000020u;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 == 0) goto L081ff458;
L081ff43e:
    r1 = r5;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L081ff45a;
L081ff44a:
    r2 = r0;
    r1 = 0x0605FCB2u;
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0xF820000Du;
    goto L081ff3ea;
L081ff458:
    r4 = r0;
L081ff45a:
    r0 = ext_0820c25e(r0, r1, r2, r3);
    r8 = 0x14231F4Cu;
    r9 = 0x14231F50u;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = 0x00000034u;
L081ff46c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081ff4d2;
L081ff478:
    if (r6 == 0) goto L081ff486;
L081ff47a:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    r0 = r10 * r6;
    { uint64_t _s = (uint64_t)(r0) + (0x00000078u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000078u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r4 = r4 + r0;
L081ff486:
    if (r4 != 0) goto L081ff48c;
L081ff488:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L081ff46c;
L081ff48c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ff488;
L081ff492:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfZ) {
        r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    }
    if (_itfZ) {
        r3 = (r3 | 0x00000008u);
    }
    if (_itfZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint8_t)r3;
    }
    r0 = r4;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r0 = ext_081febb0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r3 = (r3 & ~r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~r1);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r3 = (r3 & r7);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_081febb0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ff488;
L081ff4d2:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x08200391u;
    r0 = 0x88040001u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082011d4(r0, r1, r2, r3);
    r0 = ext_0820c262(r0, r1, r2, r3);
    r3 = 0x14231F50u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r4 != 0) goto L081ff4f6;
L081ff4e8:
    r1 = 0x0605FCF2u;
    r0 = 0x08338C50u;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
L081ff4f2:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ff3ea;
L081ff4f6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ff4f2;
L081ff4fc:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = 0xF820000Du;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfZ) {
        r0 = 0x00000000u;
        _res = r0;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    goto L081ff3ea;
    return r0;
}
