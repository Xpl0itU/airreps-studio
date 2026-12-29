/*
 * fn_082172a4 — S865 CM4 image, flash 0x082172A4, 78 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082172a4  push {r4, r5, lr}
 *   0x082172a6  mov r5, r0
 *   0x082172a8  sub sp, #0x14
 *   0x082172aa  bl #0x8225e6c
 *   0x082172ae  vmov s15, r5
 *   0x082172b2  vcvt.f32.u32 s13, s15
 *   0x082172b6  vldr s15, [pc, #0x3c]
 *   0x082172ba  ldr r1, [pc, #0x3c]
 *   0x082172bc  vmul.f32 s13, s13, s15
 *   0x082172c0  vmov s15, r0
 *   0x082172c4  vcvt.f32.s32 s14, s15
 *   0x082172c8  ldr r0, [pc, #0x30]
 *   0x082172ca  vdiv.f32 s15, s13, s14
 *   0x082172ce  mov r3, r5
 *   0x082172d0  movs r2, #2
 *   0x082172d2  vmov.f32 s14, #5.000000e-01
 *   0x082172d6  vadd.f32 s15, s15, s14
 *   0x082172da  vcvt.u32.f32 s15, s15
 *   0x082172de  vstr s15, [sp, #0xc]
 *   0x082172e2  ldrb.w r4, [sp, #0xc]
 *   0x082172e6  str r4, [sp]
 *   0x082172e8  bl #0x8309260
 *   0x082172ec  mov r0, r4
 *   0x082172ee  add sp, #0x14
 *   0x082172f0  pop {r4, r5, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08225e6c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

static inline __attribute__((always_inline)) float _f32(uint32_t b)
{   float f; __builtin_memcpy(&f, &b, 4); return f; }
static inline __attribute__((always_inline)) uint32_t _u32f(float f)
{   uint32_t b; __builtin_memcpy(&b, &f, 4); return b; }
uint32_t fn_082172a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082172a4;
L082172a4:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r0 = ext_08225e6c(r0, r1, r2, r3);
    s15 = r5;
    s13 = _u32f((float)s15);
    s15 = 0x42FE0000u;
    r1 = 0x0607A1A6u;
    s13 = _u32f(_f32(s13) * _f32(s15));
    s15 = r0;
    s14 = _u32f((float)(int32_t)s15);
    r0 = 0x08339484u;
    s15 = _u32f(_f32(s13) / _f32(s14));
    r3 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    s14 = 0x3F000000u;
    s15 = _u32f(_f32(s15) + _f32(s14));
    s15 = (uint32_t)_f32(s15);
    *(volatile uint32_t *)((_frame + 1004)) = s15;
    r4 = *(volatile uint8_t *)((_frame + 1004));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
