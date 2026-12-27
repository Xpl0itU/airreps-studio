/*
 * boot_080061d0 — boot region, flash 0x080061D0, entry of shared-body
 * unit span [0x08005E64, 0x080065F4).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x080061d0  push {r4, r5, r6, lr}
 *   0x080061d2  mov.w ip, #0xff
 *   0x080061d6  orr ip, ip, #0x700
 *   0x080061da  ands.w r4, ip, r1, lsr #20
 *   0x080061de  ittte ne
 *   0x080061e0  ands.w r5, ip, r3, lsr #20
 *   0x080061e4  teq.w r4, ip
 *   0x080061e8  teq.w r5, ip
 *   0x080061ec  bl #0x80063ac
 *   0x080061f0  add r4, r5
 *   0x080061f2  eor.w r6, r1, r3
 *   0x080061f6  bic.w r1, r1, ip, lsl #21
 *   0x080061fa  bic.w r3, r3, ip, lsl #21
 *   0x080061fe  orrs.w r5, r0, r1, lsl #12
 *   0x08006202  it ne
 *   0x08006204  orrs.w r5, r2, r3, lsl #12
 *   0x08006208  orr r1, r1, #0x100000
 *   0x0800620c  orr r3, r3, #0x100000
 *   0x08006210  beq #0x8006284
 *   0x08006212  umull ip, lr, r0, r2
 *   0x08006216  mov.w r5, #0
 *   0x0800621a  umlal lr, r5, r1, r2
 *   0x0800621e  and r2, r6, #0x80000000
 *   0x08006222  umlal lr, r5, r0, r3
 *   0x08006226  mov.w r6, #0
 *   0x0800622a  umlal r5, r6, r1, r3
 *   0x0800622e  teq.w ip, #0
 *   0x08006232  it ne
 *   0x08006234  orr lr, lr, #1
 *   0x08006238  sub.w r4, r4, #0xff
 *   0x0800623c  cmp.w r6, #0x200
 *   0x08006240  sbc r4, r4, #0x300
 *   0x08006244  bhs #0x8006250
 *   0x08006246  lsls.w lr, lr, #1
 *   0x0800624a  adcs r5, r5
 *   0x0800624c  adc.w r6, r6, r6
 *   0x08006250  orr.w r1, r2, r6, lsl #11
 *   0x08006254  orr.w r1, r1, r5, lsr #21
 *   0x08006258  lsl.w r0, r5, #0xb
 *   0x0800625c  orr.w r0, r0, lr, lsr #21
 *   0x08006260  lsl.w lr, lr, #0xb
 *   0x08006264  subs.w ip, r4, #0xfd
 *   0x08006268  it hi
 *   0x0800626a  cmp.w ip, #0x700
 *   0x0800626e  bhi #0x80062ae
 *   0x08006270  cmp.w lr, #-0x80000000
 *   0x08006274  it eq
 *   0x08006276  lsrs.w lr, r0, #1
 *   0x0800627a  adcs r0, r0, #0
 *   0x0800627e  adc.w r1, r1, r4, lsl #20
 *   0x08006282  pop {r4, r5, r6, pc}
 *   0x08006284  and r6, r6, #0x80000000
 *   0x08006288  orr.w r1, r6, r1
 *   0x0800628c  orr.w r0, r0, r2
 *   0x08006290  eor.w r1, r1, r3
 *   0x08006294  subs.w r4, r4, ip, lsr #1
 *   0x08006298  ittt gt
 *   0x0800629a  rsbs r5, r4, ip
 *   0x0800629e  orr.w r1, r1, r4, lsl #20
 *   0x080062a2  pop {r4, r5, r6, pc}
 *   0x080062a4  orr r1, r1, #0x100000
 *   0x080062a8  mov.w lr, #0
 *   0x080062ac  subs r4, #1
 *   0x080062ae  bgt.w #0x8006408
 *   0x080062b2  cmn.w r4, #0x36
 *   0x080062b6  ittt le
 *   0x080062b8  movs r0, #0
 *   0x080062ba  and r1, r1, #0x80000000
 *   0x080062be  pop {r4, r5, r6, pc}
 *   0x080062c0  rsb.w r4, r4, #0
 *   0x080062c4  subs r4, #0x20
 *   0x080062c6  bge #0x8006334
 *   0x080062c8  adds r4, #0xc
 *   0x080062ca  bgt #0x8006304
 *   0x080062cc  add.w r4, r4, #0x14
 *   0x080062d0  rsb.w r5, r4, #0x20
 *   0x080062d4  lsl.w r3, r0, r5
 *   0x080062d8  lsr.w r0, r0, r4
 *   0x080062dc  lsl.w r2, r1, r5
 *   0x080062e0  orr.w r0, r0, r2
 *   0x080062e4  and r2, r1, #0x80000000
 *   0x080062e8  bic r1, r1, #0x80000000
 *   0x080062ec  adds.w r0, r0, r3, lsr #31
 *   0x080062f0  lsr.w r6, r1, r4
 *   0x080062f4  adc.w r1, r2, r6
 *   0x080062f8  orrs.w lr, lr, r3, lsl #1
 *   0x080062fc  it eq
 *   0x080062fe  bic.w r0, r0, r3, lsr #31
 *   0x08006302  pop {r4, r5, r6, pc}
 *   0x08006304  rsb.w r4, r4, #0xc
 *   0x08006308  rsb.w r5, r4, #0x20
 *   0x0800630c  lsl.w r3, r0, r4
 *   0x08006310  lsr.w r0, r0, r5
 *   0x08006314  lsl.w r2, r1, r4
 *   0x08006318  orr.w r0, r0, r2
 *   0x0800631c  and r1, r1, #0x80000000
 *   0x08006320  adds.w r0, r0, r3, lsr #31
 *   0x08006324  adc r1, r1, #0
 *   0x08006328  orrs.w lr, lr, r3, lsl #1
 *   0x0800632c  it eq
 *   0x0800632e  bic.w r0, r0, r3, lsr #31
 *   0x08006332  pop {r4, r5, r6, pc}
 *   0x08006334  rsb.w r5, r4, #0x20
 *   0x08006338  lsl.w r2, r0, r5
 *   0x0800633c  orr.w lr, lr, r2
 *   0x08006340  lsr.w r3, r0, r4
 *   0x08006344  lsl.w r2, r1, r5
 *   0x08006348  orr.w r3, r3, r2
 *   0x0800634c  lsr.w r0, r1, r4
 *   0x08006350  and r1, r1, #0x80000000
 *   0x08006354  lsr.w r2, r1, r4
 *   0x08006358  bic.w r0, r0, r2
 *   0x0800635c  add.w r0, r0, r3, lsr #31
 *   0x08006360  orrs.w lr, lr, r3, lsl #1
 *   0x08006364  it eq
 *   0x08006366  bic.w r0, r0, r3, lsr #31
 *   0x0800636a  pop {r4, r5, r6, pc}
 *   0x08006408  and r1, r1, #0x80000000
 *   0x0800640c  orr r1, r1, #0x7f000000
 *   0x08006410  orr r1, r1, #0xf00000
 *   0x08006414  mov.w r0, #0
 *   0x08006418  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080063ac(uint32_t, uint32_t, uint32_t, uint32_t);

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
__attribute__((section(".text.func_080061d0"), used))
uint32_t boot_080061d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L080061d0;
L080061d0:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r12 = 0x000000FFu;
    r12 = (r12 | 0x00000700u);
    r4 = (r12 & sh_lsr(r1, 20u));
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* ittte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r5 = (r12 & sh_lsr(r3, 20u));
        _res = r5;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (!fZ) {
        _res = (r4 ^ r12);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (!fZ) {
        _res = (r5 ^ r12);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (fZ) {
        r0 = ext_080063ac(r0, r1, r2, r3);
    }
    r4 = r4 + r5;
    r6 = (r1 ^ r3);
    r1 = (r1 & ~sh_lsl(r12, 21u));
    r3 = (r3 & ~sh_lsl(r12, 21u));
    r5 = (r0 | sh_lsl(r1, 12u));
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r5 = (r2 | sh_lsl(r3, 12u));
        _res = r5;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    r1 = (r1 | 0x00100000u);
    r3 = (r3 | 0x00100000u);
    if (fZ) goto L08006284;
L08006212:
    { uint64_t _p = (uint64_t)r0 * (uint64_t)r2; r12 = (uint32_t)_p; lr_ = (uint32_t)(_p >> 32); }
    r5 = 0x00000000u;
    { uint64_t _p = (((uint64_t)r5 << 32) | (uint64_t)lr_) + (uint64_t)r1 * (uint64_t)r2; lr_ = (uint32_t)_p; r5 = (uint32_t)(_p >> 32); }
    r2 = (r6 & 0x80000000u);
    { uint64_t _p = (((uint64_t)r5 << 32) | (uint64_t)lr_) + (uint64_t)r0 * (uint64_t)r3; lr_ = (uint32_t)_p; r5 = (uint32_t)(_p >> 32); }
    r6 = 0x00000000u;
    { uint64_t _p = (((uint64_t)r6 << 32) | (uint64_t)r5) + (uint64_t)r1 * (uint64_t)r3; r5 = (uint32_t)_p; r6 = (uint32_t)(_p >> 32); }
    _res = (r12 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        lr_ = (lr_ | 0x00000001u);
    }
    r4 = r4 - 0x000000FFu;
    { int64_t _d = (int64_t)(r6) - (0x00000200u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000200u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r4) - (0x00000300u) - (1 - fC);
      _res = (uint32_t)_d; }
    r4 = _res;
    if (fC) goto L08006250;
L08006246:
    lr_ = sh_lsl(lr_, 0x00000001u);
    _res = lr_;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r5) + (r5) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r6) + (r6) + fC;
      _res = (uint32_t)_s; }
    r6 = _res;
L08006250:
    r1 = (r2 | sh_lsl(r6, 11u));
    r1 = (r1 | sh_lsr(r5, 21u));
    r0 = r5 << (0x0000000Bu & 0xFFu);
    r0 = (r0 | sh_lsr(lr_, 21u));
    lr_ = lr_ << (0x0000000Bu & 0xFFu);
    { int64_t _d = (int64_t)(r4) - (0x000000FDu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x000000FDu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        { int64_t _d = (int64_t)(r12) - (0x00000700u);
          _res = (uint32_t)_d; fC = (_d >= 0);
          fV = (int)((((r12) ^ (0x00000700u)) & ((r12) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if ((fC && !fZ)) goto L080062ae;
L08006270:
    { int64_t _d = (int64_t)(lr_) - (0x80000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (0x80000000u)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        lr_ = sh_lsr(r0, 0x00000001u);
        _res = lr_;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    { uint64_t _s = (uint64_t)(r0) + (0x00000000u) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (sh_lsl(r4, 20u)) + fC;
      _res = (uint32_t)_s; }
    r1 = _res;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08006284:
    r6 = (r6 & 0x80000000u);
    r1 = (r6 | r1);
    r0 = (r0 | r2);
    r1 = (r1 ^ r3);
    { int64_t _d = (int64_t)(r4) - (sh_lsr(r12, 1u));
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (sh_lsr(r12, 1u))) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fZ && (fN == fV))) {
        { int64_t _d = (int64_t)(r12) - (r4);
          _res = (uint32_t)_d; fC = (_d >= 0);
          fV = (int)((((r12) ^ (r4)) & ((r12) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
        r5 = _res;
    }
    if ((!fZ && (fN == fV))) {
        r1 = (r1 | sh_lsl(r4, 20u));
    }
    if ((!fZ && (fN == fV))) {
        r4 = *(uint32_t *)(_frame + 1008);
        r5 = *(uint32_t *)(_frame + 1012);
        r6 = *(uint32_t *)(_frame + 1016);
        return r0;
    }
L080062a4:
    r1 = (r1 | 0x00100000u);
    lr_ = 0x00000000u;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L080062ae:
    if ((!fZ && (fN == fV))) goto L08006408;
L080062b2:
    { uint64_t _s = (uint64_t)(r4) + (0x00000036u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000036u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r0 = 0x00000000u;
    }
    if ((fZ || (fN != fV))) {
        r1 = (r1 & 0x80000000u);
    }
    if ((fZ || (fN != fV))) {
        r4 = *(uint32_t *)(_frame + 1008);
        r5 = *(uint32_t *)(_frame + 1012);
        r6 = *(uint32_t *)(_frame + 1016);
        return r0;
    }
L080062c0:
    r4 = 0x00000000u - r4;
    { int64_t _d = (int64_t)(r4) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000020u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((fN == fV)) goto L08006334;
L080062c8:
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((!fZ && (fN == fV))) goto L08006304;
L080062cc:
    r4 = r4 + 0x00000014u;
    r5 = 0x00000020u - r4;
    r3 = r0 << (r5 & 0xFFu);
    r0 = r0 >> (r4 & 0xFFu);
    r2 = r1 << (r5 & 0xFFu);
    r0 = (r0 | r2);
    r2 = (r1 & 0x80000000u);
    r1 = (r1 & ~0x80000000u);
    { uint64_t _s = (uint64_t)(r0) + (sh_lsr(r3, 31u));
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((sh_lsr(r3, 31u)) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r6 = r1 >> (r4 & 0xFFu);
    { uint64_t _s = (uint64_t)(r2) + (r6) + fC;
      _res = (uint32_t)_s; }
    r1 = _res;
    lr_ = (lr_ | sh_lsl(r3, 1u));
    _res = lr_;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 & ~sh_lsr(r3, 31u));
    }
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08006304:
    r4 = 0x0000000Cu - r4;
    r5 = 0x00000020u - r4;
    r3 = r0 << (r4 & 0xFFu);
    r0 = r0 >> (r5 & 0xFFu);
    r2 = r1 << (r4 & 0xFFu);
    r0 = (r0 | r2);
    r1 = (r1 & 0x80000000u);
    { uint64_t _s = (uint64_t)(r0) + (sh_lsr(r3, 31u));
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((sh_lsr(r3, 31u)) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000000u) + fC;
      _res = (uint32_t)_s; }
    r1 = _res;
    lr_ = (lr_ | sh_lsl(r3, 1u));
    _res = lr_;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 & ~sh_lsr(r3, 31u));
    }
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08006334:
    r5 = 0x00000020u - r4;
    r2 = r0 << (r5 & 0xFFu);
    lr_ = (lr_ | r2);
    r3 = r0 >> (r4 & 0xFFu);
    r2 = r1 << (r5 & 0xFFu);
    r3 = (r3 | r2);
    r0 = r1 >> (r4 & 0xFFu);
    r1 = (r1 & 0x80000000u);
    r2 = r1 >> (r4 & 0xFFu);
    r0 = (r0 & ~r2);
    r0 = r0 + sh_lsr(r3, 31u);
    lr_ = (lr_ | sh_lsl(r3, 1u));
    _res = lr_;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 & ~sh_lsr(r3, 31u));
    }
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08006408:
    r1 = (r1 & 0x80000000u);
    r1 = (r1 | 0x7F000000u);
    r1 = (r1 | 0x00F00000u);
    r0 = 0x00000000u;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
