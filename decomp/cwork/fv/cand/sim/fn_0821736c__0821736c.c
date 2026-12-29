/*
 * fn_0821736c — S865 CM4 image, flash 0x0821736C, 78 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0821736c  push {r4, r5, lr}
 *   0x0821736e  sub sp, #0x14
 *   0x08217370  mov r5, r0
 *   0x08217372  bl #0x8225e6c
 *   0x08217376  vmov s14, r5
 *   0x0821737a  vmov s15, r0
 *   0x0821737e  vcvt.f32.u32 s14, s14
 *   0x08217382  vcvt.f32.s32 s15, s15
 *   0x08217386  vldr s13, [pc, #0x34]
 *   0x0821738a  ldr r1, [pc, #0x34]
 *   0x0821738c  ldr r0, [pc, #0x34]
 *   0x0821738e  vmul.f32 s15, s15, s14
 *   0x08217392  mov r3, r5
 *   0x08217394  vdiv.f32 s14, s15, s13
 *   0x08217398  movs r2, #2
 *   0x0821739a  vmov.f32 s15, #5.000000e-01
 *   0x0821739e  vadd.f32 s15, s14, s15
 *   0x082173a2  vcvt.u32.f32 s15, s15
 *   0x082173a6  vstr s15, [sp, #0xc]
 *   0x082173aa  ldrb.w r4, [sp, #0xc]
 *   0x082173ae  str r4, [sp]
 *   0x082173b0  bl #0x8309260
 *   0x082173b4  mov r0, r4
 *   0x082173b6  add sp, #0x14
 *   0x082173b8  pop {r4, r5, pc}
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
uint32_t fn_0821736c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821736c;
L0821736c:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r0 = ext_08225e6c(r0, r1, r2, r3);
    s14 = r5;
    s15 = r0;
    s14 = _u32f((float)s14);
    s15 = _u32f((float)(int32_t)s15);
    s13 = 0x42FE0000u;
    r1 = 0x0607A2E7u;
    r0 = 0x08339484u;
    s15 = _u32f(_f32(s15) * _f32(s14));
    r3 = r5;
    s14 = _u32f(_f32(s15) / _f32(s13));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    s15 = 0x3F000000u;
    s15 = _u32f(_f32(s14) + _f32(s15));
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
