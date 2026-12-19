/*
 * app_fn_08302f88 -- S865 stock function at 0x08302f88.
 *
 * C conversion (Task FH, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FH run,
 * 2026-12-19): standard seeded differential PASS (127 cases);
 * generic directed corpora 148+96 compared, zero failures;
 * block coverage 50/50 (full).
 * The band-era FAIL verdict on this record rested on a recorded worker error (FE class (iv-c)) — it carried no verdict value at all. On the current chain the candidate passes everything; the FH refresh is its first real adjudication.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_0830547c(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_08302f88(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08302f88;
L08302f88:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(volatile uint32_t *)((_frame + 952)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r1;
    r4 = r0;
    r2 = r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000001Cu;
L08302f9c:
    { int64_t _d = (int64_t)(r3) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08303028;
L08302fa0:
    r9 = 0x14247A84u;
    r10 = 0x00000001u;
L08302fa8:
    r2 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000001Cu;
    r1 = 0x80000000u;
    r5 = 0xFFFFFFFFu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
L08302fb6:
    { int64_t _d = (int64_t)(r3) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08303032;
L08302fba:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if (fZ) goto L08303172;
L08302fc0:
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08303078;
L08302fc6:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    r8 = 0x14247A90u;
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0830304e;
L08302fd2:
    r10 = 0x14247A88u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    { int64_t _d = (int64_t)(r0) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r5)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0830547c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fZ && (fN == fV))) {
        r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    }
    if ((!fZ && (fN == fV))) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r3;
    }
    if ((!fZ && (fN == fV))) {
        r3 = 0x0000000Au;
    }
    if ((!fZ && (fN == fV))) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9)) = (uint32_t)r3;
    }
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9)) = (uint32_t)r7;
    }
    if ((fZ || (fN != fV))) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r5;
    }
    if ((fZ || (fN != fV))) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10)) = (uint32_t)r5;
    }
L08303000:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r8 = 0x14247A8Cu;
    r10 = r5 - 0x00000002u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r5) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000000Bu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = (r10 & ~sh_asr(r10, 31u));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r5 = 0x0000000Bu;
    }
    r10 = r10 + 0x00000001u;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L0830301e:
    { int64_t _d = (int64_t)(r10) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r5)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L08303056;
L08303022:
    r10 = 0x00000000u;
    goto L08302fa8;
L08303028:
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r1)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r3)) = (uint8_t)r2;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L08302f9c;
L08303032:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 1;
    if (r7 != 0) goto L0830304a;
L08303038:
    r7 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r3));
    if (r7 != 0) goto L0830304a;
L0830303e:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r3 << 3)));
    { int64_t _d = (int64_t)(r7) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r1)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fZ && (fN == fV))) {
        r1 = r7;
    }
    if ((!fZ && (fN == fV))) {
        r5 = r3;
    }
L0830304a:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L08302fb6;
L0830304e:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9)) = (uint32_t)r7;
    goto L08303000;
L08303056:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + (r10 << 3)));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r11 = r3 - r2;
    r0 = r11;
    r0 = ext_0830547c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x0000004Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000004Du)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L08303072;
L0830306c:
    r0 = r11;
    r0 = ext_0830547c(r0, r1, r2, r3);
L08303072:
    r10 = r10 + 0x00000001u;
    goto L0830301e;
L08303078:
    r3 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000028u;
    r3 = r3 + r5;
    r5 = r4 + sh_lsl(r5, 3u);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -12)) = (uint8_t)r2;
    r3 = 0x00000026u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r11;
    r3 = sh_asr(r3, 0x00000008u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r8 = r4;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08303098:
    { int64_t _d = (int64_t)(r7) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x0000000Cu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08302fa8;
L0830309c:
    r3 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r7));
    if (r3 != 0) goto L083030fc;
L083030a2:
    r3 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000001Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r7));
    if (r3 != 0) goto L083030fc;
L083030a8:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 4));
    r0 = r0 - r11;
    r0 = ext_0830547c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 948));
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L083030fc;
L083030ba:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r3 = 0x0007A120u;
    lr_ = r1 + r2;
    { int64_t _d = (int64_t)(lr_) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r3)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fZ && (fN == fV))) {
        r3 = 0x00000003u;
    }
    if ((fZ || (fN != fV))) {
        r3 = 0x00000000u;
    }
    lr_ = sh_asr(lr_, r3);
    _res = lr_;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fZ) goto L083030ee;
L083030d4:
    r0 = (uint32_t)((int32_t)r1 >> (r3 & 0xFFu));
    r3 = (uint32_t)((int32_t)r2 >> (r3 & 0xFFu));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 4));
    r3 = r2 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = r2 * r0 + r3;
    r3 = (uint32_t)(lr_ == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)lr_ == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)lr_);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r3;
L083030ee:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r2 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    r3 = r3 + r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r7)) = (uint8_t)r3;
L083030fc:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r8 = r8 + 0x00000008u;
    goto L08303098;
L08303104:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r3));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08303122;
L0830310a:
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08303120;
L0830310e:
    r2 = r4 + sh_lsl(r5, 3u);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + (r3 << 3)));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r3 << 3)));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r5 << 3))) = (uint32_t)r2;
L08303120:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
L08303122:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L08303124:
    { int64_t _d = (int64_t)(r3) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08303104;
L08303128:
    r3 = *(volatile uint32_t *)((_frame + 956));
    r8 = 0x80000000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r5;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08303132:
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L0830317a;
L08303136:
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r4 + 0x00000004u;
L0830313c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = r4 + sh_lsl(r3, 3u);
    { int64_t _d = (int64_t)(r7) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r5)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    if ((fN != fV)) goto L0830318a;
L08303148:
    if (r0 == 0) goto L08303150;
L0830314a:
    r3 = 0x05DC0000u;
    r0 = (uint32_t)(r0 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r0 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r0);
L08303150:
    r3 = *(volatile uint32_t *)((_frame + 952));
    r5 = 0x14247A8Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r4 = r4 + sh_lsl(r0, 3u);
    r2 = 0x00000048u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = r1 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 + sh_asr(r2, 8u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08303172:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L08303124;
L0830317a:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r3 << 3)));
    { int64_t _d = (int64_t)(r2) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r8)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fZ && (fN == fV))) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r3;
    }
    if ((!fZ && (fN == fV))) {
        r8 = r2;
    }
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L08303132;
L0830318a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + (r7 << 3)));
    r0 = r3 - sh_lsl(r0, 1u);
    r0 = ext_0830547c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r7 << 3)));
    r2 = r8 + sh_lsl(r8, 1u);
    { int64_t _d = (int64_t)(r3) - (sh_asr(r2, 2u));
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (sh_asr(r2, 2u))) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L083031c0;
L083031a4:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = r4 + sh_lsl(r2, 3u);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    { int64_t _d = (int64_t)(r0) - (sh_asr(r1, 3u));
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (sh_asr(r1, 3u))) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L083031c0;
L083031b2:
    { int64_t _d = (int64_t)(r2) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r7)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083031c0;
L083031b6:
    { int64_t _d = (int64_t)(r3) - (0x00003200u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00003200u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fZ && (fN == fV))) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r7;
    }
    if ((!fZ && (fN == fV))) {
        r8 = r3;
    }
L083031c0:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L0830313c;
    return r0;
}
