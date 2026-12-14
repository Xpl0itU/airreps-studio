/*
 * func_0827e8c8 — S865 CM4 image, flash 0x0827E8C8, 330 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x0827e8c8  push.w {r4, r5, r6, r7, r8, lr}
 *   0x0827e8cc  ldr.w r8, [pc, #0x17c]
 *   0x0827e8d0  movs r2, #0
 *   0x0827e8d2  mov r7, r0
 *   0x0827e8d4  mov r4, r1
 *   0x0827e8d6  ldr r0, [pc, #0x13c]
 *   0x0827e8d8  ldr r1, [pc, #0x13c]
 *   0x0827e8da  bl #0x81fc2e4
 *   0x0827e8de  ldr.w r6, [r8, #0x34]
 *   0x0827e8e2  ldrh r0, [r6, #4]
 *   0x0827e8e4  bl #0x81fd750
 *   0x0827e8e8  mov r5, r0
 *   0x0827e8ea  cbnz r0, #0x827e91a
 *   0x0827e8ec  bl #0x81fd730
 *   0x0827e8f0  mov r5, r0
 *   0x0827e8f2  cbnz r0, #0x827e91a
 *   0x0827e8f4  ldr.w r3, [r8, #0x2c]
 *   0x0827e8f8  cbnz r3, #0x827e906
 *   0x0827e8fa  ldr r2, [pc, #0x120]
 *   0x0827e8fc  movs r3, #0x71
 *   0x0827e8fe  add.w r1, r2, #0x44
 *   0x0827e902  bl #0x81fc7fc
 *   0x0827e906  ldr.w r5, [r8, #0x2c]
 *   0x0827e90a  cbnz r5, #0x827e91a
 *   0x0827e90c  ldr r2, [pc, #0x110]
 *   0x0827e90e  movs r3, #0x76
 *   0x0827e910  add.w r1, r2, #0x44
 *   0x0827e914  mov r0, r5
 *   0x0827e916  bl #0x81fc7fc
 *   0x0827e91a  ldr.w r0, [r8, #0x34]
 *   0x0827e91e  cbnz r0, #0x827e92c
 *   0x0827e920  ldr r2, [pc, #0x100]
 *   0x0827e922  movs r3, #0x77
 *   0x0827e924  add.w r1, r2, #0x44
 *   0x0827e928  bl #0x81fc7fc
 *   0x0827e92c  cbnz r4, #0x827e93c
 *   0x0827e92e  ldr r2, [pc, #0xf8]
 *   0x0827e930  movs r3, #0x78
 *   0x0827e932  add.w r1, r2, #0x44
 *   0x0827e936  mov r0, r4
 *   0x0827e938  bl #0x81fc7fc
 *   0x0827e93c  ldr r3, [pc, #0xec]
 *   0x0827e93e  strb r7, [r4]
 *   0x0827e940  cmp r7, r3
 *   0x0827e942  bne #0x827e95c
 *   0x0827e944  movs r2, #0x10
 *   0x0827e946  mov r1, r5
 *   0x0827e948  ldr r0, [r6, #8]
 *   0x0827e94a  bl #0x8283798
 *   0x0827e94e  ldr r1, [r6, #8]
 *   0x0827e950  movs r2, #0x10
 *   0x0827e952  adds r0, r4, #1
 *   0x0827e954  pop.w {r4, r5, r6, r7, r8, lr}
 *   0x0827e958  b.w #0x8283798
 *   0x0827e95c  ldr r3, [pc, #0xd0]
 *   0x0827e95e  cmp r7, r3
 *   0x0827e960  bne #0x827e978
 *   0x0827e962  ldr r0, [r6, #8]
 *   0x0827e964  movs r2, #0xa
 *   0x0827e966  add.w r1, r5, #0x10
 *   0x0827e96a  adds r0, #0x10
 *   0x0827e96c  bl #0x8283798
 *   0x0827e970  ldr r1, [r6, #8]
 *   0x0827e972  movs r2, #0xa
 *   0x0827e974  adds r1, #0x10
 *   0x0827e976  b #0x827e952
 *   0x0827e978  ldr r3, [pc, #0xb8]
 *   0x0827e97a  cmp r7, r3
 *   0x0827e97c  bne #0x827e994
 *   0x0827e97e  ldr r0, [r6, #8]
 *   0x0827e980  movs r2, #0x10
 *   0x0827e982  add.w r1, r5, #0x1a
 *   0x0827e986  adds r0, #0x1a
 *   0x0827e988  bl #0x8283798
 *   0x0827e98c  ldr r1, [r6, #8]
 *   0x0827e98e  movs r2, #0x10
 *   0x0827e990  adds r1, #0x1a
 *   0x0827e992  b #0x827e952
 *   0x0827e994  ldr r3, [pc, #0xa0]
 *   0x0827e996  cmp r7, r3
 *   0x0827e998  bne #0x827e9e4
 *   0x0827e99a  ldrb.w r3, [r6, #0x74]
 *   0x0827e99e  cbz r3, #0x827e9cc
 *   0x0827e9a0  ldrb.w r3, [r8, #0x20]
 *   0x0827e9a4  cmp r3, #4
 *   0x0827e9a6  add.w r5, r4, #2
 *   0x0827e9aa  bne #0x827e9c6
 *   0x0827e9ac  ldrh r0, [r6, #4]
 *   0x0827e9ae  bl #0x81fd9f8
 *   0x0827e9b2  cbz r0, #0x827e9c6
 *   0x0827e9b4  ldr r1, [pc, #0x84]
 *   0x0827e9b6  movs r2, #6
 *   0x0827e9b8  mov r0, r5
 *   0x0827e9ba  bl #0x8283798
 *   0x0827e9be  movs r3, #0
 *   0x0827e9c0  strb r3, [r4, #1]
 *   0x0827e9c2  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x0827e9c6  ldr r1, [pc, #0x78]
 *   0x0827e9c8  movs r2, #6
 *   0x0827e9ca  b #0x827e9b8
 *   0x0827e9cc  ldr.w r1, [r8, #0x34]
 *   0x0827e9d0  movs r2, #7
 *   0x0827e9d2  adds r1, #0x1b
 *   0x0827e9d4  adds r0, r4, #1
 *   0x0827e9d6  bl #0x8283798
 *   0x0827e9da  ldrb r3, [r4, #1]
 *   0x0827e9dc  cmp r3, #1
 *   0x0827e9de  bls #0x827e9c2
 *   0x0827e9e0  subs r3, #2
 *   0x0827e9e2  b #0x827e9c0
 *   0x0827e9e4  ldr r3, [pc, #0x5c]
 *   0x0827e9e6  cmp r7, r3
 *   0x0827e9e8  bne #0x827ea00
 *   0x0827e9ea  ldr r0, [r6, #8]
 *   0x0827e9ec  movs r2, #0x10
 *   0x0827e9ee  add.w r1, r5, #0x2a
 *   0x0827e9f2  adds r0, #0x2a
 *   0x0827e9f4  bl #0x8283798
 *   0x0827e9f8  ldr r1, [r6, #8]
 *   0x0827e9fa  movs r2, #0x10
 *   0x0827e9fc  adds r1, #0x2a
 *   0x0827e9fe  b #0x827e952
 *   0x0827ea00  ldr r2, [pc, #0x44]
 *   0x0827ea02  pop.w {r4, r5, r6, r7, r8, lr}
 *   0x0827ea06  movs r3, #0xa8
 *   0x0827ea08  add.w r1, r2, #0x44
 *   0x0827ea0c  movs r0, #0
 *   0x0827ea0e  b.w #0x81fc7fc
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd730(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd750(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd9f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0827e8c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827e8c8;
L0827e8c8:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r8 = 0x14241518u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    r4 = r1;
    r0 = 0x0830F840u;
    r1 = 0x06038A6Eu;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 52));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = ext_081fd750(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L0827e91a;
L0827e8ec:
    r0 = ext_081fd730(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L0827e91a;
L0827e8f4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 44));
    if (r3 != 0) goto L0827e906;
L0827e8fa:
    r2 = 0x060DBFD4u;
    r3 = 0x00000071u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000044u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827e906:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 44));
    if (r5 != 0) goto L0827e91a;
L0827e90c:
    r2 = 0x060DC031u;
    r3 = 0x00000076u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000044u;
    r0 = r5;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827e91a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 52));
    if (r0 != 0) goto L0827e92c;
L0827e920:
    r2 = 0x060DC07Fu;
    r3 = 0x00000077u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000044u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827e92c:
    if (r4 != 0) goto L0827e93c;
L0827e92e:
    r2 = 0x060DC0E8u;
    r3 = 0x00000078u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000044u;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827e93c:
    r3 = 0x18000006u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r7;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827e95c;
L0827e944:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827e952:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08283798(r0, r1, r2, r3);
L0827e95c:
    r3 = 0x18000007u;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827e978;
L0827e962:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x00000010u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L0827e952;
L0827e978:
    r3 = 0x18000008u;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827e994;
L0827e97e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x0000001Au;
    { uint64_t _s = (uint64_t)(r0) + (0x0000001Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000001Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x0000001Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000001Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L0827e952;
L0827e994:
    r3 = 0x18000009u;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827e9e4;
L0827e99a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 116));
    if (r3 == 0) goto L0827e9cc;
L0827e9a0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 32));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r4 + 0x00000002u;
    if (!fZ) goto L0827e9c6;
L0827e9ac:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = ext_081fd9f8(r0, r1, r2, r3);
    if (r0 == 0) goto L0827e9c6;
L0827e9b4:
    r1 = 0x14241539u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827e9b8:
    r0 = r5;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827e9c0:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
L0827e9c2:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827e9c6:
    r1 = 0x1424152Cu;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0827e9b8;
L0827e9cc:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 52));
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x0000001Bu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000001Bu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0827e9c2;
L0827e9e0:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0827e9c0;
L0827e9e4:
    r3 = 0x1800000Au;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827ea00;
L0827e9ea:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x0000002Au;
    { uint64_t _s = (uint64_t)(r0) + (0x0000002Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000002Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x0000002Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000002Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L0827e952;
L0827ea00:
    r2 = 0x060DC133u;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r3 = 0x000000A8u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000044u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return ext_081fc7fc(r0, r1, r2, r3);
    return r0;
}
