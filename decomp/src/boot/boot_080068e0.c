/*
 * boot_080068e0 — boot-region function at 0x080068E0, promoted to C
 * (Task HR, 2026-12-27). Tier C-semantic, assembled proof (the
 * Task HO 0x08006424 pattern): the strict gate agrees on every
 * compared case and the only uncovered blocks are proven
 * unreachable from this entry or uncoverable by construction, so
 * the record converts on the agreement standard; no compiler in
 * the ladder reproduces the bytes, so the build keeps the .byte
 * body in the band file; this source is the proven-equivalent
 * C form.
 * Candidate form: register-file simulation candidate (gen_band.py
 * SIM backend), shared-body unit span [0x080068B0, 0x08006BA8).
 * Proof: gate run (bootregion_probe.semantic_check_nonleaf,
 * ENTRY_POKES remainder-pointer model) — 212 cases compared
 * (104 seeded + 108 directed), 0 divergences, block coverage
 * 65/72; a supplementary run with the remainder-pointer slots
 * zeroed (3 cases, 0 divergences) covers the r5 == 0 tail
 * 0x8006b62, for 66/72 effectively. The 6 remaining blocks:
 * 0x8006988 is the udf #0xff division-by-zero trap (faults on
 * the original; the gate skips faulting cases by construction);
 * 0x8006a68/72/78 and their digit-1 exit 0x8006b8c are the
 * single-limb path's first-digit correction chain, unreachable
 * because the correction needs qhat*v_low > T while v_low != 0
 * forces clz(divisor) < 16, which bounds the first numerator
 * below v_top so qhat = 0 and the product is 0 (and qhat >= 1
 * forces clz >= 16, hence v_low = 0); 0x8006aa0 is the same
 * path's second-digit subtract-2 arm, unreachable because it
 * needs qhat2*v_low > T2 + v >= 2^31 while the coupling above
 * bounds the product by 2^31 - 2^15 < v (worst case clz = 15).
 * The two-limb path's subtract-2 arm 0x8006afa IS reachable and
 * is covered by an analytic Knuth-D construction (dividend
 * 0xFFFE0000:0, divisor 0x1:0x1FFFE; quotient 0xFFFC0009
 * verified against bignum division), and 0x8006b90 by the
 * divisor-just-above-dividend clz0 case.
 * Proof record: decomp/cwork/RESULTS-HR.md;
 * ledger: decomp/ledger-bootregion.json.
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
__attribute__((section(".text.func_080068e0"), used))
uint32_t boot_080068e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L080068e0;
L080068e0:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = *(volatile uint32_t *)((_frame + 1024));
    r4 = r0;
    r12 = r1;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080069f6;
L080068f0:
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r2;
    if ((!fC || fZ)) goto L08006986;
L080068f6:
    r2 = r2 ? (uint32_t)__builtin_clz(r2) : 32u;
    if (r2 == 0) goto L0800690e;
L080068fc:
    r0 = 0x00000020u - r2;
    r0 = r4 >> (r0 & 0xFFu);
    r1 = sh_lsl(r1, r2);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = sh_lsl(r7, r2);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r12 = (r0 | r1);
    r4 = sh_lsl(r4, r2);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
L0800690e:
    r8 = r7 >> (0x00000010u & 0xFFu);
    r3 = sh_lsr(r4, 0x00000010u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r6 = r8 ? (r12 / r8) : 0;
    lr_ = r7 & 0xFFFFu;
    r1 = r12 - r8 * r6;
    r3 = (r3 | sh_lsl(r1, 16u));
    r1 = r6 * lr_;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08006940;
L0800692c:
    { uint64_t _s = (uint64_t)(r7) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = r6 + 0xFFFFFFFFu;
    if (fC) goto L08006b68;
L08006936:
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08006b68;
L0800693c:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r3 = r3 + r7;
L08006940:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r4 = r4 & 0xFFFFu;
    r0 = r8 ? (r3 / r8) : 0;
    r3 = r3 - r8 * r0;
    r4 = (r4 | sh_lsl(r3, 16u));
    lr_ = r0 * lr_;
    { int64_t _d = (int64_t)(lr_) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r4)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0800696c;
L08006958:
    { uint64_t _s = (uint64_t)(r7) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = r0 + 0xFFFFFFFFu;
    if (fC) goto L08006b6c;
L08006962:
    { int64_t _d = (int64_t)(lr_) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r4)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08006b6c;
L08006968:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r4 = r4 + r7;
L0800696c:
    r0 = (r0 | sh_lsl(r6, 16u));
    r4 = r4 - lr_;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08006976:
    if (r5 == 0) goto L08006980;
L08006978:
    r4 = sh_lsr(r4, r2);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = r4;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5)) + 4) = r3;
L08006980:
    r1 = r6;
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L08006986:
    if (r2 != 0) goto L0800698a;
L08006988:
    for (;;) { } /* udf: faults, never returns */
