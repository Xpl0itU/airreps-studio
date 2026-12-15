/*
 * func_081ca1ac — S865 CM4 image, flash 0x081CA1AC, 632 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081ca1ac  push {r4, r5, lr}
 *   0x081ca1ae  lsl.w r4, r1, #1
 *   0x081ca1b2  lsl.w r5, r3, #1
 *   0x081ca1b6  teq.w r4, r5
 *   0x081ca1ba  it eq
 *   0x081ca1bc  teq.w r0, r2
 *   0x081ca1c0  itttt ne
 *   0x081ca1c2  orrs.w ip, r4, r0
 *   0x081ca1c6  orrs.w ip, r5, r2
 *   0x081ca1ca  mvns.w ip, r4, asr #21
 *   0x081ca1ce  mvns.w ip, r5, asr #21
 *   0x081ca1d2  beq.w #0x81ca39a
 *   0x081ca1d6  lsr.w r4, r4, #0x15
 *   0x081ca1da  rsbs r5, r4, r5, lsr #21
 *   0x081ca1de  it lt
 *   0x081ca1e0  rsbs r5, r5, #0
 *   0x081ca1e2  ble #0x81ca1fe
 *   0x081ca1e4  add r4, r5
 *   0x081ca1e6  eor.w r2, r0, r2
 *   0x081ca1ea  eor.w r3, r1, r3
 *   0x081ca1ee  eor.w r0, r2, r0
 *   0x081ca1f2  eor.w r1, r3, r1
 *   0x081ca1f6  eor.w r2, r0, r2
 *   0x081ca1fa  eor.w r3, r1, r3
 *   0x081ca1fe  cmp r5, #0x36
 *   0x081ca200  it hi
 *   0x081ca202  pop {r4, r5, pc}
 *   0x081ca204  tst.w r1, #-0x80000000
 *   0x081ca208  lsl.w r1, r1, #0xc
 *   0x081ca20c  mov.w ip, #0x100000
 *   0x081ca210  orr.w r1, ip, r1, lsr #12
 *   0x081ca214  beq #0x81ca21c
 *   0x081ca216  rsbs r0, r0, #0
 *   0x081ca218  sbc.w r1, r1, r1, lsl #1
 *   0x081ca21c  tst.w r3, #-0x80000000
 *   0x081ca220  lsl.w r3, r3, #0xc
 *   0x081ca224  orr.w r3, ip, r3, lsr #12
 *   0x081ca228  beq #0x81ca230
 *   0x081ca22a  rsbs r2, r2, #0
 *   0x081ca22c  sbc.w r3, r3, r3, lsl #1
 *   0x081ca230  teq.w r4, r5
 *   0x081ca234  beq.w #0x81ca386
 *   0x081ca238  sub.w r4, r4, #1
 *   0x081ca23c  rsbs.w lr, r5, #0x20
 *   0x081ca240  blt #0x81ca25e
 *   0x081ca242  lsl.w ip, r2, lr
 *   0x081ca246  lsr.w r2, r2, r5
 *   0x081ca24a  adds r0, r0, r2
 *   0x081ca24c  adc r1, r1, #0
 *   0x081ca250  lsl.w r2, r3, lr
 *   0x081ca254  adds r0, r0, r2
 *   0x081ca256  asr.w r3, r3, r5
 *   0x081ca25a  adcs r1, r3
 *   0x081ca25c  b #0x81ca27c
 *   0x081ca25e  sub.w r5, r5, #0x20
 *   0x081ca262  add.w lr, lr, #0x20
 *   0x081ca266  cmp r2, #1
 *   0x081ca268  lsl.w ip, r3, lr
 *   0x081ca26c  it hs
 *   0x081ca26e  orr ip, ip, #2
 *   0x081ca272  asr.w r3, r3, r5
 *   0x081ca276  adds r0, r0, r3
 *   0x081ca278  adcs.w r1, r1, r3, asr #31
 *   0x081ca27c  and r5, r1, #0x80000000
 *   0x081ca280  bpl #0x81ca292
 *   0x081ca282  mov.w lr, #0
 *   0x081ca286  rsbs.w ip, ip, #0
 *   0x081ca28a  sbcs.w r0, lr, r0
 *   0x081ca28e  sbc.w r1, lr, r1
 *   0x081ca292  cmp.w r1, #0x100000
 *   0x081ca296  blo #0x81ca2d0
 *   0x081ca298  cmp.w r1, #0x200000
 *   0x081ca29c  blo #0x81ca2b8
 *   0x081ca29e  lsrs r1, r1, #1
 *   0x081ca2a0  rrxs r0, r0
 *   0x081ca2a4  rrx ip, ip
 *   0x081ca2a8  add.w r4, r4, #1
 *   0x081ca2ac  lsl.w r2, r4, #0x15
 *   0x081ca2b0  cmn.w r2, #0x400000
 *   0x081ca2b4  bhs.w #0x81ca3ec
 *   0x081ca2b8  cmp.w ip, #-0x80000000
 *   0x081ca2bc  it eq
 *   0x081ca2be  lsrs.w ip, r0, #1
 *   0x081ca2c2  adcs r0, r0, #0
 *   0x081ca2c6  adc.w r1, r1, r4, lsl #20
 *   0x081ca2ca  orr.w r1, r1, r5
 *   0x081ca2ce  pop {r4, r5, pc}
 *   0x081ca2d0  lsls.w ip, ip, #1
 *   0x081ca2d4  adcs r0, r0
 *   0x081ca2d6  adc.w r1, r1, r1
 *   0x081ca2da  subs r4, #1
 *   0x081ca2dc  it hs
 *   0x081ca2de  cmp.w r1, #0x100000
 *   0x081ca2e2  bhs #0x81ca2b8
 *   0x081ca2e4  teq.w r1, #0
 *   0x081ca2e8  itt eq
 *   0x081ca2ea  mov r1, r0
 *   0x081ca2ec  movs r0, #0
 *   0x081ca2ee  clz r3, r1
 *   0x081ca2f2  it eq
 *   0x081ca2f4  adds r3, #0x20
 *   0x081ca2f6  sub.w r3, r3, #0xb
 *   0x081ca2fa  subs.w r2, r3, #0x20
 *   0x081ca2fe  bge #0x81ca31a
 *   0x081ca300  adds r2, #0xc
 *   0x081ca302  ble #0x81ca316
 *   0x081ca304  add.w ip, r2, #0x14
 *   0x081ca308  rsb.w r2, r2, #0xc
 *   0x081ca30c  lsl.w r0, r1, ip
 *   0x081ca310  lsr.w r1, r1, r2
 *   0x081ca314  b #0x81ca330
 *   0x081ca316  add.w r2, r2, #0x14
 *   0x081ca31a  it le
 *   0x081ca31c  rsb.w ip, r2, #0x20
 *   0x081ca320  lsl.w r1, r1, r2
 *   0x081ca324  lsr.w ip, r0, ip
 *   0x081ca328  itt le
 *   0x081ca32a  orr.w r1, r1, ip
 *   0x081ca32e  lsls r0, r2
 *   0x081ca330  subs r4, r4, r3
 *   0x081ca332  ittt ge
 *   0x081ca334  add.w r1, r1, r4, lsl #20
 *   0x081ca338  orrs r1, r5
 *   0x081ca33a  pop {r4, r5, pc}
 *   0x081ca33c  mvn.w r4, r4
 *   0x081ca340  subs r4, #0x1f
 *   0x081ca342  bge #0x81ca37e
 *   0x081ca344  adds r4, #0xc
 *   0x081ca346  bgt #0x81ca366
 *   0x081ca348  add.w r4, r4, #0x14
 *   0x081ca34c  rsb.w r2, r4, #0x20
 *   0x081ca350  lsr.w r0, r0, r4
 *   0x081ca354  lsl.w r3, r1, r2
 *   0x081ca358  orr.w r0, r0, r3
 *   0x081ca35c  lsr.w r3, r1, r4
 *   0x081ca360  orr.w r1, r5, r3
 *   0x081ca364  pop {r4, r5, pc}
 *   0x081ca366  rsb.w r4, r4, #0xc
 *   0x081ca36a  rsb.w r2, r4, #0x20
 *   0x081ca36e  lsr.w r0, r0, r2
 *   0x081ca372  lsl.w r3, r1, r4
 *   0x081ca376  orr.w r0, r0, r3
 *   0x081ca37a  mov r1, r5
 *   0x081ca37c  pop {r4, r5, pc}
 *   0x081ca37e  lsr.w r0, r1, r4
 *   0x081ca382  mov r1, r5
 *   0x081ca384  pop {r4, r5, pc}
 *   0x081ca386  teq.w r4, #0
 *   0x081ca38a  eor r3, r3, #0x100000
 *   0x081ca38e  itte eq
 *   0x081ca390  eor r1, r1, #0x100000
 *   0x081ca394  adds r4, #1
 *   0x081ca396  subs r5, #1
 *   0x081ca398  b #0x81ca238
 *   0x081ca39a  mvns.w ip, r4, asr #21
 *   0x081ca39e  it ne
 *   0x081ca3a0  mvns.w ip, r5, asr #21
 *   0x081ca3a4  beq #0x81ca3fa
 *   0x081ca3a6  teq.w r4, r5
 *   0x081ca3aa  it eq
 *   0x081ca3ac  teq.w r0, r2
 *   0x081ca3b0  beq #0x81ca3be
 *   0x081ca3b2  orrs.w ip, r4, r0
 *   0x081ca3b6  itt eq
 *   0x081ca3b8  mov r1, r3
 *   0x081ca3ba  mov r0, r2
 *   0x081ca3bc  pop {r4, r5, pc}
 *   0x081ca3be  teq.w r1, r3
 *   0x081ca3c2  ittt ne
 *   0x081ca3c4  movs r1, #0
 *   0x081ca3c6  movs r0, #0
 *   0x081ca3c8  pop {r4, r5, pc}
 *   0x081ca3ca  lsrs.w ip, r4, #0x15
 *   0x081ca3ce  bne #0x81ca3dc
 *   0x081ca3d0  lsls r0, r0, #1
 *   0x081ca3d2  adcs r1, r1
 *   0x081ca3d4  it hs
 *   0x081ca3d6  orr r1, r1, #0x80000000
 *   0x081ca3da  pop {r4, r5, pc}
 *   0x081ca3dc  adds.w r4, r4, #0x400000
 *   0x081ca3e0  itt lo
 *   0x081ca3e2  add.w r1, r1, #0x100000
 *   0x081ca3e6  pop {r4, r5, pc}
 *   0x081ca3e8  and r5, r1, #0x80000000
 *   0x081ca3ec  orr r1, r5, #0x7f000000
 *   0x081ca3f0  orr r1, r1, #0xf00000
 *   0x081ca3f4  mov.w r0, #0
 *   0x081ca3f8  pop {r4, r5, pc}
 *   0x081ca3fa  mvns.w ip, r4, asr #21
 *   0x081ca3fe  itte ne
 *   0x081ca400  mov r1, r3
 *   0x081ca402  mov r0, r2
 *   0x081ca404  mvns.w ip, r5, asr #21
 *   0x081ca408  itt ne
 *   0x081ca40a  mov r3, r1
 *   0x081ca40c  mov r2, r0
 *   0x081ca40e  orrs.w r4, r0, r1, lsl #12
 *   0x081ca412  itte eq
 *   0x081ca414  orrs.w r5, r2, r3, lsl #12
 *   0x081ca418  teq.w r1, r3
 *   0x081ca41c  orr r1, r1, #0x80000
 *   0x081ca420  pop {r4, r5, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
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
uint32_t func_081ca1ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ca1ac;
L081ca1ac:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r1 << (0x00000001u & 0xFFu);
    r5 = r3 << (0x00000001u & 0xFFu);
    _res = (r4 ^ r5);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        _res = (r0 ^ r2);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r12 = (r4 | r0);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (!fZ) {
        r12 = (r5 | r2);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (!fZ) {
        r12 = ~sh_asr(r4, 21u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (!fZ) {
        r12 = ~sh_asr(r5, 21u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (fZ) goto L081ca39a;
L081ca1d6:
    r4 = r4 >> (0x00000015u & 0xFFu);
    { int64_t _d = (int64_t)(sh_lsr(r5, 21u)) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((sh_lsr(r5, 21u)) ^ (r4)) & ((sh_lsr(r5, 21u)) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r5 = 0x00000000u - r5;
    }
    if ((fZ || (fN != fV))) goto L081ca1fe;
L081ca1e4:
    r4 = r4 + r5;
    r2 = (r0 ^ r2);
    r3 = (r1 ^ r3);
    r0 = (r2 ^ r0);
    r1 = (r3 ^ r1);
    r2 = (r0 ^ r2);
    r3 = (r1 ^ r3);
L081ca1fe:
    { int64_t _d = (int64_t)(r5) - (0x00000036u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000036u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r4 = *(uint32_t *)(_frame + 1012);
        r5 = *(uint32_t *)(_frame + 1016);
        return r0;
    }
L081ca204:
    _res = (r1 & 0x80000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 << (0x0000000Cu & 0xFFu);
    r12 = 0x00100000u;
    r1 = (r12 | sh_lsr(r1, 12u));
    if (fZ) goto L081ca21c;
L081ca216:
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r1) - (sh_lsl(r1, 1u)) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (sh_lsl(r1, 1u))) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
L081ca21c:
    _res = (r3 & 0x80000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 << (0x0000000Cu & 0xFFu);
    r3 = (r12 | sh_lsr(r3, 12u));
    if (fZ) goto L081ca230;
L081ca22a:
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r3) - (sh_lsl(r3, 1u)) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (sh_lsl(r3, 1u))) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L081ca230:
    _res = (r4 ^ r5);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ca386;
L081ca238:
    r4 = r4 - 0x00000001u;
    { int64_t _d = (int64_t)(0x00000020u) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000020u) ^ (r5)) & ((0x00000020u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    if ((fN != fV)) goto L081ca25e;
L081ca242:
    r12 = r2 << (lr_ & 0xFFu);
    r2 = r2 >> (r5 & 0xFFu);
    { uint64_t _s = (uint64_t)(r0) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000000u) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = r3 << (lr_ & 0xFFu);
    { uint64_t _s = (uint64_t)(r0) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r3 = (uint32_t)((int32_t)r3 >> (r5 & 0xFFu));
    { uint64_t _s = (uint64_t)(r1) + (r3) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L081ca27c;
L081ca25e:
    r5 = r5 - 0x00000020u;
    lr_ = lr_ + 0x00000020u;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = r3 << (lr_ & 0xFFu);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r12 = (r12 | 0x00000002u);
    }
    r3 = (uint32_t)((int32_t)r3 >> (r5 & 0xFFu));
    { uint64_t _s = (uint64_t)(r0) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (sh_asr(r3, 31u)) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((sh_asr(r3, 31u)) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
L081ca27c:
    r5 = (r1 & 0x80000000u);
    if (!fN) goto L081ca292;
L081ca282:
    lr_ = 0x00000000u;
    { int64_t _d = (int64_t)(0x00000000u) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r12)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = _res;
    { int64_t _d = (int64_t)(lr_) - (r0) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r0)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(lr_) - (r1) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r1)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
L081ca292:
    { int64_t _d = (int64_t)(r1) - (0x00100000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00100000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L081ca2d0;
L081ca298:
    { int64_t _d = (int64_t)(r1) - (0x00200000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00200000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L081ca2b8;
L081ca29e:
    r1 = sh_lsr(r1, 0x00000001u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = sh_rrx(r0, fC);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r12 = sh_rrx(r12, fC);
    r4 = r4 + 0x00000001u;
    r2 = r4 << (0x00000015u & 0xFFu);
    { uint64_t _s = (uint64_t)(r2) + (0x00400000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00400000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L081ca3ec;
L081ca2b8:
    { int64_t _d = (int64_t)(r12) - (0x80000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x80000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r12 = sh_lsr(r0, 0x00000001u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    { uint64_t _s = (uint64_t)(r0) + (0x00000000u) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (sh_lsl(r4, 20u)) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((sh_lsl(r4, 20u)) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = (r1 | r5);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca2d0:
    r12 = sh_lsl(r12, 0x00000001u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r0) + (r0) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (r1) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        { int64_t _d = (int64_t)(r1) - (0x00100000u);
          _res = (uint32_t)_d; fC = (_d >= 0);
          fV = (int)((((r1) ^ (0x00100000u)) & ((r1) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (fC) goto L081ca2b8;
L081ca2e4:
    _res = (r1 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = r0;
    }
    if (fZ) {
        r0 = 0x00000000u;
    }
    r3 = r1 ? (uint32_t)__builtin_clz(r1) : 32u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r3 + 0x00000020u;
    }
    r3 = r3 - 0x0000000Bu;
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if ((fN == fV)) goto L081ca31a;
L081ca300:
    { uint64_t _s = (uint64_t)(r2) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if ((fZ || (fN != fV))) goto L081ca316;
L081ca304:
    r12 = r2 + 0x00000014u;
    r2 = 0x0000000Cu - r2;
    r0 = r1 << (r12 & 0xFFu);
    r1 = r1 >> (r2 & 0xFFu);
    goto L081ca330;
L081ca316:
    r2 = r2 + 0x00000014u;
L081ca31a:
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r12 = 0x00000020u - r2;
    }
    r1 = r1 << (r2 & 0xFFu);
    r12 = r0 >> (r12 & 0xFFu);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r1 = (r1 | r12);
    }
    if ((fZ || (fN != fV))) {
        r0 = r0 << (r2 & 0xFFu);
    }
L081ca330:
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r1 = r1 + sh_lsl(r4, 20u);
    }
    if ((fN == fV)) {
        r1 = (r1 | r5);
    }
    if ((fN == fV)) {
        r4 = *(uint32_t *)(_frame + 1012);
        r5 = *(uint32_t *)(_frame + 1016);
        return r0;
    }
L081ca33c:
    r4 = ~r4;
    { int64_t _d = (int64_t)(r4) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000001Fu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((fN == fV)) goto L081ca37e;
L081ca344:
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((!fZ && (fN == fV))) goto L081ca366;
L081ca348:
    r4 = r4 + 0x00000014u;
    r2 = 0x00000020u - r4;
    r0 = r0 >> (r4 & 0xFFu);
    r3 = r1 << (r2 & 0xFFu);
    r0 = (r0 | r3);
    r3 = r1 >> (r4 & 0xFFu);
    r1 = (r5 | r3);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca366:
    r4 = 0x0000000Cu - r4;
    r2 = 0x00000020u - r4;
    r0 = r0 >> (r2 & 0xFFu);
    r3 = r1 << (r4 & 0xFFu);
    r0 = (r0 | r3);
    r1 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca37e:
    r0 = r1 >> (r4 & 0xFFu);
    r1 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca386:
    _res = (r4 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 ^ 0x00100000u);
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = (r1 ^ 0x00100000u);
    }
    if (fZ) {
        r4 = r4 + 0x00000001u;
    }
    if (!fZ) {
        r5 = r5 - 0x00000001u;
    }
    goto L081ca238;
L081ca39a:
    r12 = ~sh_asr(r4, 21u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r12 = ~sh_asr(r5, 21u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (fZ) goto L081ca3fa;
L081ca3a6:
    _res = (r4 ^ r5);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        _res = (r0 ^ r2);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (fZ) goto L081ca3be;
L081ca3b2:
    r12 = (r4 | r0);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = r3;
    }
    if (fZ) {
        r0 = r2;
    }
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca3be:
    _res = (r1 ^ r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = 0x00000000u;
    }
    if (!fZ) {
        r0 = 0x00000000u;
    }
    if (!fZ) {
        r4 = *(uint32_t *)(_frame + 1012);
        r5 = *(uint32_t *)(_frame + 1016);
        return r0;
    }
L081ca3ca:
    r12 = sh_lsr(r4, 0x00000015u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L081ca3dc;
L081ca3d0:
    r0 = sh_lsl(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r1) + (r1) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r1 = (r1 | 0x80000000u);
    }
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca3dc:
    { uint64_t _s = (uint64_t)(r4) + (0x00400000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00400000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r1 = r1 + 0x00100000u;
    }
    if (!fC) {
        r4 = *(uint32_t *)(_frame + 1012);
        r5 = *(uint32_t *)(_frame + 1016);
        return r0;
    }
L081ca3e8:
    r5 = (r1 & 0x80000000u);
L081ca3ec:
    r1 = (r5 | 0x7F000000u);
    r1 = (r1 | 0x00F00000u);
    r0 = 0x00000000u;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca3fa:
    r12 = ~sh_asr(r4, 21u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = r3;
    }
    if (!fZ) {
        r0 = r2;
    }
    if (fZ) {
        r12 = ~sh_asr(r5, 21u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = r1;
    }
    if (!fZ) {
        r2 = r0;
    }
    r4 = (r0 | sh_lsl(r1, 12u));
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r5 = (r2 | sh_lsl(r3, 12u));
        _res = r5;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (fZ) {
        _res = (r1 ^ r3);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (!fZ) {
        r1 = (r1 | 0x00080000u);
    }
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
