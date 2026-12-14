/*
 * func_0820cc20 — S865 CM4 image, flash 0x0820CC20, 282 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x0820cc20  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0820cc24  ldr r4, [pc, #0x114]
 *   0x0820cc26  ldr r5, [pc, #0x118]
 *   0x0820cc28  ldr.w sl, [pc, #0x144]
 *   0x0820cc2c  sub sp, #0x24
 *   0x0820cc2e  mov r6, r0
 *   0x0820cc30  mov r1, r4
 *   0x0820cc32  movs r0, #1
 *   0x0820cc34  bl #0x830a0c0
 *   0x0820cc38  ldr r3, [r5]
 *   0x0820cc3a  mov fp, r4
 *   0x0820cc3c  cbnz r3, #0x820cc44
 *   0x0820cc3e  ldr r3, [r4]
 *   0x0820cc40  str.w r3, [sl]
 *   0x0820cc44  ldr r3, [pc, #0xfc]
 *   0x0820cc46  ldrb r3, [r3]
 *   0x0820cc48  cbz r3, #0x820cc5a
 *   0x0820cc4a  cbz r6, #0x820cc5e
 *   0x0820cc4c  ldr r1, [pc, #0xf8]
 *   0x0820cc4e  movs r2, #0xc4
 *   0x0820cc50  add.w r0, r1, #0x41
 *   0x0820cc54  bl #0x8267e20
 *   0x0820cc58  b #0x820cc5e
 *   0x0820cc5a  cmp r6, #1
 *   0x0820cc5c  bne #0x820cc4c
 *   0x0820cc5e  ldr r7, [pc, #0xec]
 *   0x0820cc60  ldr.w sb, [pc, #0x110]
 *   0x0820cc64  ldr.w r8, [pc, #0x110]
 *   0x0820cc68  ldr r3, [r7]
 *   0x0820cc6a  ldr.w r2, [sb]
 *   0x0820cc6e  ldr r4, [pc, #0xe0]
 *   0x0820cc70  str r3, [sp, #0x18]
 *   0x0820cc72  ldr.w r3, [r8]
 *   0x0820cc76  str r3, [sp, #0x14]
 *   0x0820cc78  ldr r3, [r4]
 *   0x0820cc7a  udiv r3, r3, r2
 *   0x0820cc7e  strd r2, r3, [sp, #0xc]
 *   0x0820cc82  ldr r3, [r5]
 *   0x0820cc84  str r3, [sp, #8]
 *   0x0820cc86  movs r3, #5
 *   0x0820cc88  str r3, [sp, #4]
 *   0x0820cc8a  ldr r3, [pc, #0xc8]
 *   0x0820cc8c  str r3, [sp]
 *   0x0820cc8e  movs r2, #0xc6
 *   0x0820cc90  movs r3, #1
 *   0x0820cc92  ldr r1, [pc, #0xc4]
 *   0x0820cc94  ldr r0, [pc, #0xc4]
 *   0x0820cc96  bl #0x8308db0
 *   0x0820cc9a  ldr.w r3, [sb]
 *   0x0820cc9e  ldr r2, [r5]
 *   0x0820cca0  cmp r2, r3
 *   0x0820cca2  mov sb, r4
 *   0x0820cca4  blo #0x820ccc0
 *   0x0820cca6  cbz r3, #0x820ccc0
 *   0x0820cca8  mov.w r0, #0x408
 *   0x0820ccac  bl #0x8309830
 *   0x0820ccb0  mov r4, r0
 *   0x0820ccb2  cbnz r0, #0x820cd0e
 *   0x0820ccb4  ldr r1, [pc, #0xa8]
 *   0x0820ccb6  movs r2, #0xcb
 *   0x0820ccb8  add.w r0, r1, #0x41
 *   0x0820ccbc  bl #0x8267e20
 *   0x0820ccc0  ldr.w r2, [fp]
 *   0x0820ccc4  ldr.w r3, [sl]
 *   0x0820ccc8  str.w r2, [sl]
 *   0x0820cccc  subs r3, r2, r3
 *   0x0820ccce  ldr.w r2, [sb]
 *   0x0820ccd2  ldr r1, [pc, #0x90]
 *   0x0820ccd4  ldr r0, [pc, #0x84]
 *   0x0820ccd6  add r2, r3
 *   0x0820ccd8  str.w r2, [sb]
 *   0x0820ccdc  ldr.w r2, [r8]
 *   0x0820cce0  cmp r2, r3
 *   0x0820cce2  ldr r2, [pc, #0x84]
 *   0x0820cce4  it lo
 *   0x0820cce6  str.w r3, [r8]
 *   0x0820ccea  cmp r3, r2
 *   0x0820ccec  ittt hi
 *   0x0820ccee  ldr r2, [r7]
 *   0x0820ccf0  adds r2, #1
 *   0x0820ccf2  str r2, [r7]
 *   0x0820ccf4  movs r2, #0x64
 *   0x0820ccf6  strd r3, r2, [sp]
 *   0x0820ccfa  mov r3, r6
 *   0x0820ccfc  movs r2, #3
 *   0x0820ccfe  bl #0x8309260
 *   0x0820cd02  ldr r3, [r5]
 *   0x0820cd04  adds r3, #1
 *   0x0820cd06  str r3, [r5]
 *   0x0820cd08  add sp, #0x24
 *   0x0820cd0a  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x0820cd0e  ldr r0, [pc, #0x5c]
 *   0x0820cd10  bl #0x81cb184
 *   0x0820cd14  ldr r1, [pc, #0x54]
 *   0x0820cd16  strh.w r0, [r4, #0x400]
 *   0x0820cd1a  uxth r2, r0
 *   0x0820cd1c  mov r0, r4
 *   0x0820cd1e  bl #0x8309de0
 *   0x0820cd22  movs r3, #0x10
 *   0x0820cd24  str.w r3, [r4, #0x404]
 *   0x0820cd28  mov r0, r4
 *   0x0820cd2a  bl #0x822b1f4
 *   0x0820cd2e  mov r0, r4
 *   0x0820cd30  bl #0x8309e90
 *   0x0820cd34  bl #0x820cbe8
 *   0x0820cd38  b #0x820ccc0
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820cbe8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822b1f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308db0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a0c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0820cc20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0820cc20;
L0820cc20:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14232CD4u;
    r5 = 0x14232CD8u;
    r10 = 0x14232CECu;
    r6 = r0;
    r1 = r4;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a0c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r11 = r4;
    if (r3 != 0) goto L0820cc44;
L0820cc3e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10)) = (uint32_t)r3;
L0820cc44:
    r3 = 0x14232CF4u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L0820cc5a;
L0820cc4a:
    if (r6 == 0) goto L0820cc5e;
L0820cc4c:
    r1 = 0x06071475u;
    r2 = 0x000000C4u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1 + 0x00000041u;
    r0 = ext_08267e20(r0, r1, r2, r3);
    goto L0820cc5e;
L0820cc5a:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820cc4c;
L0820cc5e:
    r7 = 0x14232CE4u;
    r9 = 0x14207318u;
    r8 = 0x14232CF0u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    r4 = 0x14232CF8u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = r2 ? (r3 / r2) : 0;
    *(volatile uint32_t *)((_frame + 964)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = 0x08310460u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r2 = 0x000000C6u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0831087Fu;
    r0 = 0x08339484u;
    r0 = ext_08308db0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r4;
    if (!fC) goto L0820ccc0;
L0820cca6:
    if (r3 == 0) goto L0820ccc0;
L0820cca8:
    r0 = 0x00000408u;
    r0 = ext_08309830(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0820cd0e;
L0820ccb4:
    r1 = 0x06071518u;
    r2 = 0x000000CBu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1 + 0x00000041u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0820ccc0:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10)) = (uint32_t)r2;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    r1 = 0x0607157Au;
    r0 = 0x08339484u;
    r2 = r2 + r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x000186A0u;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfC) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r3;
    }
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((_itfC && !_itfZ)) {
        r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    }
    if ((_itfC && !_itfZ)) {
        { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
          _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
          fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
        r2 = _res;
    }
    if ((_itfC && !_itfZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r2;
    }
    r2 = 0x00000064u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 952)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r2;
    r3 = r6;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0820cd0e:
    r0 = 0x083104BCu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x083104BCu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    r2 = r0 & 0xFFFFu;
    r0 = r4;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_0822b1f4(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08309e90(r0, r1, r2, r3);
    r0 = ext_0820cbe8(r0, r1, r2, r3);
    goto L0820ccc0;
    return r0;
}
