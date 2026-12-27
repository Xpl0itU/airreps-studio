/*
 * fn_081ca76c — S865 CM4 image, flash 0x081CA76C, 464 bytes
 * (unit extent; census span 348).
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) with the Task HT fold of the
 * internal helper 0x081ca8da rendered as internal blocks,
 * and the Task HY cross-row fold: the descent floor is
 * 0x081ca5f6, the head of the shared pack tail inside the
 * sibling row 0x081ca518's span, so the gradual-underflow
 * block 0x081ca8c8's exit branch (0x081ca8d2) lands on
 * rendered internal blocks instead of leaving the unit.
 * From the original:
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
 *   0x081ca710  eor.w r1, r1, r3
 *   0x081ca714  and r1, r1, #0x80000000
 *   0x081ca718  mov.w r0, #0
 *   0x081ca71c  pop {r4, r5, r6, pc}
 *   0x081ca74c  eor.w r1, r1, r3
 *   0x081ca750  and r1, r1, #0x80000000
 *   0x081ca754  orr r1, r1, #0x7f000000
 *   0x081ca758  orr r1, r1, #0xf00000
 *   0x081ca75c  mov.w r0, #0
 *   0x081ca760  pop {r4, r5, r6, pc}
 *   0x081ca762  orr r1, r1, #0x7f000000
 *   0x081ca766  orr r1, r1, #0xf80000
 *   0x081ca76a  pop {r4, r5, r6, pc}
 *   0x081ca76c  push {r4, r5, r6, lr}
 *   0x081ca76e  mov.w ip, #0xff
 *   0x081ca772  orr ip, ip, #0x700
 *   0x081ca776  ands.w r4, ip, r1, lsr #20
 *   0x081ca77a  ittte ne
 *   0x081ca77c  ands.w r5, ip, r3, lsr #20
 *   0x081ca780  teq.w r4, ip
 *   0x081ca784  teq.w r5, ip
 *   0x081ca788  bl #0x81ca8da
 *   0x081ca78c  sub.w r4, r4, r5
 *   0x081ca790  eor.w lr, r1, r3
 *   0x081ca794  orrs.w r5, r2, r3, lsl #12
 *   0x081ca798  lsl.w r1, r1, #0xc
 *   0x081ca79c  beq.w #0x81ca8b0
 *   0x081ca7a0  lsl.w r3, r3, #0xc
 *   0x081ca7a4  mov.w r5, #0x10000000
 *   0x081ca7a8  orr.w r3, r5, r3, lsr #4
 *   0x081ca7ac  orr.w r3, r3, r2, lsr #24
 *   0x081ca7b0  lsl.w r2, r2, #8
 *   0x081ca7b4  orr.w r5, r5, r1, lsr #4
 *   0x081ca7b8  orr.w r5, r5, r0, lsr #24
 *   0x081ca7bc  lsl.w r6, r0, #8
 *   0x081ca7c0  and r1, lr, #0x80000000
 *   0x081ca7c4  cmp r5, r3
 *   0x081ca7c6  it eq
 *   0x081ca7c8  cmp r6, r2
 *   0x081ca7ca  adc r4, r4, #0xfd
 *   0x081ca7ce  add.w r4, r4, #0x300
 *   0x081ca7d2  bhs #0x81ca7da
 *   0x081ca7d4  lsrs r3, r3, #1
 *   0x081ca7d6  rrx r2, r2
 *   0x081ca7da  subs r6, r6, r2
 *   0x081ca7dc  sbc.w r5, r5, r3
 *   0x081ca7e0  lsrs r3, r3, #1
 *   0x081ca7e2  rrx r2, r2
 *   0x081ca7e6  mov.w r0, #0x100000
 *   0x081ca7ea  mov.w ip, #0x80000
 *   0x081ca7ee  subs.w lr, r6, r2
 *   0x081ca7f2  sbcs.w lr, r5, r3
 *   0x081ca7f6  ittt hs
 *   0x081ca7f8  subs r6, r6, r2
 *   0x081ca7fa  mov r5, lr
 *   0x081ca7fc  orr.w r0, r0, ip
 *   0x081ca800  lsrs r3, r3, #1
 *   0x081ca802  rrx r2, r2
 *   0x081ca806  subs.w lr, r6, r2
 *   0x081ca80a  sbcs.w lr, r5, r3
 *   0x081ca80e  ittt hs
 *   0x081ca810  subs r6, r6, r2
 *   0x081ca812  mov r5, lr
 *   0x081ca814  orr.w r0, r0, ip, lsr #1
 *   0x081ca818  lsrs r3, r3, #1
 *   0x081ca81a  rrx r2, r2
 *   0x081ca81e  subs.w lr, r6, r2
 *   0x081ca822  sbcs.w lr, r5, r3
 *   0x081ca826  ittt hs
 *   0x081ca828  subs r6, r6, r2
 *   0x081ca82a  mov r5, lr
 *   0x081ca82c  orr.w r0, r0, ip, lsr #2
 *   0x081ca830  lsrs r3, r3, #1
 *   0x081ca832  rrx r2, r2
 *   0x081ca836  subs.w lr, r6, r2
 *   0x081ca83a  sbcs.w lr, r5, r3
 *   0x081ca83e  ittt hs
 *   0x081ca840  subs r6, r6, r2
 *   0x081ca842  mov r5, lr
 *   0x081ca844  orr.w r0, r0, ip, lsr #3
 *   0x081ca848  orrs.w lr, r5, r6
 *   0x081ca84c  beq #0x81ca880
 *   0x081ca84e  lsl.w r5, r5, #4
 *   0x081ca852  orr.w r5, r5, r6, lsr #28
 *   0x081ca856  lsl.w r6, r6, #4
 *   0x081ca85a  lsl.w r3, r3, #3
 *   0x081ca85e  orr.w r3, r3, r2, lsr #29
 *   0x081ca862  lsl.w r2, r2, #3
 *   0x081ca866  lsrs.w ip, ip, #4
 *   0x081ca86a  bne #0x81ca7ee
 *   0x081ca86c  tst.w r1, #0x100000
 *   0x081ca870  bne #0x81ca88a
 *   0x081ca872  orr.w r1, r1, r0
 *   0x081ca876  mov.w r0, #0
 *   0x081ca87a  mov.w ip, #-0x80000000
 *   0x081ca87e  b #0x81ca7ee
 *   0x081ca880  tst.w r1, #0x100000
 *   0x081ca884  itt eq
 *   0x081ca886  orrs r1, r0
 *   0x081ca888  movs r0, #0
 *   0x081ca88a  subs.w ip, r4, #0xfd
 *   0x081ca88e  it hi
 *   0x081ca890  cmp.w ip, #0x700
 *   0x081ca894  bhi.w #0x81ca5f6
 *   0x081ca898  subs.w ip, r5, r3
 *   0x081ca89c  itt eq
 *   0x081ca89e  subs.w ip, r6, r2
 *   0x081ca8a2  lsrs.w ip, r0, #1
 *   0x081ca8a6  adcs r0, r0, #0
 *   0x081ca8aa  adc.w r1, r1, r4, lsl #20
 *   0x081ca8ae  pop {r4, r5, r6, pc}
 *   0x081ca8b0  and lr, lr, #0x80000000
 *   0x081ca8b4  orr.w r1, lr, r1, lsr #12
 *   0x081ca8b8  adds.w r4, r4, ip, lsr #1
 *   0x081ca8bc  ittt gt
 *   0x081ca8be  rsbs r5, r4, ip
 *   0x081ca8c2  orr.w r1, r1, r4, lsl #20
 *   0x081ca8c6  pop {r4, r5, r6, pc}
 *   0x081ca8c8  orr r1, r1, #0x100000
 *   0x081ca8cc  mov.w lr, #0
 *   0x081ca8d0  subs r4, #1
 *   0x081ca8d2  b #0x81ca5f6
 *   0x081ca8da  and.w r5, ip, r3, lsr #20
 *   0x081ca8de  teq.w r4, ip
 *   0x081ca8e2  it eq
 *   0x081ca8e4  teq.w r5, ip
 *   0x081ca8e8  beq.w #0x81ca762
 *   0x081ca8ec  teq.w r4, ip
 *   0x081ca8f0  bne #0x81ca908
 *   0x081ca8f2  orrs.w r4, r0, r1, lsl #12
 *   0x081ca8f6  bne.w #0x81ca762
 *   0x081ca8fa  teq.w r5, ip
 *   0x081ca8fe  bne.w #0x81ca74c
 *   0x081ca902  mov r0, r2
 *   0x081ca904  mov r1, r3
 *   0x081ca906  b #0x81ca762
 *   0x081ca908  teq.w r5, ip
 *   0x081ca90c  bne #0x81ca91c
 *   0x081ca90e  orrs.w r5, r2, r3, lsl #12
 *   0x081ca912  beq.w #0x81ca710
 *   0x081ca916  mov r0, r2
 *   0x081ca918  mov r1, r3
 *   0x081ca91a  b #0x81ca762
 *   0x081ca91c  orrs.w r6, r0, r1, lsl #1
 *   0x081ca920  it ne
 *   0x081ca922  orrs.w r6, r2, r3, lsl #1
 *   0x081ca926  bne.w #0x81ca6b4
 *   0x081ca92a  orrs.w r4, r0, r1, lsl #1
 *   0x081ca92e  bne.w #0x81ca74c
 *   0x081ca932  orrs.w r5, r2, r3, lsl #1
 *   0x081ca936  bne.w #0x81ca710
 *   0x081ca93a  b #0x81ca762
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
uint32_t fn_081ca76c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ca76c;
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
        case 0x081ca78c: goto L081ca78c;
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
    case 0x081ca78c: goto L081ca78c;
    default: return r0; }
L081ca710:
    r1 = (r1 ^ r3);
    r1 = (r1 & 0x80000000u);
    r0 = 0x00000000u;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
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
L081ca76c:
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
        _fold_ret = 0x081ca78c;
        goto L081ca8da;
    }
L081ca78c:
    r4 = r4 - r5;
    lr_ = (r1 ^ r3);
    r5 = (r2 | sh_lsl(r3, 12u));
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = r1 << (0x0000000Cu & 0xFFu);
    if (fZ) goto L081ca8b0;
L081ca7a0:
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
    if (fC) goto L081ca7da;
L081ca7d4:
    r3 = sh_lsr(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_rrx(r2, fC);
L081ca7da:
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
L081ca7ee:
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
    if (fZ) goto L081ca880;
L081ca84e:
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
    if (!fZ) goto L081ca7ee;
L081ca86c:
    _res = (r1 & 0x00100000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ca88a;
L081ca872:
    r1 = (r1 | r0);
    r0 = 0x00000000u;
    r12 = 0x80000000u;
    goto L081ca7ee;
L081ca880:
    _res = (r1 & 0x00100000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = (r1 | r0);
    }
    if (fZ) {
        r0 = 0x00000000u;
    }
L081ca88a:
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
L081ca898:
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
L081ca8b0:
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
L081ca8c8:
    r1 = (r1 | 0x00100000u);
    lr_ = 0x00000000u;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L081ca5f6;
L081ca8da:
    r5 = (r12 & sh_lsr(r3, 20u));
    _res = (r4 ^ r12);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        _res = (r5 ^ r12);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (fZ) goto L081ca762;
L081ca8ec:
    _res = (r4 ^ r12);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ca908;
L081ca8f2:
    r4 = (r0 | sh_lsl(r1, 12u));
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L081ca762;
L081ca8fa:
    _res = (r5 ^ r12);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ca74c;
L081ca902:
    r0 = r2;
    r1 = r3;
    goto L081ca762;
L081ca908:
    _res = (r5 ^ r12);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ca91c;
L081ca90e:
    r5 = (r2 | sh_lsl(r3, 12u));
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fZ) goto L081ca710;
L081ca916:
    r0 = r2;
    r1 = r3;
    goto L081ca762;
L081ca91c:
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
L081ca92a:
    r4 = (r0 | sh_lsl(r1, 1u));
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L081ca74c;
L081ca932:
    r5 = (r2 | sh_lsl(r3, 1u));
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L081ca710;
L081ca93a:
    goto L081ca762;
    return r0;
}
