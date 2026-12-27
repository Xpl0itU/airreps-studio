/*
 * boot_0800c008 — boot region, flash 0x0800C008, entry of shared-body
 * unit span [0x0800C008, 0x0800C0E0).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x0800c008  push {r3, r4, r5, lr}
 *   0x0800c00a  vpush {d8}
 *   0x0800c00e  ldr r4, [pc, #0xb8]
 *   0x0800c010  ldr r5, [pc, #0xb8]
 *   0x0800c012  ldrb r3, [r4]
 *   0x0800c014  cmp r3, #1
 *   0x0800c016  vmov s16, r0
 *   0x0800c01a  beq #0x800c02e
 *   0x0800c01c  bl #0x800b8c0
 *   0x0800c020  movs r3, #0x10
 *   0x0800c022  str r3, [r5, #8]
 *   0x0800c024  movw r3, #0x301
 *   0x0800c028  str r3, [r5]
 *   0x0800c02a  movs r3, #1
 *   0x0800c02c  strb r3, [r4]
 *   0x0800c02e  ldr r4, [pc, #0xa0]
 *   0x0800c030  ldr.w r0, [r4, #0x46c]
 *   0x0800c034  sub.w r0, r0, #0x8000
 *   0x0800c038  bl #0x8008af8
 *   0x0800c03c  movw r3, #0xbb8
 *   0x0800c040  cmp r0, r3
 *   0x0800c042  ble #0x800c07e
 *   0x0800c044  movs r2, #0x63
 *   0x0800c046  movs r1, #3
 *   0x0800c048  movs r0, #1
 *   0x0800c04a  bl #0x800bab4
 *   0x0800c04e  cbz r0, #0x800c0b2
 *   0x0800c050  bl #0x80060dc
 *   0x0800c054  mov r2, r0
 *   0x0800c056  mov r3, r1
 *   0x0800c058  adr r1, #0x64
 *   0x0800c05a  ldrd r0, r1, [r1]
 *   0x0800c05e  bl #0x8006424
 *   0x0800c062  ldr r3, [pc, #0x70]
 *   0x0800c064  movs r2, #0
 *   0x0800c066  bl #0x80061d0
 *   0x0800c06a  bl #0x80065f4
 *   0x0800c06e  vmov s15, r0
 *   0x0800c072  vcvt.u32.f32 s15, s15
 *   0x0800c076  vmov r3, s15
 *   0x0800c07a  str.w r3, [r4, #0x46c]
 *   0x0800c07e  addw r3, r4, #0x46c
 *   0x0800c082  vldr s14, [r3]
 *   0x0800c086  vldr s13, [pc, #0x50]
 *   0x0800c08a  ldr r2, [r5, #0x18]
 *   0x0800c08c  vcvt.f32.u32 s14, s14
 *   0x0800c090  vcvt.f32.u32 s16, s16
 *   0x0800c094  vdiv.f32 s15, s14, s13
 *   0x0800c098  movs r3, #0
 *   0x0800c09a  vmul.f32 s15, s15, s16
 *   0x0800c09e  vcvt.u32.f32 s15, s15
 *   0x0800c0a2  vmov r1, s15
 *   0x0800c0a6  cmp r3, r1
 *   0x0800c0a8  bls #0x800c0b8
 *   0x0800c0aa  vpop {d8}
 *   0x0800c0ae  movs r0, #0
 *   0x0800c0b0  pop {r3, r4, r5, pc}
 *   0x0800c0b2  vldr s15, [pc, #0x28]
 *   0x0800c0b6  b #0x800c072
 *   0x0800c0b8  ldr r3, [r5, #0x18]
 *   0x0800c0ba  subs r3, r3, r2
 *   0x0800c0bc  b #0x800c0a2
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080060dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080061d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08006424(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080065f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008af8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b8c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800bab4(uint32_t, uint32_t, uint32_t, uint32_t);

static inline __attribute__((always_inline)) float _f32(uint32_t b)
{   float f; __builtin_memcpy(&f, &b, 4); return f; }
static inline __attribute__((always_inline)) uint32_t _u32f(float f)
{   uint32_t b; __builtin_memcpy(&b, &f, 4); return b; }
__attribute__((section(".text.func_0800c008"), used))
uint32_t boot_0800c008(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t s13 = 0;
    uint32_t s14 = 0;
    uint32_t s15 = 0;
    uint32_t s16 = 0;
    uint32_t s17 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0800c008;
L0800c008:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(uint32_t *)(_frame + 1000) = s16;
    *(uint32_t *)(_frame + 1004) = s17;
    r4 = 0x04021D30u;
    r5 = 0xA2130400u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    s16 = r0;
    if (fZ) goto L0800c02e;
L0800c01c:
    r0 = ext_0800b8c0(r0, r1, r2, r3);
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint32_t)r3;
    r3 = 0x0301u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
L0800c02e:
    r4 = 0x04015000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1132));
    r0 = r0 - 0x00008000u;
    r0 = ext_08008af8(r0, r1, r2, r3);
    r3 = 0x0BB8u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L0800c07e;
L0800c044:
    r2 = 0x00000063u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800bab4(r0, r1, r2, r3);
    if (r0 == 0) goto L0800c0b2;
L0800c050:
    r0 = ext_080060dc(r0, r1, r2, r3);
    r2 = r0;
    r3 = r1;
    r1 = 0x0800c0c0u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r1)) + 4);
    r0 = ext_08006424(r0, r1, r2, r3);
    r3 = 0x40590000u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080061d0(r0, r1, r2, r3);
    r0 = ext_080065f4(r0, r1, r2, r3);
    s15 = r0;
L0800c072:
    s15 = (uint32_t)_f32(s15);
    r3 = s15;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1132)) = (uint32_t)r3;
L0800c07e:
    r3 = r4 + 0x0000046Cu;
    s14 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    s13 = 0x447A0000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    s14 = _u32f((float)s14);
    s16 = _u32f((float)s16);
    s15 = _u32f(_f32(s14) / _f32(s13));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    s15 = _u32f(_f32(s15) * _f32(s16));
    s15 = (uint32_t)_f32(s15);
L0800c0a2:
    r1 = s15;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0800c0b8;
L0800c0aa:
    s16 = *(uint32_t *)(_frame + 1000);
    s17 = *(uint32_t *)(_frame + 1004);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800c0b2:
    s15 = 0x00000000u;
    goto L0800c072;
L0800c0b8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0800c0a2;
    return r0;
}
