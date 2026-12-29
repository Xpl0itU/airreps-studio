/*
 * fn_08343218 — S865 CM4 image, flash 0x08343218, 66 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08343218  push {lr}
 *   0x0834321a  vpush {d8}
 *   0x0834321e  sub sp, #0xc
 *   0x08343220  mov.w r3, #0x8000
 *   0x08343224  vmov s16, r0
 *   0x08343228  add r0, sp, #4
 *   0x0834322a  str r3, [sp, #4]
 *   0x0834322c  bl #0x8365fa8
 *   0x08343230  vldr s15, [sp, #4]
 *   0x08343234  vldr s13, [pc, #0x24]
 *   0x08343238  vcvt.f32.u32 s14, s15
 *   0x0834323c  vcvt.f32.u32 s16, s16
 *   0x08343240  vdiv.f32 s15, s14, s13
 *   0x08343244  vmul.f32 s16, s15, s16
 *   0x08343248  vcvt.u32.f32 s15, s16
 *   0x0834324c  vmov r0, s15
 *   0x08343250  add sp, #0xc
 *   0x08343252  vpop {d8}
 *   0x08343256  ldr pc, [sp], #4
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08365fa8(uint32_t, uint32_t, uint32_t, uint32_t);

static inline __attribute__((always_inline)) float _f32(uint32_t b)
{   float f; __builtin_memcpy(&f, &b, 4); return f; }
static inline __attribute__((always_inline)) uint32_t _u32f(float f)
{   uint32_t b; __builtin_memcpy(&b, &f, 4); return b; }
uint32_t fn_08343218(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08343218;
L08343218:
    *(uint32_t *)(_frame + 1020) = lr_;
    *(uint32_t *)(_frame + 1012) = s16;
    *(uint32_t *)(_frame + 1016) = s17;
    r3 = 0x00008000u;
    s16 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r3;
    r0 = ext_08365fa8(r0, r1, r2, r3);
    s15 = *(volatile uint32_t *)((_frame + 1004));
    s13 = 0x447A0000u;
    s14 = _u32f((float)s15);
    s16 = _u32f((float)s16);
    s15 = _u32f(_f32(s14) / _f32(s13));
    s16 = _u32f(_f32(s15) * _f32(s16));
    s15 = (uint32_t)_f32(s16);
    r0 = s15;
    s16 = *(uint32_t *)(_frame + 1012);
    s17 = *(uint32_t *)(_frame + 1016);
    return r0; /* ldr pc, [sp..] */
    return r0;
}
