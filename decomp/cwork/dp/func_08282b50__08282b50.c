/*
 * func_08282b50 — S865 CM4 image, flash 0x08282B50, 76 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08282b50  push {r4, r5, r6, lr}
 *   0x08282b52  ldr r6, [pc, #0x48]
 *   0x08282b54  ldr r1, [pc, #0x48]
 *   0x08282b56  mov r2, r0
 *   0x08282b58  mov r0, r6
 *   0x08282b5a  bl #0x8281ef2
 *   0x08282b5e  mov r4, r0
 *   0x08282b60  cbz r0, #0x8282b98
 *   0x08282b62  movs r1, #0
 *   0x08282b64  bl #0x8281eba
 *   0x08282b68  cmp r4, r6
 *   0x08282b6a  mov r5, r0
 *   0x08282b6c  bne #0x8282b88
 *   0x08282b6e  bl #0x8283306
 *   0x08282b72  ldr r3, [r4]
 *   0x08282b74  cbz r3, #0x8282b88
 *   0x08282b76  bl #0x828331c
 *   0x08282b7a  ldr r3, [r4]
 *   0x08282b7c  ldr r3, [r3, #0xc]
 *   0x08282b7e  subs r0, r3, r0
 *   0x08282b80  bic.w r0, r0, r0, asr #31
 *   0x08282b84  bl #0x82832fc
 *   0x08282b88  movs r0, #0
 *   0x08282b8a  ldr r2, [pc, #0x18]
 *   0x08282b8c  movs r3, #0x93
 *   0x08282b8e  mov r1, r5
 *   0x08282b90  bl #0x828298c
 *   0x08282b94  movs r0, #0
 *   0x08282b96  pop {r4, r5, r6, pc}
 *   0x08282b98  ldr r0, [pc, #0xc]
 *   0x08282b9a  b #0x8282b96
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281eba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828298c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283306(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828331c(uint32_t, uint32_t, uint32_t, uint32_t);

static int _shc;
static inline __attribute__((always_inline)) uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline __attribute__((always_inline)) uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t func_08282b50(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08282b50;
L08282b50:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x142418BAu;
    r1 = 0x08282B41u;
    r2 = r0;
    r0 = r6;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08282b98;
L08282b62:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08281eba(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r6)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if (!fZ) goto L08282b88;
L08282b6e:
    r0 = ext_08283306(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    if (r3 == 0) goto L08282b88;
L08282b76:
    r0 = ext_0828331c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = (r0 & ~sh_asr(r0, 31u));
    r0 = ext_082832fc(r0, r1, r2, r3);
L08282b88:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0832D0EDu;
    r3 = 0x00000093u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = ext_0828298c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08282b96:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08282b98:
    r0 = 0x04000002u;
    goto L08282b96;
    return r0;
}
