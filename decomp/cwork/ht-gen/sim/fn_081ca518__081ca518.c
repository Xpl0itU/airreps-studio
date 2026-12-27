/*
 * fn_081ca518 — S865 CM4 image, flash 0x081CA518, 596 bytes
 * (unit extent; census span 586).
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) with the Task HT fold of the
 * internal helper(s) 0x081ca6f4
 * rendered as internal blocks — the helper's contract
 * (results in callee-saved registers, exits through the
 * caller's frame) is not AAPCS and cannot be met by the
 * harness's callee abstraction. From the original:
 *   0x081ca518  push {r4, r5, r6, lr}
 *   0x081ca51a  mov.w ip, #0xff
 *   0x081ca51e  orr ip, ip, #0x700
 *   0x081ca522  ands.w r4, ip, r1, lsr #20
 *   0x081ca526  ittte ne
 *   0x081ca528  ands.w r5, ip, r3, lsr #20
 *   0x081ca52c  teq.w r4, ip
 *   0x081ca530  teq.w r5, ip
 *   0x081ca534  bl #0x81ca6f4
 *   0x081ca538  add r4, r5
 *   0x081ca53a  eor.w r6, r1, r3
 *   0x081ca53e  bic.w r1, r1, ip, lsl #21
 *   0x081ca542  bic.w r3, r3, ip, lsl #21
 *   0x081ca546  orrs.w r5, r0, r1, lsl #12
 *   0x081ca54a  it ne
 *   0x081ca54c  orrs.w r5, r2, r3, lsl #12
 *   0x081ca550  orr r1, r1, #0x100000
 *   0x081ca554  orr r3, r3, #0x100000
 *   0x081ca558  beq #0x81ca5cc
 *   0x081ca55a  umull ip, lr, r0, r2
 *   0x081ca55e  mov.w r5, #0
 *   0x081ca562  umlal lr, r5, r1, r2
 *   0x081ca566  and r2, r6, #0x80000000
 *   0x081ca56a  umlal lr, r5, r0, r3
 *   0x081ca56e  mov.w r6, #0
 *   0x081ca572  umlal r5, r6, r1, r3
 *   0x081ca576  teq.w ip, #0
 *   0x081ca57a  it ne
 *   0x081ca57c  orr lr, lr, #1
 *   0x081ca580  sub.w r4, r4, #0xff
 *   0x081ca584  cmp.w r6, #0x200
 *   0x081ca588  sbc r4, r4, #0x300
 *   0x081ca58c  bhs #0x81ca598
 *   0x081ca58e  lsls.w lr, lr, #1
 *   0x081ca592  adcs r5, r5
 *   0x081ca594  adc.w r6, r6, r6
 *   0x081ca598  orr.w r1, r2, r6, lsl #11
 *   0x081ca59c  orr.w r1, r1, r5, lsr #21
 *   0x081ca5a0  lsl.w r0, r5, #0xb
 *   0x081ca5a4  orr.w r0, r0, lr, lsr #21
 *   0x081ca5a8  lsl.w lr, lr, #0xb
 *   0x081ca5ac  subs.w ip, r4, #0xfd
 *   0x081ca5b0  it hi
 *   0x081ca5b2  cmp.w ip, #0x700
 *   0x081ca5b6  bhi #0x81ca5f6
 *   0x081ca5b8  cmp.w lr, #-0x80000000
 *   0x081ca5bc  it eq
 *   0x081ca5be  lsrs.w lr, r0, #1
 *   0x081ca5c2  adcs r0, r0, #0
 *   0x081ca5c6  adc.w r1, r1, r4, lsl #20
 *   0x081ca5ca  pop {r4, r5, r6, pc}
 *   0x081ca5cc  and r6, r6, #0x80000000
 *   0x081ca5d0  orr.w r1, r6, r1
 *   0x081ca5d4  orr.w r0, r0, r2
 *   0x081ca5d8  eor.w r1, r1, r3
 *   0x081ca5dc  subs.w r4, r4, ip, lsr #1
 *   0x081ca5e0  ittt gt
 *   0x081ca5e2  rsbs r5, r4, ip
 *   0x081ca5e6  orr.w r1, r1, r4, lsl #20
 *   0x081ca5ea  pop {r4, r5, r6, pc}
 *   0x081ca5ec  orr r1, r1, #0x100000
 *   0x081ca5f0  mov.w lr, #0
 *   0x081ca5f4  subs r4, #1
 *   0x081ca5f6  bgt.w #0x81ca750
 *   0x081ca5fa  cmn.w r4, #0x36
 *   0x081ca5fe  ittt le
 *   0x081ca600  movs r0, #0
 *   0x081ca602  and r1, r1, #0x80000000
 *   0x081ca606  pop {r4, r5, r6, pc}
 *   0x081ca608  rsb.w r4, r4, #0
 *   0x081ca60c  subs r4, #0x20
 *   0x081ca60e  bge #0x81ca67c
 *   0x081ca610  adds r4, #0xc
 *   0x081ca612  bgt #0x81ca64c
 *   0x081ca614  add.w r4, r4, #0x14
 *   0x081ca618  rsb.w r5, r4, #0x20
 *   0x081ca61c  lsl.w r3, r0, r5
 *   0x081ca620  lsr.w r0, r0, r4
 *   0x081ca624  lsl.w r2, r1, r5
 *   0x081ca628  orr.w r0, r0, r2
 *   0x081ca62c  and r2, r1, #0x80000000
 *   0x081ca630  bic r1, r1, #0x80000000
 *   0x081ca634  adds.w r0, r0, r3, lsr #31
 *   0x081ca638  lsr.w r6, r1, r4
 *   0x081ca63c  adc.w r1, r2, r6
 *   0x081ca640  orrs.w lr, lr, r3, lsl #1
 *   0x081ca644  it eq
 *   0x081ca646  bic.w r0, r0, r3, lsr #31
 *   0x081ca64a  pop {r4, r5, r6, pc}
 *   0x081ca64c  rsb.w r4, r4, #0xc
 *   0x081ca650  rsb.w r5, r4, #0x20
 *   0x081ca654  lsl.w r3, r0, r4
 *   0x081ca658  lsr.w r0, r0, r5
 *   0x081ca65c  lsl.w r2, r1, r4
 *   0x081ca660  orr.w r0, r0, r2
 *   0x081ca664  and r1, r1, #0x80000000
 *   0x081ca668  adds.w r0, r0, r3, lsr #31
 *   0x081ca66c  adc r1, r1, #0
 *   0x081ca670  orrs.w lr, lr, r3, lsl #1
 *   0x081ca674  it eq
 *   0x081ca676  bic.w r0, r0, r3, lsr #31
 *   0x081ca67a  pop {r4, r5, r6, pc}
 *   0x081ca67c  rsb.w r5, r4, #0x20
 *   0x081ca680  lsl.w r2, r0, r5
 *   0x081ca684  orr.w lr, lr, r2
 *   0x081ca688  lsr.w r3, r0, r4
 *   0x081ca68c  lsl.w r2, r1, r5
 *   0x081ca690  orr.w r3, r3, r2
 *   0x081ca694  lsr.w r0, r1, r4
 *   0x081ca698  and r1, r1, #0x80000000
 *   0x081ca69c  lsr.w r2, r1, r4
 *   0x081ca6a0  bic.w r0, r0, r2
 *   0x081ca6a4  add.w r0, r0, r3, lsr #31
 *   0x081ca6a8  orrs.w lr, lr, r3, lsl #1
 *   0x081ca6ac  it eq
 *   0x081ca6ae  bic.w r0, r0, r3, lsr #31
 *   0x081ca6b2  pop {r4, r5, r6, pc}
 *   0x081ca6b4  teq.w r4, #0
 *   0x081ca6b8  bne #0x81ca6da
 *   0x081ca6ba  and r6, r1, #0x80000000
 *   0x081ca6be  lsls r0, r0, #1
 *   0x081ca6c0  adc.w r1, r1, r1
 *   0x081ca6c4  tst.w r1, #0x100000
 *   0x081ca6c8  it eq
 *   0x081ca6ca  subs r4, #1
 *   0x081ca6cc  beq #0x81ca6be
 *   0x081ca6ce  orr.w r1, r1, r6
 *   0x081ca6d2  teq.w r5, #0
 *   0x081ca6d6  it ne
 *   0x081ca6d8  bx lr
 *   0x081ca6da  and r6, r3, #0x80000000
 *   0x081ca6de  lsls r2, r2, #1
 *   0x081ca6e0  adc.w r3, r3, r3
 *   0x081ca6e4  tst.w r3, #0x100000
 *   0x081ca6e8  it eq
 *   0x081ca6ea  subs r5, #1
 *   0x081ca6ec  beq #0x81ca6de
 *   0x081ca6ee  orr.w r3, r3, r6
 *   0x081ca6f2  bx lr
 *   0x081ca6f4  teq.w r4, ip
 *   0x081ca6f8  and.w r5, ip, r3, lsr #20
 *   0x081ca6fc  it ne
 *   0x081ca6fe  teq.w r5, ip
 *   0x081ca702  beq #0x81ca71e
 *   0x081ca704  orrs.w r6, r0, r1, lsl #1
 *   0x081ca708  it ne
 *   0x081ca70a  orrs.w r6, r2, r3, lsl #1
 *   0x081ca70e  bne #0x81ca6b4
 *   0x081ca710  eor.w r1, r1, r3
 *   0x081ca714  and r1, r1, #0x80000000
 *   0x081ca718  mov.w r0, #0
 *   0x081ca71c  pop {r4, r5, r6, pc}
 *   0x081ca71e  orrs.w r6, r0, r1, lsl #1
 *   0x081ca722  itte eq
 *   0x081ca724  mov r0, r2
 *   0x081ca726  mov r1, r3
 *   0x081ca728  orrs.w r6, r2, r3, lsl #1
 *   0x081ca72c  beq #0x81ca762
 *   0x081ca72e  teq.w r4, ip
 *   0x081ca732  bne #0x81ca73a
 *   0x081ca734  orrs.w r6, r0, r1, lsl #12
 *   0x081ca738  bne #0x81ca762
 *   0x081ca73a  teq.w r5, ip
 *   0x081ca73e  bne #0x81ca74c
 *   0x081ca740  orrs.w r6, r2, r3, lsl #12
 *   0x081ca744  itt ne
 *   0x081ca746  mov r0, r2
 *   0x081ca748  mov r1, r3
 *   0x081ca74a  bne #0x81ca762
 *   0x081ca74c  eor.w r1, r1, r3
 *   0x081ca750  and r1, r1, #0x80000000
 *   0x081ca754  orr r1, r1, #0x7f000000
 *   0x081ca758  orr r1, r1, #0xf00000
 *   0x081ca75c  mov.w r0, #0
 *   0x081ca760  pop {r4, r5, r6, pc}
 *   0x081ca762  orr r1, r1, #0x7f000000
 *   0x081ca766  orr r1, r1, #0xf80000
 *   0x081ca76a  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until ae2_probe
 * records C-byte or C-semantic for it.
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
uint32_t fn_081ca518(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t _fold_ret = 0; (void)_fold_ret;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L081ca518;
L081ca518:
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
        _fold_ret = 0x081ca538;
        goto L081ca6f4;
    }
L081ca538:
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
    if (fZ) goto L081ca5cc;
L081ca55a:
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
    if (fC) goto L081ca598;
L081ca58e:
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
L081ca598:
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
    if ((fC && !fZ)) goto L081ca5f6;
L081ca5b8:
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
L081ca5cc:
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
L081ca5ec:
    r1 = (r1 | 0x00100000u);
    lr_ = 0x00000000u;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L081ca5f6:
    if ((!fZ && (fN == fV))) goto L081ca750;
L081ca5fa:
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
L081ca608:
    r4 = 0x00000000u - r4;
    { int64_t _d = (int64_t)(r4) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000020u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((fN == fV)) goto L081ca67c;
L081ca610:
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((!fZ && (fN == fV))) goto L081ca64c;
L081ca614:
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
L081ca64c:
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
L081ca67c:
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
L081ca6b4:
    _res = (r4 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ca6da;
L081ca6ba:
    r6 = (r1 & 0x80000000u);
L081ca6be:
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
    if (fZ) goto L081ca6be;
L081ca6ce:
    r1 = (r1 | r6);
    _res = (r5 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        switch (_fold_ret) {
        case 0x081ca538: goto L081ca538;
        default: return r0; }
    }
L081ca6da:
    r6 = (r3 & 0x80000000u);
L081ca6de:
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
    if (fZ) goto L081ca6de;
L081ca6ee:
    r3 = (r3 | r6);
    switch (_fold_ret) {
    case 0x081ca538: goto L081ca538;
    default: return r0; }
L081ca6f4:
    _res = (r4 ^ r12);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = (r12 & sh_lsr(r3, 20u));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        _res = (r5 ^ r12);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (fZ) goto L081ca71e;
L081ca704:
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
    if (!fZ) goto L081ca6b4;
L081ca710:
    r1 = (r1 ^ r3);
    r1 = (r1 & 0x80000000u);
    r0 = 0x00000000u;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca71e:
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
    if (fZ) goto L081ca762;
L081ca72e:
    _res = (r4 ^ r12);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ca73a;
L081ca734:
    r6 = (r0 | sh_lsl(r1, 12u));
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L081ca762;
L081ca73a:
    _res = (r5 ^ r12);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ca74c;
L081ca740:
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
    if (!fZ) goto L081ca762;
L081ca74c:
    r1 = (r1 ^ r3);
L081ca750:
    r1 = (r1 & 0x80000000u);
    r1 = (r1 | 0x7F000000u);
    r1 = (r1 | 0x00F00000u);
    r0 = 0x00000000u;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca762:
    r1 = (r1 | 0x7F000000u);
    r1 = (r1 | 0x00F80000u);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
