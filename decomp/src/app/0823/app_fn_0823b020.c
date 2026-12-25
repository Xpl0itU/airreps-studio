/*
 * app_fn_0823b020 -- S865 stock function at 0x0823B020.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 16/16 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0823b020__0823b020.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823ae2a(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_0823b020(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0823b020;
L0823b020:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r5 = r2;
    r7 = r3;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0823b02c:
    { int64_t _d = (int64_t)(r6) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r1)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r1 - r6;
    if (fZ) goto L0823b03c;
L0823b034:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 128));
    { int64_t _d = (int64_t)(r3) - (0x0000003Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0823b094;
L0823b03c:
    r8 = (r10 & ~0x0000003Fu);
    r3 = r8 + r6;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r9 = r6;
    r1 = r4 + 0x00000040u;
    r11 = r4 + 0x00000048u;
L0823b050:
    r3 = *(volatile uint32_t *)((_frame + 976));
    { int64_t _d = (int64_t)(r9) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r3)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823b0ae;
L0823b056:
    r3 = r10 >> (0x00000006u & 0xFFu);
    r2 = ~0x0000003Fu;
    r10 = r2 * r3 + r10;
    r6 = r6 + r8;
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823b08c;
L0823b06a:
    r9 = r4 + 0x00000040u;
    r1 = r9;
    r0 = r4;
    r0 = ext_0823ae2a(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r5 = r5 + r6;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r3;
    r7 = r7 + r6;
    r2 = r10 + r5;
L0823b084:
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823b15e;
L0823b088:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 128)) = (uint32_t)r10;
L0823b08c:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0823b094:
    r3 = r3 + r4;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r6));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 64));
    r3 = (r3 ^ r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r6)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 128));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 128)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L0823b02c;
L0823b0ae:
    r0 = r4;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r1;
    r0 = ext_0823ae2a(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r1 = *(volatile uint32_t *)((_frame + 980));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r3;
    r2 = r5 + r9;
    r0 = r4;
    r3 = r7 + r9;
L0823b0c8:
    { uint64_t _s = (uint64_t)(r0) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r0) - (r11);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r11)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + 0x00000008u;
    r3 = r3 + 0x00000008u;
    if (!fZ) goto L0823b0dc;
L0823b0d6:
    r9 = r9 + 0x00000040u;
    goto L0823b050;
L0823b0dc:
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 56));
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + -8));
    r12 = (r12 ^ lr_);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -8)) = (uint8_t)r12;
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 57));
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + -7));
    r12 = (r12 ^ lr_);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -7)) = (uint8_t)r12;
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 58));
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + -6));
    r12 = (r12 ^ lr_);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -6)) = (uint8_t)r12;
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 59));
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + -5));
    r12 = (r12 ^ lr_);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -5)) = (uint8_t)r12;
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 60));
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + -4));
    r12 = (r12 ^ lr_);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -4)) = (uint8_t)r12;
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 61));
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + -3));
    r12 = (r12 ^ lr_);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -3)) = (uint8_t)r12;
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 62));
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + -2));
    r12 = (r12 ^ lr_);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -2)) = (uint8_t)r12;
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + -1));
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 63));
    r12 = (r12 ^ lr_);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -1)) = (uint8_t)r12;
    goto L0823b0c8;
L0823b15e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r5 += 1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9));
    r9 += 1;
    r3 = (r3 ^ r1);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r3;
    r7 += 1;
    goto L0823b084;
    return r0;
}
