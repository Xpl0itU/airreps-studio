/*
 * func_081ca468 — S865 CM4 image, flash 0x081CA468, 578 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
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
 *   0x081ca468  lsls r2, r0, #1
 *   0x081ca46a  asr.w r1, r2, #3
 *   0x081ca46e  rrx r1, r1
 *   0x081ca472  lsl.w r0, r2, #0x1c
 *   0x081ca476  itttt ne
 *   0x081ca478  ands r3, r2, #0xff000000
 *   0x081ca47c  teq.w r3, #-0x1000000
 *   0x081ca480  eor r1, r1, #0x38000000
 *   0x081ca484  bx lr
 *   0x081ca486  bics r2, r2, #0xff000000
 *   0x081ca48a  it eq
 *   0x081ca48c  bx lr
 *   0x081ca48e  teq.w r3, #-0x1000000
 *   0x081ca492  itt eq
 *   0x081ca494  orr r1, r1, #0x80000
 *   0x081ca498  bx lr
 *   0x081ca49a  push {r4, r5, lr}
 *   0x081ca49c  mov.w r4, #0x380
 *   0x081ca4a0  and r5, r1, #0x80000000
 *   0x081ca4a4  bic r1, r1, #0x80000000
 *   0x081ca4a8  b #0x81ca2e4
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
uint32_t func_081ca468(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ca468;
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
L081ca468:
    r2 = sh_lsl(r0, 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = (uint32_t)((int32_t)r2 >> (0x00000003u & 0xFFu));
    r1 = sh_rrx(r1, fC);
    r0 = r2 << (0x0000001Cu & 0xFFu);
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = (r2 & 0xFF000000u);
        _res = r3;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (!fZ) {
        _res = (r3 ^ 0xFF000000u);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (!fZ) {
        r1 = (r1 ^ 0x38000000u);
    }
    if (!fZ) {
        return r0;
    }
L081ca486:
    r2 = (r2 & ~0xFF000000u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        return r0;
    }
L081ca48e:
    _res = (r3 ^ 0xFF000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = (r1 | 0x00080000u);
    }
    if (fZ) {
        return r0;
    }
L081ca49a:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x00000380u;
    r5 = (r1 & 0x80000000u);
    r1 = (r1 & ~0x80000000u);
    goto L081ca2e4;
    return r0;
}
