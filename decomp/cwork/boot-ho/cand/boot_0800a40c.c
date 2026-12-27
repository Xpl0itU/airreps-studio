/*
 * boot_0800a40c — boot region, flash 0x0800A40C, entry of shared-body
 * unit span [0x0800A40C, 0x0800A47C).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x0800a40c  push.w {r0, r1, r4, r5, r6, r7, r8, lr}
 *   0x0800a410  mov r5, r2
 *   0x0800a412  mov r4, r3
 *   0x0800a414  ldrh.w r6, [sp, #0x20]
 *   0x0800a418  ldr r2, [pc, #0x58]
 *   0x0800a41a  movs r3, #0
 *   0x0800a41c  mov ip, r3
 *   0x0800a41e  cmp r4, r3
 *   0x0800a420  bhi #0x800a444
 *   0x0800a422  ldr r3, [pc, #0x54]
 *   0x0800a424  str r4, [r3, #0x10]
 *   0x0800a426  str r6, [r3, #0x14]
 *   0x0800a428  bl #0x800b634
 *   0x0800a42c  add.w r4, r4, #-0x60000000
 *   0x0800a430  bl #0x800b5e8
 *   0x0800a434  add.w r4, r4, #0x70800
 *   0x0800a438  movs r3, #0
 *   0x0800a43a  cmp r6, r3
 *   0x0800a43c  bhi #0x800a46a
 *   0x0800a43e  add sp, #8
 *   0x0800a440  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x0800a444  str.w ip, [sp, #4]
 *   0x0800a448  add r7, sp, #4
 *   0x0800a44a  add.w lr, r3, #4
 *   0x0800a44e  cmp r4, r3
 *   0x0800a450  bhi #0x800a45a
 *   0x0800a452  ldr r7, [sp, #4]
 *   0x0800a454  str r7, [r2], #4
 *   0x0800a458  b #0x800a41e
 *   0x0800a45a  cmp r3, lr
 *   0x0800a45c  beq #0x800a452
 *   0x0800a45e  ldrb.w r8, [r1, r3]
 *   0x0800a462  strb r8, [r7], #1
 *   0x0800a466  adds r3, #1
 *   0x0800a468  b #0x800a44e
 *   0x0800a46a  ldrb r2, [r4, r3]
 *   0x0800a46c  strb r2, [r5, r3]
 *   0x0800a46e  adds r3, #1
 *   0x0800a470  b #0x800a43a
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800b5e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b634(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_0800a40c"), used))
uint32_t boot_0800a40c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800a40c;
L0800a40c:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r2;
    r4 = r3;
    r6 = *(volatile uint16_t *)((_frame + 1024));
    r2 = 0xA0070800u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = r3;
L0800a41e:
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0800a444;
L0800a422:
    r3 = 0xA0070000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint32_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r6;
    r0 = ext_0800b634(r0, r1, r2, r3);
    r4 = r4 + 0xA0000000u;
    r0 = ext_0800b5e8(r0, r1, r2, r3);
    r4 = r4 + 0x00070800u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800a43a:
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0800a46a;
L0800a43e:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800a444:
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r12;
    r7 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000004u;
    lr_ = r3 + 0x00000004u;
L0800a44e:
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0800a45a;
L0800a452:
    r7 = *(volatile uint32_t *)((_frame + 996));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r7;
    r2 += 4;
    goto L0800a41e;
L0800a45a:
    { int64_t _d = (int64_t)(r3) - (lr_);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (lr_)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800a452;
L0800a45e:
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r8;
    r7 += 1;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0800a44e;
L0800a46a:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3)) = (uint8_t)r2;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0800a43a;
    return r0;
}
