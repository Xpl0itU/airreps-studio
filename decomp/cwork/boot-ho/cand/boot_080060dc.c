/*
 * boot_080060dc — boot region, flash 0x080060DC, entry of shared-body
 * unit span [0x08005E64, 0x080061D0).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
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
 *   0x080060dc  teq.w r0, #0
 *   0x080060e0  itt eq
 *   0x080060e2  movs r1, #0
 *   0x080060e4  bx lr
 *   0x080060e6  push {r4, r5, lr}
 *   0x080060e8  mov.w r4, #0x400
 *   0x080060ec  add.w r4, r4, #0x32
 *   0x080060f0  mov.w r5, #0
 *   0x080060f4  mov.w r1, #0
 *   0x080060f8  b #0x8005f9c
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
__attribute__((section(".text.func_080060dc"), used))
uint32_t boot_080060dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L080060dc;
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
L080060dc:
    _res = (r0 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x00000000u;
    }
    if (fZ) {
        return r0;
    }
L080060e6:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x00000400u;
    r4 = r4 + 0x00000032u;
    r5 = 0x00000000u;
    r1 = 0x00000000u;
    goto L08005f9c;
    return r0;
}
