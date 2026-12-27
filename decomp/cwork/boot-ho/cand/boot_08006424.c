/*
 * boot_08006424 — boot region, flash 0x08006424, entry of shared-body
 * unit span [0x08005E64, 0x080065F4).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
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
 *   0x08006424  push {r4, r5, r6, lr}
 *   0x08006426  mov.w ip, #0xff
 *   0x0800642a  orr ip, ip, #0x700
 *   0x0800642e  ands.w r4, ip, r1, lsr #20
 *   0x08006432  ittte ne
 *   0x08006434  ands.w r5, ip, r3, lsr #20
 *   0x08006438  teq.w r4, ip
 *   0x0800643c  teq.w r5, ip
 *   0x08006440  bl #0x8006592
 *   0x08006444  sub.w r4, r4, r5
 *   0x08006448  eor.w lr, r1, r3
 *   0x0800644c  orrs.w r5, r2, r3, lsl #12
 *   0x08006450  lsl.w r1, r1, #0xc
 *   0x08006454  beq.w #0x8006568
 *   0x08006458  lsl.w r3, r3, #0xc
 *   0x0800645c  mov.w r5, #0x10000000
 *   0x08006460  orr.w r3, r5, r3, lsr #4
 *   0x08006464  orr.w r3, r3, r2, lsr #24
 *   0x08006468  lsl.w r2, r2, #8
 *   0x0800646c  orr.w r5, r5, r1, lsr #4
 *   0x08006470  orr.w r5, r5, r0, lsr #24
 *   0x08006474  lsl.w r6, r0, #8
 *   0x08006478  and r1, lr, #0x80000000
 *   0x0800647c  cmp r5, r3
 *   0x0800647e  it eq
 *   0x08006480  cmp r6, r2
 *   0x08006482  adc r4, r4, #0xfd
 *   0x08006486  add.w r4, r4, #0x300
 *   0x0800648a  bhs #0x8006492
 *   0x0800648c  lsrs r3, r3, #1
 *   0x0800648e  rrx r2, r2
 *   0x08006492  subs r6, r6, r2
 *   0x08006494  sbc.w r5, r5, r3
 *   0x08006498  lsrs r3, r3, #1
 *   0x0800649a  rrx r2, r2
 *   0x0800649e  mov.w r0, #0x100000
 *   0x080064a2  mov.w ip, #0x80000
 *   0x080064a6  subs.w lr, r6, r2
 *   0x080064aa  sbcs.w lr, r5, r3
 *   0x080064ae  ittt hs
 *   0x080064b0  subs r6, r6, r2
 *   0x080064b2  mov r5, lr
 *   0x080064b4  orr.w r0, r0, ip
 *   0x080064b8  lsrs r3, r3, #1
 *   0x080064ba  rrx r2, r2
 *   0x080064be  subs.w lr, r6, r2
 *   0x080064c2  sbcs.w lr, r5, r3
 *   0x080064c6  ittt hs
 *   0x080064c8  subs r6, r6, r2
 *   0x080064ca  mov r5, lr
 *   0x080064cc  orr.w r0, r0, ip, lsr #1
 *   0x080064d0  lsrs r3, r3, #1
 *   0x080064d2  rrx r2, r2
 *   0x080064d6  subs.w lr, r6, r2
 *   0x080064da  sbcs.w lr, r5, r3
 *   0x080064de  ittt hs
 *   0x080064e0  subs r6, r6, r2
 *   0x080064e2  mov r5, lr
 *   0x080064e4  orr.w r0, r0, ip, lsr #2
 *   0x080064e8  lsrs r3, r3, #1
 *   0x080064ea  rrx r2, r2
 *   0x080064ee  subs.w lr, r6, r2
 *   0x080064f2  sbcs.w lr, r5, r3
 *   0x080064f6  ittt hs
 *   0x080064f8  subs r6, r6, r2
 *   0x080064fa  mov r5, lr
 *   0x080064fc  orr.w r0, r0, ip, lsr #3
 *   0x08006500  orrs.w lr, r5, r6
 *   0x08006504  beq #0x8006538
 *   0x08006506  lsl.w r5, r5, #4
 *   0x0800650a  orr.w r5, r5, r6, lsr #28
 *   0x0800650e  lsl.w r6, r6, #4
 *   0x08006512  lsl.w r3, r3, #3
 *   0x08006516  orr.w r3, r3, r2, lsr #29
 *   0x0800651a  lsl.w r2, r2, #3
 *   0x0800651e  lsrs.w ip, ip, #4
 *   0x08006522  bne #0x80064a6
 *   0x08006524  tst.w r1, #0x100000
 *   0x08006528  bne #0x8006542
 *   0x0800652a  orr.w r1, r1, r0
 *   0x0800652e  mov.w r0, #0
 *   0x08006532  mov.w ip, #-0x80000000
 *   0x08006536  b #0x80064a6
 *   0x08006538  tst.w r1, #0x100000
 *   0x0800653c  itt eq
 *   0x0800653e  orrs r1, r0
 *   0x08006540  movs r0, #0
 *   0x08006542  subs.w ip, r4, #0xfd
 *   0x08006546  it hi
 *   0x08006548  cmp.w ip, #0x700
 *   0x0800654c  bhi.w #0x80062ae
 *   0x08006550  subs.w ip, r5, r3
 *   0x08006554  itt eq
 *   0x08006556  subs.w ip, r6, r2
 *   0x0800655a  lsrs.w ip, r0, #1
 *   0x0800655e  adcs r0, r0, #0
 *   0x08006562  adc.w r1, r1, r4, lsl #20
 *   0x08006566  pop {r4, r5, r6, pc}
 *   0x08006568  and lr, lr, #0x80000000
 *   0x0800656c  orr.w r1, lr, r1, lsr #12
 *   0x08006570  adds.w r4, r4, ip, lsr #1
 *   0x08006574  ittt gt
 *   0x08006576  rsbs r5, r4, ip
 *   0x0800657a  orr.w r1, r1, r4, lsl #20
 *   0x0800657e  pop {r4, r5, r6, pc}
 *   0x08006580  orr r1, r1, #0x100000
 *   0x08006584  mov.w lr, #0
 *   0x08006588  subs r4, #1
 *   0x0800658a  b #0x80062ae
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08006592(uint32_t, uint32_t, uint32_t, uint32_t);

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
__attribute__((section(".text.func_08006424"), used))
uint32_t boot_08006424(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08006424;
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
L08006424:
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
        r0 = ext_08006592(r0, r1, r2, r3);
    }
    r4 = r4 - r5;
    lr_ = (r1 ^ r3);
    r5 = (r2 | sh_lsl(r3, 12u));
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = r1 << (0x0000000Cu & 0xFFu);
    if (fZ) goto L08006568;
L08006458:
    r3 = r3 << (0x0000000Cu & 0xFFu);
    r5 = 0x10000000u;
    r3 = (r5 | sh_lsr(r3, 4u));
    r3 = (r3 | sh_lsr(r2, 24u));
    r2 = r2 << (0x00000008u & 0xFFu);
    r5 = (r5 | sh_lsr(r1, 4u));
    r5 = (r5 | sh_lsr(r0, 24u));
    r6 = r0 << (0x00000008u & 0xFFu);
    r1 = (lr_ & 0x80000000u);
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        { int64_t _d = (int64_t)(r6) - (r2);
          _res = (uint32_t)_d; fC = (_d >= 0);
          fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    { uint64_t _s = (uint64_t)(r4) + (0x000000FDu) + fC;
      _res = (uint32_t)_s; }
    r4 = _res;
    r4 = r4 + 0x00000300u;
    if (fC) goto L08006492;
L0800648c:
    r3 = sh_lsr(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_rrx(r2, fC);
L08006492:
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { int64_t _d = (int64_t)(r5) - (r3) - (1 - fC);
      _res = (uint32_t)_d; }
    r5 = _res;
    r3 = sh_lsr(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_rrx(r2, fC);
    r0 = 0x00100000u;
    r12 = 0x00080000u;
L080064a6:
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    { int64_t _d = (int64_t)(r5) - (r3) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r6 = r6 - r2;
    }
    if (fC) {
        r5 = lr_;
    }
    if (fC) {
        r0 = (r0 | r12);
    }
    r3 = sh_lsr(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_rrx(r2, fC);
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    { int64_t _d = (int64_t)(r5) - (r3) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r6 = r6 - r2;
    }
    if (fC) {
        r5 = lr_;
    }
    if (fC) {
        r0 = (r0 | sh_lsr(r12, 1u));
    }
    r3 = sh_lsr(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_rrx(r2, fC);
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    { int64_t _d = (int64_t)(r5) - (r3) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r6 = r6 - r2;
    }
    if (fC) {
        r5 = lr_;
    }
    if (fC) {
        r0 = (r0 | sh_lsr(r12, 2u));
    }
    r3 = sh_lsr(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_rrx(r2, fC);
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    { int64_t _d = (int64_t)(r5) - (r3) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r6 = r6 - r2;
    }
    if (fC) {
        r5 = lr_;
    }
    if (fC) {
        r0 = (r0 | sh_lsr(r12, 3u));
    }
    lr_ = (r5 | r6);
    _res = lr_;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08006538;
L08006506:
    r5 = r5 << (0x00000004u & 0xFFu);
    r5 = (r5 | sh_lsr(r6, 28u));
    r6 = r6 << (0x00000004u & 0xFFu);
    r3 = r3 << (0x00000003u & 0xFFu);
    r3 = (r3 | sh_lsr(r2, 29u));
    r2 = r2 << (0x00000003u & 0xFFu);
    r12 = sh_lsr(r12, 0x00000004u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L080064a6;
L08006524:
    _res = (r1 & 0x00100000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08006542;
L0800652a:
    r1 = (r1 | r0);
    r0 = 0x00000000u;
    r12 = 0x80000000u;
    goto L080064a6;
L08006538:
    _res = (r1 & 0x00100000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = (r1 | r0);
    }
    if (fZ) {
        r0 = 0x00000000u;
    }
L08006542:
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
L08006550:
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = _res;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        { int64_t _d = (int64_t)(r6) - (r2);
          _res = (uint32_t)_d; fC = (_d >= 0);
          fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
        r12 = _res;
    }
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
      _res = (uint32_t)_s; }
    r1 = _res;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08006568:
    lr_ = (lr_ & 0x80000000u);
    r1 = (lr_ | sh_lsr(r1, 12u));
    { uint64_t _s = (uint64_t)(r4) + (sh_lsr(r12, 1u));
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((sh_lsr(r12, 1u)) ^ _res)) >> 31) & 1; }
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
L08006580:
    r1 = (r1 | 0x00100000u);
    lr_ = 0x00000000u;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L080062ae;
    return r0;
}
