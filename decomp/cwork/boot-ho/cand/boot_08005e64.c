/*
 * boot_08005e64 — boot region, flash 0x08005E64, entry of shared-body
 * unit span [0x08005E64, 0x080061D0).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08005e64  push {r4, r5, lr}
 *   0x08005e66  lsl.w r4, r1, #1
 *   0x08005e6a  lsl.w r5, r3, #1
 *   0x08005e6e  teq.w r4, r5
 *   0x08005e72  it eq
 *   0x08005e74  teq.w r0, r2
 *   0x08005e78  itttt ne
 *   0x08005e7a  orrs.w ip, r4, r0
 *   0x08005e7e  orrs.w ip, r5, r2
 *   0x08005e82  mvns.w ip, r4, asr #21
 *   0x08005e86  mvns.w ip, r5, asr #21
 *   0x08005e8a  beq.w #0x8006052
 *   0x08005e8e  lsr.w r4, r4, #0x15
 *   0x08005e92  rsbs r5, r4, r5, lsr #21
 *   0x08005e96  it lt
 *   0x08005e98  rsbs r5, r5, #0
 *   0x08005e9a  ble #0x8005eb6
 *   0x08005e9c  add r4, r5
 *   0x08005e9e  eor.w r2, r0, r2
 *   0x08005ea2  eor.w r3, r1, r3
 *   0x08005ea6  eor.w r0, r2, r0
 *   0x08005eaa  eor.w r1, r3, r1
 *   0x08005eae  eor.w r2, r0, r2
 *   0x08005eb2  eor.w r3, r1, r3
 *   0x08005eb6  cmp r5, #0x36
 *   0x08005eb8  it hi
 *   0x08005eba  pop {r4, r5, pc}
 *   0x08005ebc  tst.w r1, #-0x80000000
 *   0x08005ec0  lsl.w r1, r1, #0xc
 *   0x08005ec4  mov.w ip, #0x100000
 *   0x08005ec8  orr.w r1, ip, r1, lsr #12
 *   0x08005ecc  beq #0x8005ed4
 *   0x08005ece  rsbs r0, r0, #0
 *   0x08005ed0  sbc.w r1, r1, r1, lsl #1
 *   0x08005ed4  tst.w r3, #-0x80000000
 *   0x08005ed8  lsl.w r3, r3, #0xc
 *   0x08005edc  orr.w r3, ip, r3, lsr #12
 *   0x08005ee0  beq #0x8005ee8
 *   0x08005ee2  rsbs r2, r2, #0
 *   0x08005ee4  sbc.w r3, r3, r3, lsl #1
 *   0x08005ee8  teq.w r4, r5
 *   0x08005eec  beq.w #0x800603e
 *   0x08005ef0  sub.w r4, r4, #1
 *   0x08005ef4  rsbs.w lr, r5, #0x20
 *   0x08005ef8  blt #0x8005f16
 *   0x08005efa  lsl.w ip, r2, lr
 *   0x08005efe  lsr.w r2, r2, r5
 *   0x08005f02  adds r0, r0, r2
 *   0x08005f04  adc r1, r1, #0
 *   0x08005f08  lsl.w r2, r3, lr
 *   0x08005f0c  adds r0, r0, r2
 *   0x08005f0e  asr.w r3, r3, r5
 *   0x08005f12  adcs r1, r3
 *   0x08005f14  b #0x8005f34
 *   0x08005f16  sub.w r5, r5, #0x20
 *   0x08005f1a  add.w lr, lr, #0x20
 *   0x08005f1e  cmp r2, #1
 *   0x08005f20  lsl.w ip, r3, lr
 *   0x08005f24  it hs
 *   0x08005f26  orr ip, ip, #2
 *   0x08005f2a  asr.w r3, r3, r5
 *   0x08005f2e  adds r0, r0, r3
 *   0x08005f30  adcs.w r1, r1, r3, asr #31
 *   0x08005f34  and r5, r1, #0x80000000
 *   0x08005f38  bpl #0x8005f4a
 *   0x08005f3a  mov.w lr, #0
 *   0x08005f3e  rsbs.w ip, ip, #0
 *   0x08005f42  sbcs.w r0, lr, r0
 *   0x08005f46  sbc.w r1, lr, r1
 *   0x08005f4a  cmp.w r1, #0x100000
 *   0x08005f4e  blo #0x8005f88
 *   0x08005f50  cmp.w r1, #0x200000
 *   0x08005f54  blo #0x8005f70
 *   0x08005f56  lsrs r1, r1, #1
 *   0x08005f58  rrxs r0, r0
 *   0x08005f5c  rrx ip, ip
 *   0x08005f60  add.w r4, r4, #1
 *   0x08005f64  lsl.w r2, r4, #0x15
 *   0x08005f68  cmn.w r2, #0x400000
 *   0x08005f6c  bhs.w #0x80060a4
 *   0x08005f70  cmp.w ip, #-0x80000000
 *   0x08005f74  it eq
 *   0x08005f76  lsrs.w ip, r0, #1
 *   0x08005f7a  adcs r0, r0, #0
 *   0x08005f7e  adc.w r1, r1, r4, lsl #20
 *   0x08005f82  orr.w r1, r1, r5
 *   0x08005f86  pop {r4, r5, pc}
 *   0x08005f88  lsls.w ip, ip, #1
 *   0x08005f8c  adcs r0, r0
 *   0x08005f8e  adc.w r1, r1, r1
 *   0x08005f92  subs r4, #1
 *   0x08005f94  it hs
 *   0x08005f96  cmp.w r1, #0x100000
 *   0x08005f9a  bhs #0x8005f70
 *   0x08005f9c  teq.w r1, #0
 *   0x08005fa0  itt eq
 *   0x08005fa2  mov r1, r0
 *   0x08005fa4  movs r0, #0
 *   0x08005fa6  clz r3, r1
 *   0x08005faa  it eq
 *   0x08005fac  adds r3, #0x20
 *   0x08005fae  sub.w r3, r3, #0xb
 *   0x08005fb2  subs.w r2, r3, #0x20
 *   0x08005fb6  bge #0x8005fd2
 *   0x08005fb8  adds r2, #0xc
 *   0x08005fba  ble #0x8005fce
 *   0x08005fbc  add.w ip, r2, #0x14
 *   0x08005fc0  rsb.w r2, r2, #0xc
 *   0x08005fc4  lsl.w r0, r1, ip
 *   0x08005fc8  lsr.w r1, r1, r2
 *   0x08005fcc  b #0x8005fe8
 *   0x08005fce  add.w r2, r2, #0x14
 *   0x08005fd2  it le
 *   0x08005fd4  rsb.w ip, r2, #0x20
 *   0x08005fd8  lsl.w r1, r1, r2
 *   0x08005fdc  lsr.w ip, r0, ip
 *   0x08005fe0  itt le
 *   0x08005fe2  orr.w r1, r1, ip
 *   0x08005fe6  lsls r0, r2
 *   0x08005fe8  subs r4, r4, r3
 *   0x08005fea  ittt ge
 *   0x08005fec  add.w r1, r1, r4, lsl #20
 *   0x08005ff0  orrs r1, r5
 *   0x08005ff2  pop {r4, r5, pc}
 *   0x08005ff4  mvn.w r4, r4
 *   0x08005ff8  subs r4, #0x1f
 *   0x08005ffa  bge #0x8006036
 *   0x08005ffc  adds r4, #0xc
 *   0x08005ffe  bgt #0x800601e
 *   0x08006000  add.w r4, r4, #0x14
 *   0x08006004  rsb.w r2, r4, #0x20
 *   0x08006008  lsr.w r0, r0, r4
 *   0x0800600c  lsl.w r3, r1, r2
 *   0x08006010  orr.w r0, r0, r3
 *   0x08006014  lsr.w r3, r1, r4
 *   0x08006018  orr.w r1, r5, r3
 *   0x0800601c  pop {r4, r5, pc}
 *   0x0800601e  rsb.w r4, r4, #0xc
 *   0x08006022  rsb.w r2, r4, #0x20
 *   0x08006026  lsr.w r0, r0, r2
 *   0x0800602a  lsl.w r3, r1, r4
 *   0x0800602e  orr.w r0, r0, r3
 *   0x08006032  mov r1, r5
 *   0x08006034  pop {r4, r5, pc}
 *   0x08006036  lsr.w r0, r1, r4
 *   0x0800603a  mov r1, r5
 *   0x0800603c  pop {r4, r5, pc}
 *   0x0800603e  teq.w r4, #0
 *   0x08006042  eor r3, r3, #0x100000
 *   0x08006046  itte eq
 *   0x08006048  eor r1, r1, #0x100000
 *   0x0800604c  adds r4, #1
 *   0x0800604e  subs r5, #1
 *   0x08006050  b #0x8005ef0
 *   0x08006052  mvns.w ip, r4, asr #21
 *   0x08006056  it ne
 *   0x08006058  mvns.w ip, r5, asr #21
 *   0x0800605c  beq #0x80060b2
 *   0x0800605e  teq.w r4, r5
 *   0x08006062  it eq
 *   0x08006064  teq.w r0, r2
 *   0x08006068  beq #0x8006076
 *   0x0800606a  orrs.w ip, r4, r0
 *   0x0800606e  itt eq
 *   0x08006070  mov r1, r3
 *   0x08006072  mov r0, r2
 *   0x08006074  pop {r4, r5, pc}
 *   0x08006076  teq.w r1, r3
 *   0x0800607a  ittt ne
 *   0x0800607c  movs r1, #0
 *   0x0800607e  movs r0, #0
 *   0x08006080  pop {r4, r5, pc}
 *   0x08006082  lsrs.w ip, r4, #0x15
 *   0x08006086  bne #0x8006094
 *   0x08006088  lsls r0, r0, #1
 *   0x0800608a  adcs r1, r1
 *   0x0800608c  it hs
 *   0x0800608e  orr r1, r1, #0x80000000
 *   0x08006092  pop {r4, r5, pc}
 *   0x08006094  adds.w r4, r4, #0x400000
 *   0x08006098  itt lo
 *   0x0800609a  add.w r1, r1, #0x100000
 *   0x0800609e  pop {r4, r5, pc}
 *   0x080060a0  and r5, r1, #0x80000000
 *   0x080060a4  orr r1, r5, #0x7f000000
 *   0x080060a8  orr r1, r1, #0xf00000
 *   0x080060ac  mov.w r0, #0
 *   0x080060b0  pop {r4, r5, pc}
 *   0x080060b2  mvns.w ip, r4, asr #21
 *   0x080060b6  itte ne
 *   0x080060b8  mov r1, r3
 *   0x080060ba  mov r0, r2
 *   0x080060bc  mvns.w ip, r5, asr #21
 *   0x080060c0  itt ne
 *   0x080060c2  mov r3, r1
 *   0x080060c4  mov r2, r0
 *   0x080060c6  orrs.w r4, r0, r1, lsl #12
 *   0x080060ca  itte eq
 *   0x080060cc  orrs.w r5, r2, r3, lsl #12
 *   0x080060d0  teq.w r1, r3
 *   0x080060d4  orr r1, r1, #0x80000
 *   0x080060d8  pop {r4, r5, pc}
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
__attribute__((section(".text.func_08005e64"), used))
uint32_t boot_08005e64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08005e64;
L08005e64:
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
    if (fZ) goto L08006052;
L08005e8e:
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
    if ((fZ || (fN != fV))) goto L08005eb6;
L08005e9c:
    r4 = r4 + r5;
    r2 = (r0 ^ r2);
    r3 = (r1 ^ r3);
    r0 = (r2 ^ r0);
    r1 = (r3 ^ r1);
    r2 = (r0 ^ r2);
    r3 = (r1 ^ r3);
L08005eb6:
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
L08005ebc:
    _res = (r1 & 0x80000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 << (0x0000000Cu & 0xFFu);
    r12 = 0x00100000u;
    r1 = (r12 | sh_lsr(r1, 12u));
    if (fZ) goto L08005ed4;
L08005ece:
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r1) - (sh_lsl(r1, 1u)) - (1 - fC);
      _res = (uint32_t)_d; }
    r1 = _res;
L08005ed4:
    _res = (r3 & 0x80000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 << (0x0000000Cu & 0xFFu);
    r3 = (r12 | sh_lsr(r3, 12u));
    if (fZ) goto L08005ee8;
L08005ee2:
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r3) - (sh_lsl(r3, 1u)) - (1 - fC);
      _res = (uint32_t)_d; }
    r3 = _res;
L08005ee8:
    _res = (r4 ^ r5);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800603e;
L08005ef0:
    r4 = r4 - 0x00000001u;
    { int64_t _d = (int64_t)(0x00000020u) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000020u) ^ (r5)) & ((0x00000020u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    if ((fN != fV)) goto L08005f16;
L08005efa:
    r12 = r2 << (lr_ & 0xFFu);
    r2 = r2 >> (r5 & 0xFFu);
    { uint64_t _s = (uint64_t)(r0) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000000u) + fC;
      _res = (uint32_t)_s; }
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
    goto L08005f34;
L08005f16:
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
L08005f34:
    r5 = (r1 & 0x80000000u);
    if (!fN) goto L08005f4a;
L08005f3a:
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
      _res = (uint32_t)_d; }
    r1 = _res;
L08005f4a:
    { int64_t _d = (int64_t)(r1) - (0x00100000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00100000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08005f88;
L08005f50:
    { int64_t _d = (int64_t)(r1) - (0x00200000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00200000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08005f70;
L08005f56:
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
    if (fC) goto L080060a4;
L08005f70:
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
      _res = (uint32_t)_s; }
    r1 = _res;
    r1 = (r1 | r5);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08005f88:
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
      _res = (uint32_t)_s; }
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
    if (fC) goto L08005f70;
L08005f9c:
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
    if ((fN == fV)) goto L08005fd2;
L08005fb8:
    { uint64_t _s = (uint64_t)(r2) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if ((fZ || (fN != fV))) goto L08005fce;
L08005fbc:
    r12 = r2 + 0x00000014u;
    r2 = 0x0000000Cu - r2;
    r0 = r1 << (r12 & 0xFFu);
    r1 = r1 >> (r2 & 0xFFu);
    goto L08005fe8;
L08005fce:
    r2 = r2 + 0x00000014u;
L08005fd2:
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
L08005fe8:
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
L08005ff4:
    r4 = ~r4;
    { int64_t _d = (int64_t)(r4) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000001Fu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((fN == fV)) goto L08006036;
L08005ffc:
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((!fZ && (fN == fV))) goto L0800601e;
L08006000:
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
L0800601e:
    r4 = 0x0000000Cu - r4;
    r2 = 0x00000020u - r4;
    r0 = r0 >> (r2 & 0xFFu);
    r3 = r1 << (r4 & 0xFFu);
    r0 = (r0 | r3);
    r1 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08006036:
    r0 = r1 >> (r4 & 0xFFu);
    r1 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800603e:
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
    goto L08005ef0;
L08006052:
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
    if (fZ) goto L080060b2;
L0800605e:
    _res = (r4 ^ r5);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        _res = (r0 ^ r2);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (fZ) goto L08006076;
L0800606a:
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
L08006076:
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
L08006082:
    r12 = sh_lsr(r4, 0x00000015u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L08006094;
L08006088:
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
L08006094:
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
L080060a0:
    r5 = (r1 & 0x80000000u);
L080060a4:
    r1 = (r5 | 0x7F000000u);
    r1 = (r1 | 0x00F00000u);
    r0 = 0x00000000u;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L080060b2:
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
