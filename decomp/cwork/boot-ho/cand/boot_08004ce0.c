/*
 * boot_08004ce0 — boot region, flash 0x08004CE0, entry of shared-body
 * unit span [0x08004CE0, 0x08004D80).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08004ce0  push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x08004ce4  mvns r3, r1
 *   0x08004ce6  cmp r3, r0
 *   0x08004ce8  mov r6, r0
 *   0x08004cea  mov r7, r2
 *   0x08004cec  blo #0x8004d06
 *   0x08004cee  ldr r3, [pc, #0x80]
 *   0x08004cf0  orr r2, r0, #0x8000000
 *   0x08004cf4  cmp r2, r3
 *   0x08004cf6  bhi #0x8004d0c
 *   0x08004cf8  adds r3, #1
 *   0x08004cfa  ldr r1, [pc, #0x78]
 *   0x08004cfc  movs r0, #2
 *   0x08004cfe  bl #0x80045e0
 *   0x08004d02  movs r3, #1
 *   0x08004d04  strb r3, [r7]
 *   0x08004d06  mvn r0, #5
 *   0x08004d0a  b #0x8004d5c
 *   0x08004d0c  movs r5, #0
 *   0x08004d0e  ldr.w sl, [pc, #0x6c]
 *   0x08004d12  strb r5, [r7]
 *   0x08004d14  adds r4, r1, r0
 *   0x08004d16  ldr.w r3, [sl, #0x10]
 *   0x08004d1a  cmp r5, r3
 *   0x08004d1c  bhs #0x8004d5a
 *   0x08004d1e  ldr.w r3, [sl, #0xc]
 *   0x08004d22  add r2, sp, #0xc
 *   0x08004d24  ldr.w r0, [r3, r5, lsl #2]
 *   0x08004d28  add r1, sp, #8
 *   0x08004d2a  bl #0x8004c88
 *   0x08004d2e  cbnz r0, #0x8004d3a
 *   0x08004d30  ldr r3, [sp, #8]
 *   0x08004d32  ldr.w r8, [r3, #0xc]
 *   0x08004d36  ldr.w sb, [r3, #0x14]
 *   0x08004d3a  cmp r6, r8
 *   0x08004d3c  add.w r3, r8, sb
 *   0x08004d40  blo #0x8004d62
 *   0x08004d42  cmp r6, r3
 *   0x08004d44  bhs #0x8004d62
 *   0x08004d46  movs r2, #1
 *   0x08004d48  strd r8, r3, [sp]
 *   0x08004d4c  strb r2, [r7]
 *   0x08004d4e  ldr r1, [pc, #0x28]
 *   0x08004d50  mov r3, r4
 *   0x08004d52  mov r2, r6
 *   0x08004d54  movs r0, #2
 *   0x08004d56  bl #0x80045e0
 *   0x08004d5a  movs r0, #0
 *   0x08004d5c  add sp, #0x10
 *   0x08004d5e  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x08004d62  cmp r4, r8
 *   0x08004d64  bls #0x8004d6a
 *   0x08004d66  cmp r4, r3
 *   0x08004d68  blo #0x8004d46
 *   0x08004d6a  adds r5, #1
 *   0x08004d6c  b #0x8004d16
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080045e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004c88(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_08004ce0"), used))
uint32_t boot_08004ce0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08004ce0;
L08004ce0:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r3;
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = ~r1;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    r7 = r2;
    if (!fC) goto L08004d06;
L08004cee:
    r3 = 0x08000FFFu;
    r2 = (r0 | 0x08000000u);
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08004d0c;
L08004cf8:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = 0x04006289u;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r3;
L08004d06:
    r0 = ~0x00000005u;
    goto L08004d5c;
L08004d0c:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = 0x04021A74u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r5;
    { uint64_t _s = (uint64_t)(r1) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L08004d16:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 16));
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08004d5a;
L08004d1e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 12));
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Cu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r5 << 2)));
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r0 = ext_08004c88(r0, r1, r2, r3);
    if (r0 != 0) goto L08004d3a;
L08004d30:
    r3 = *(volatile uint32_t *)((_frame + 984));
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20));
L08004d3a:
    { int64_t _d = (int64_t)(r6) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r8)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r8 + r9;
    if (!fC) goto L08004d62;
L08004d42:
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08004d62;
L08004d46:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = r8;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r2;
    r1 = 0x040062A9u;
    r3 = r4;
    r2 = r6;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
L08004d5a:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08004d5c:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L08004d62:
    { int64_t _d = (int64_t)(r4) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r8)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08004d6a;
L08004d66:
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08004d46;
L08004d6a:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08004d16;
    return r0;
}
