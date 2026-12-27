/*
 * boot_080063ac — boot region, flash 0x080063AC, entry of shared-body
 * unit span [0x08005E64, 0x080065F4).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x0800636c  teq.w r4, #0
 *   0x08006370  bne #0x8006392
 *   0x08006372  and r6, r1, #0x80000000
 *   0x08006376  lsls r0, r0, #1
 *   0x08006378  adc.w r1, r1, r1
 *   0x0800637c  tst.w r1, #0x100000
 *   0x08006380  it eq
 *   0x08006382  subs r4, #1
 *   0x08006384  beq #0x8006376
 *   0x08006386  orr.w r1, r1, r6
 *   0x0800638a  teq.w r5, #0
 *   0x0800638e  it ne
 *   0x08006390  bx lr
 *   0x08006392  and r6, r3, #0x80000000
 *   0x08006396  lsls r2, r2, #1
 *   0x08006398  adc.w r3, r3, r3
 *   0x0800639c  tst.w r3, #0x100000
 *   0x080063a0  it eq
 *   0x080063a2  subs r5, #1
 *   0x080063a4  beq #0x8006396
 *   0x080063a6  orr.w r3, r3, r6
 *   0x080063aa  bx lr
 *   0x080063ac  teq.w r4, ip
 *   0x080063b0  and.w r5, ip, r3, lsr #20
 *   0x080063b4  it ne
 *   0x080063b6  teq.w r5, ip
 *   0x080063ba  beq #0x80063d6
 *   0x080063bc  orrs.w r6, r0, r1, lsl #1
 *   0x080063c0  it ne
 *   0x080063c2  orrs.w r6, r2, r3, lsl #1
 *   0x080063c6  bne #0x800636c
 *   0x080063c8  eor.w r1, r1, r3
 *   0x080063cc  and r1, r1, #0x80000000
 *   0x080063d0  mov.w r0, #0
 *   0x080063d4  pop {r4, r5, r6, pc}
 *   0x080063d6  orrs.w r6, r0, r1, lsl #1
 *   0x080063da  itte eq
 *   0x080063dc  mov r0, r2
 *   0x080063de  mov r1, r3
 *   0x080063e0  orrs.w r6, r2, r3, lsl #1
 *   0x080063e4  beq #0x800641a
 *   0x080063e6  teq.w r4, ip
 *   0x080063ea  bne #0x80063f2
 *   0x080063ec  orrs.w r6, r0, r1, lsl #12
 *   0x080063f0  bne #0x800641a
 *   0x080063f2  teq.w r5, ip
 *   0x080063f6  bne #0x8006404
 *   0x080063f8  orrs.w r6, r2, r3, lsl #12
 *   0x080063fc  itt ne
 *   0x080063fe  mov r0, r2
 *   0x08006400  mov r1, r3
 *   0x08006402  bne #0x800641a
 *   0x08006404  eor.w r1, r1, r3
 *   0x08006408  and r1, r1, #0x80000000
 *   0x0800640c  orr r1, r1, #0x7f000000
 *   0x08006410  orr r1, r1, #0xf00000
 *   0x08006414  mov.w r0, #0
 *   0x08006418  pop {r4, r5, r6, pc}
 *   0x0800641a  orr r1, r1, #0x7f000000
 *   0x0800641e  orr r1, r1, #0xf80000
 *   0x08006422  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>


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
__attribute__((section(".text.func_080063ac"), used))
uint32_t boot_080063ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L080063ac;
L0800636c:
    _res = (r4 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08006392;
L08006372:
    r6 = (r1 & 0x80000000u);
L08006376:
    r0 = sh_lsl(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r1) + (r1) + fC;
      _res = (uint32_t)_s; }
    r1 = _res;
    _res = (r1 & 0x00100000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = r4 - 0x00000001u;
    }
    if (fZ) goto L08006376;
L08006386:
    r1 = (r1 | r6);
    _res = (r5 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        return r0;
    }
L08006392:
    r6 = (r3 & 0x80000000u);
L08006396:
    r2 = sh_lsl(r2, 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r3) + (r3) + fC;
      _res = (uint32_t)_s; }
    r3 = _res;
    _res = (r3 & 0x00100000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r5 = r5 - 0x00000001u;
    }
    if (fZ) goto L08006396;
L080063a6:
    r3 = (r3 | r6);
    return r0;
L080063ac:
    _res = (r4 ^ r12);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = (r12 & sh_lsr(r3, 20u));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        _res = (r5 ^ r12);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (fZ) goto L080063d6;
L080063bc:
    r6 = (r0 | sh_lsl(r1, 1u));
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r6 = (r2 | sh_lsl(r3, 1u));
        _res = r6;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (!fZ) goto L0800636c;
L080063c8:
    r1 = (r1 ^ r3);
    r1 = (r1 & 0x80000000u);
    r0 = 0x00000000u;
    r4 = *(uint32_t *)(_frame + 1024);
    r5 = *(uint32_t *)(_frame + 1028);
    r6 = *(uint32_t *)(_frame + 1032);
    return r0;
L080063d6:
    r6 = (r0 | sh_lsl(r1, 1u));
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = r2;
    }
    if (fZ) {
        r1 = r3;
    }
    if (!fZ) {
        r6 = (r2 | sh_lsl(r3, 1u));
        _res = r6;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (fZ) goto L0800641a;
L080063e6:
    _res = (r4 ^ r12);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080063f2;
L080063ec:
    r6 = (r0 | sh_lsl(r1, 12u));
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L0800641a;
L080063f2:
    _res = (r5 ^ r12);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08006404;
L080063f8:
    r6 = (r2 | sh_lsl(r3, 12u));
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = r2;
    }
    if (!fZ) {
        r1 = r3;
    }
    if (!fZ) goto L0800641a;
L08006404:
    r1 = (r1 ^ r3);
    r1 = (r1 & 0x80000000u);
    r1 = (r1 | 0x7F000000u);
    r1 = (r1 | 0x00F00000u);
    r0 = 0x00000000u;
    r4 = *(uint32_t *)(_frame + 1024);
    r5 = *(uint32_t *)(_frame + 1028);
    r6 = *(uint32_t *)(_frame + 1032);
    return r0;
L0800641a:
    r1 = (r1 | 0x7F000000u);
    r1 = (r1 | 0x00F80000u);
    r4 = *(uint32_t *)(_frame + 1024);
    r5 = *(uint32_t *)(_frame + 1028);
    r6 = *(uint32_t *)(_frame + 1032);
    return r0;
    return r0;
}