L0800698a:
    r2 = r2 ? (uint32_t)__builtin_clz(r2) : 32u;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08006a34;
L08006992:
    { int64_t _d = (int64_t)(r1) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r7)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    lr_ = r7 >> (0x00000010u & 0xFFu);
    r8 = r7 & 0xFFFFu;
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800699e:
    r12 = lr_ ? (r3 / lr_) : 0;
    r1 = sh_lsr(r4, 0x00000010u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r3 - lr_ * r12;
    r1 = (r1 | sh_lsl(r3, 16u));
    r3 = r8 * r12;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L080069c4;
L080069b4:
    { uint64_t _s = (uint64_t)(r7) + (r1);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r12 + 0xFFFFFFFFu;
    if (fC) goto L080069c2;
L080069bc:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08006b94;
L080069c2:
    r12 = r0;
L080069c4:
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = r4 & 0xFFFFu;
    r0 = lr_ ? (r1 / lr_) : 0;
    r1 = r1 - lr_ * r0;
    r4 = (r3 | sh_lsl(r1, 16u));
    r8 = r8 * r0;
    { int64_t _d = (int64_t)(r8) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r4)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L080069ec;
L080069dc:
    { uint64_t _s = (uint64_t)(r7) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = r0 + 0xFFFFFFFFu;
    if (fC) goto L080069ea;
L080069e4:
    { int64_t _d = (int64_t)(r8) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r4)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08006b9c;
L080069ea:
    r0 = r3;
L080069ec:
    r4 = r4 - r8;
    r0 = (r0 | sh_lsl(r12, 16u));
    goto L08006976;
L080069f6:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08006a0e;
L080069fa:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08006b62;
L08006a00:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = r0;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5)) + 4) = r1;
    r0 = r6;
    r1 = r6;
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L08006a0e:
    r6 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08006aac;
L08006a16:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08006a20;
L08006a1a:
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08006b90;
L08006a20:
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r1) - (r3) - (1 - fC);
      _res = (uint32_t)_d; }
    r1 = _res;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = r1;
L08006a2a:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08006980;
L08006a2e:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = r4;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5)) + 4) = r12;
    goto L08006980;
