/*
 * fn_081e412c — S865 CM4 image, flash 0x081E412C, 120 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x081e412c  subs r1, #6
 *   0x081e412e  push.w {r4, r5, r6, r7, r8, lr}
 *   0x081e4132  mov r5, r0
 *   0x081e4134  mov r0, r2
 *   0x081e4136  cmp r1, #9
 *   0x081e4138  bhi #0x81e4180
 *   0x081e413a  tbb [pc, r1]
 *   0x081e4148  ldr r3, [pc, #0x58]
 *   0x081e414a  ldrb r2, [r3]
 *   0x081e414c  ldrh r3, [r3, #2]
 *   0x081e414e  strh r2, [r0]
 *   0x081e4150  str r3, [r0, #4]
 *   0x081e4152  movs r0, #0
 *   0x081e4154  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x081e4158  ldr.w r8, [pc, #0x54]
 *   0x081e415c  movs r6, #0x6c
 *   0x081e415e  mla r7, r6, r5, r8
 *   0x081e4162  ldr r3, [r7, #0x64]
 *   0x081e4164  cbz r3, #0x81e4180
 *   0x081e4166  ldr r1, [pc, #0x40]
 *   0x081e4168  ldr r0, [pc, #0x40]
 *   0x081e416a  mov r3, r5
 *   0x081e416c  movs r2, #1
 *   0x081e416e  bl #0x8309260
 *   0x081e4172  movs r4, #1
 *   0x081e4174  mov r0, r7
 *   0x081e4176  ldr r1, [r7, #0x64]
 *   0x081e4178  strb r4, [r7, #0x15]
 *   0x081e417a  adds r0, #0x18
 *   0x081e417c  bl #0x81e3044
 *   0x081e4180  movs r0, #1
 *   0x081e4182  b #0x81e4154
 *   0x081e4184  movs r3, #0x6c
 *   0x081e4186  ldr r1, [pc, #0x28]
 *   0x081e4188  mul r2, r3, r5
 *   0x081e418c  ldr r2, [r1, r2]
 *   0x081e418e  cmp r2, #0
 *   0x081e4190  beq #0x81e4180
 *   0x081e4192  cmp r0, #0
 *   0x081e4194  beq #0x81e4180
 *   0x081e4196  movs r2, #6
 *   0x081e4198  smlabb r3, r3, r5, r2
 *   0x081e419c  add r1, r3
 *   0x081e419e  bl #0x820c1e6
 *   0x081e41a2  b #0x81e4152
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e3044(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e412c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L081e412c;
L081e412c:
    { int64_t _d = (int64_t)(r1) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000006u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r0 = r2;
    { int64_t _d = (int64_t)(r1) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000009u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081e4180;
L081e413a:
    switch (r1) {
    case 0: goto L081e4184;
    case 1: goto L081e4180;
    case 2: goto L081e4158;
    case 3: goto L081e4180;
    case 4: goto L081e4180;
    case 5: goto L081e4180;
    case 6: goto L081e4180;
    case 7: goto L081e4180;
    case 8: goto L081e4148;
    case 9: goto L081e4152;
    default: return r0; }
L081e4148:
    r3 = 0x14230098u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0)) = (uint16_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r3;
L081e4152:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081e4154:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L081e4158:
    r8 = 0x142300A0u;
    r6 = 0x0000006Cu;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r6 * r5 + r8;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 100));
    if (r3 == 0) goto L081e4180;
L081e4166:
    r1 = 0x06019A01u;
    r0 = 0x08338E64u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 100));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 21)) = (uint8_t)r4;
    { uint64_t _s = (uint64_t)(r0) + (0x00000018u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000018u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_081e3044(r0, r1, r2, r3);
L081e4180:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081e4154;
L081e4184:
    r3 = 0x0000006Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x142300A0u;
    r2 = r3 * r5;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + r2));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e4180;
L081e4192:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e4180;
L081e4196:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)((int32_t)(int16_t)(r3 & 0xFFFFu) * (int32_t)(int16_t)(r5 & 0xFFFFu) + (int32_t)r2);
    r1 = r1 + r3;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    goto L081e4152;
    return r0;
}
