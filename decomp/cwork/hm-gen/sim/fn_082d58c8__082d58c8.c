/*
 * fn_082d58c8 — S865 CM4 image, flash 0x082D58C8, 80 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082d58c8  push {r4, lr}
 *   0x082d58ca  mov r4, r0
 *   0x082d58cc  bl #0x82d5858
 *   0x082d58d0  ldr r2, [pc, #0x44]
 *   0x082d58d2  movw r3, #0x1084
 *   0x082d58d6  ldr r3, [r2, r3]
 *   0x082d58d8  ldr r2, [r4]
 *   0x082d58da  cmp.w r3, #0x8000000
 *   0x082d58de  bls #0x82d590e
 *   0x082d58e0  cmp.w r2, #0x8000000
 *   0x082d58e4  bhs #0x82d590e
 *   0x082d58e6  adds.w r2, r2, #0x10000000
 *   0x082d58ea  movw r1, #0x271
 *   0x082d58ee  ite hs
 *   0x082d58f0  movs r4, #1
 *   0x082d58f2  movs r4, #0
 *   0x082d58f4  umull r2, r3, r2, r1
 *   0x082d58f8  mla r3, r1, r4, r3
 *   0x082d58fc  lsrs r1, r3, #0x1f
 *   0x082d58fe  adds r2, r2, r1
 *   0x082d5900  adc r3, r3, #0
 *   0x082d5904  lsrs r2, r2, #1
 *   0x082d5906  orr.w r2, r2, r3, lsl #31
 *   0x082d590a  subs r0, r2, r0
 *   0x082d590c  pop {r4, pc}
 *   0x082d590e  movw r3, #0x271
 *   0x082d5912  umull r2, r3, r2, r3
 *   0x082d5916  b #0x82d58fc
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082d5858(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082d58c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d58c8;
L082d58c8:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_082d5858(r0, r1, r2, r3);
    r2 = 0x04025B98u;
    r3 = 0x1084u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + r3));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x08000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x08000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082d590e;
L082d58e0:
    { int64_t _d = (int64_t)(r2) - (0x08000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x08000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L082d590e;
L082d58e6:
    { uint64_t _s = (uint64_t)(r2) + (0x10000000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x10000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = 0x0271u;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r4 = 0x00000001u;
    }
    if (!fC) {
        r4 = 0x00000000u;
    }
    { uint64_t _p = (uint64_t)r2 * (uint64_t)r1; r2 = (uint32_t)_p; r3 = (uint32_t)(_p >> 32); }
    r3 = r1 * r4 + r3;
L082d58fc:
    r1 = sh_lsr(r3, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r2) + (r1);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r3) + (0x00000000u) + fC;
      _res = (uint32_t)_s; }
    r3 = _res;
    r2 = sh_lsr(r2, 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 | sh_lsl(r3, 31u));
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L082d590e:
    r3 = 0x0271u;
    { uint64_t _p = (uint64_t)r2 * (uint64_t)r3; r2 = (uint32_t)_p; r3 = (uint32_t)(_p >> 32); }
    goto L082d58fc;
    return r0;
}