L08006a34:
    r3 = 0x00000020u - r2;
    r6 = r0 >> (r3 & 0xFFu);
    r7 = sh_lsl(r7, r2);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r1 << (r2 & 0xFFu);
    lr_ = r7 >> (0x00000010u & 0xFFu);
    r1 = sh_lsr(r1, r3);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = (r0 | r6);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsr(r0, 0x00000010u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r6 = lr_ ? (r1 / lr_) : 0;
    r8 = r7 & 0xFFFFu;
    r1 = r1 - lr_ * r6;
    r3 = (r3 | sh_lsl(r1, 16u));
    r1 = r6 * r8;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 << (r2 & 0xFFu);
    if ((!fC || fZ)) goto L08006a7c;
L08006a68:
    { uint64_t _s = (uint64_t)(r7) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r12 = r6 + 0xFFFFFFFFu;
    if (fC) goto L08006b8c;
L08006a72:
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08006b8c;
L08006a78:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r3 = r3 + r7;
L08006a7c:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = r0 & 0xFFFFu;
    r0 = lr_ ? (r3 / lr_) : 0;
    r3 = r3 - lr_ * r0;
    r1 = (r1 | sh_lsl(r3, 16u));
    r3 = r0 * r8;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08006aa4;
L08006a94:
    { uint64_t _s = (uint64_t)(r7) + (r1);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r12 = r0 + 0xFFFFFFFFu;
    if (fC) goto L08006b84;
L08006a9c:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08006b84;
L08006aa0:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = r1 + r7;
L08006aa4:
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r6 = (r0 | sh_lsl(r6, 16u));
    goto L0800699e;
L08006aac:
    r12 = 0x00000020u - r6;
    r4 = r3 << (r6 & 0xFFu);
    r3 = r2 >> (r12 & 0xFFu);
    r4 = (r4 | r3);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0 >> (r12 & 0xFFu);
    r3 = r1 << (r6 & 0xFFu);
    lr_ = r4 >> (0x00000010u & 0xFFu);
    r1 = r1 >> (r12 & 0xFFu);
    r7 = (r7 | r3);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsr(r7, 0x00000010u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r9 = lr_ ? (r1 / lr_) : 0;
    r8 = r4 & 0xFFFFu;
    r1 = r1 - lr_ * r9;
    r1 = (r3 | sh_lsl(r1, 16u));
    r10 = r9 * r8;
    { int64_t _d = (int64_t)(r10) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r1)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 << (r6 & 0xFFu);
    r3 = r0 << (r6 & 0xFFu);
    if ((!fC || fZ)) goto L08006b00;
L08006aee:
    { uint64_t _s = (uint64_t)(r4) + (r1);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r9 + 0xFFFFFFFFu;
    if (fC) goto L08006b88;
L08006af6:
    { int64_t _d = (int64_t)(r10) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r1)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08006b88;
L08006afa:
    r9 = r9 - 0x00000002u;
    r1 = r1 + r4;
L08006b00:
    r1 = r1 - r10;
    r7 = r7 & 0xFFFFu;
    r0 = lr_ ? (r1 / lr_) : 0;
    r1 = r1 - lr_ * r0;
    r7 = (r7 | sh_lsl(r1, 16u));
    r8 = r0 * r8;
    { int64_t _d = (int64_t)(r8) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r7)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08006b2a;
L08006b1a:
    { uint64_t _s = (uint64_t)(r4) + (r7);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r1 = r0 + 0xFFFFFFFFu;
    if (fC) goto L08006b80;
L08006b22:
    { int64_t _d = (int64_t)(r8) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r7)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08006b80;
L08006b26:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r7 = r7 + r4;
L08006b2a:
    r0 = (r0 | sh_lsl(r9, 16u));
    r7 = r7 - r8;
    { uint64_t _p = (uint64_t)r0 * (uint64_t)r2; r8 = (uint32_t)_p; r9 = (uint32_t)(_p >> 32); }
    { int64_t _d = (int64_t)(r7) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r9)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = r8;
    r1 = r9;
    if (!fC) goto L08006b74;
L08006b3e:
    if (fZ) goto L08006b70;
L08006b40:
    if (r5 == 0) goto L08006b5a;
L08006b42:
    { int64_t _d = (int64_t)(r3) - (lr_);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (lr_)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r7) - (r1) - (1 - fC);
      _res = (uint32_t)_d; }
    r7 = _res;
    r12 = r7 << (r12 & 0xFFu);
    r2 = sh_lsr(r2, r6);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r12 | r2);
    r7 = sh_lsr(r7, r6);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5)) + 4) = r7;
L08006b5a:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L08006b62:
    r6 = r5;
    r0 = r5;
    goto L08006980;
L08006b68:
    r6 = r0;
    goto L08006940;
L08006b6c:
    r0 = r3;
    goto L0800696c;
L08006b70:
    { int64_t _d = (int64_t)(r3) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r8)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08006b40;
L08006b74:
    { int64_t _d = (int64_t)(r8) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r2)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    { int64_t _d = (int64_t)(r9) - (r4) - (1 - fC);
      _res = (uint32_t)_d; }
    r1 = _res;
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L08006b40;
L08006b80:
    r0 = r1;
    goto L08006b2a;
L08006b84:
    r0 = r12;
    goto L08006aa4;
L08006b88:
    r9 = r0;
    goto L08006b00;
L08006b8c:
    r6 = r12;
    goto L08006a7c;
L08006b90:
    r0 = r6;
    goto L08006a2a;
L08006b94:
    r12 = r12 - 0x00000002u;
    r1 = r1 + r7;
    goto L080069c4;
L08006b9c:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r4 = r4 + r7;
    goto L080069ec;
    return r0;
}
