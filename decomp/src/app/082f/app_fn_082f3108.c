/*
 * app_fn_082f3108 -- S865 stock function at 0x082F3108.
 *
 * C conversion (Task FS, 2026-12-20) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FS run, 2026-12-20): byte ladder across GCC
 * 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0 (no byte-identical build); semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 4/4 (full). Pool-relocation class: the literal-pool word lies outside the census span; the faithful VMA runner's verdict decides (Task FQ conviction, ae2_probe pool retry).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082f3108__082f3108.c.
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
uint32_t fn_082f3108(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082f3108;
L082f3108:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = r11;
    r7 = 0x0833632Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 60));
    r4 = (uint32_t)(((int64_t)(int32_t)r6 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    r4 = (uint32_t)((int32_t)r4 + (int32_t)(((int64_t)(int32_t)r5 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16));
    r8 = (uint32_t)(((int64_t)(int32_t)r6 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    r9 = (uint32_t)(((int64_t)(int32_t)r5 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    r6 = r8 - r9;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 48));
    r12 = (uint32_t)(((int64_t)(int32_t)r10 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    r12 = (uint32_t)((int32_t)r12 + (int32_t)(((int64_t)(int32_t)r5 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16));
    r11 = (uint32_t)(((int64_t)(int32_t)r10 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    r8 = (uint32_t)(((int64_t)(int32_t)r5 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    r8 = r8 - r11;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 36));
    r0 = (uint32_t)(((int64_t)(int32_t)r5 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    r0 = (uint32_t)((int32_t)r0 + (int32_t)(((int64_t)(int32_t)r7 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16));
    r9 = (uint32_t)(((int64_t)(int32_t)r5 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    r10 = (uint32_t)(((int64_t)(int32_t)r7 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    r5 = r9 - r10;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f31cc;
L082f3162:
    r10 = sh_asr(r4, 1u) - r12;
    r11 = r10 + sh_asr(r0, 1u);
    { int64_t _d = (int64_t)(r6) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r5)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r7 = 0x6EDAu;
    r10 = (uint32_t)(((int64_t)(int32_t)r3 * (int32_t)(int16_t)(r7 & 0xFFFFu)) >> 16);
    r3 = r11 + sh_lsl(r10, 1u);
    r9 = 0x08335C10u;
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 72));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r7 = (uint32_t)((int32_t)r2 + (int32_t)(((int64_t)(int32_t)r3 * (int32_t)(int16_t)(r11 >> 16)) >> 16));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r11 = (uint32_t)((int32_t)r2 + (int32_t)(((int64_t)(int32_t)r3 * (int32_t)(int16_t)(r11 & 0xFFFFu)) >> 16));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4)) = (uint32_t)r11;
    r7 = r3 - sh_lsl(r10, 2u);
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 76));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    r2 = (uint32_t)((int32_t)r3 + (int32_t)(((int64_t)(int32_t)r7 * (int32_t)(int16_t)(r10 >> 16)) >> 16));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 12));
    r7 = (uint32_t)((int32_t)r3 + (int32_t)(((int64_t)(int32_t)r7 * (int32_t)(int16_t)(r10 & 0xFFFFu)) >> 16));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 8)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 12)) = (uint32_t)r7;
    r11 = r6 + r8;
    r11 = r11 + r5;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 80));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 16));
    r9 = (uint32_t)((int32_t)r2 + (int32_t)(((int64_t)(int32_t)r11 * (int32_t)(int16_t)(r3 >> 16)) >> 16));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 20));
    r7 = (uint32_t)((int32_t)r2 + (int32_t)(((int64_t)(int32_t)r11 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 16)) = (uint32_t)r9;
    r9 = r1 + 0x00000018u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 20)) = (uint32_t)r7;
    goto L082f3228;
L082f31cc:
    r2 = sh_asr(r4, 1u) - r12;
    r7 = r2 + sh_asr(r0, 1u);
    r11 = r6 - r5;
    r3 = 0x6EDAu;
    r9 = (uint32_t)(((int64_t)(int32_t)r11 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    r2 = r9 << (0x00000001u & 0xFFu);
    r9 = r2 + r7;
    r3 = 0x08335C10u;
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 72));
    r11 = (uint32_t)(((int64_t)(int32_t)r9 * (int32_t)(int16_t)(r10 >> 16)) >> 16);
    r9 = (uint32_t)(((int64_t)(int32_t)r9 * (int32_t)(int16_t)(r10 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r11;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4)) = (uint32_t)r9;
    { int64_t _d = (int64_t)(r7) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r2)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 76));
    r10 = (uint32_t)(((int64_t)(int32_t)r2 * (int32_t)(int16_t)(r7 >> 16)) >> 16);
    r2 = (uint32_t)(((int64_t)(int32_t)r2 * (int32_t)(int16_t)(r7 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 8)) = (uint32_t)r10;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 12)) = (uint32_t)r2;
    r11 = r6 + r8;
    r11 = r11 + r5;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80));
    r7 = (uint32_t)(((int64_t)(int32_t)r11 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    r2 = (uint32_t)(((int64_t)(int32_t)r11 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 16)) = (uint32_t)r7;
    r9 = r1 + 0x00000018u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 20)) = (uint32_t)r2;
L082f3228:
    r1 = sh_asr(r6, 1u) - r8;
    r5 = r1 + sh_asr(r5, 1u);
    { int64_t _d = (int64_t)(r0) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r4)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r6 = 0x6EDAu;
    r2 = (uint32_t)(((int64_t)(int32_t)r3 * (int32_t)(int16_t)(r6 & 0xFFFFu)) >> 16);
    r10 = r2 << (0x00000001u & 0xFFu);
    r11 = r10 + r5;
    r3 = 0x08335C10u;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 84));
    r8 = (uint32_t)(((int64_t)(int32_t)r11 * (int32_t)(int16_t)(r7 >> 16)) >> 16);
    r1 = (uint32_t)(((int64_t)(int32_t)r11 * (int32_t)(int16_t)(r7 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9)) = (uint32_t)r8;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 4)) = (uint32_t)r1;
    r5 = r10 - r5;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 88));
    r6 = (uint32_t)(((int64_t)(int32_t)r5 * (int32_t)(int16_t)(r2 >> 16)) >> 16);
    r7 = (uint32_t)(((int64_t)(int32_t)r5 * (int32_t)(int16_t)(r2 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 8)) = (uint32_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 12)) = (uint32_t)r7;
    r4 = r4 + r12;
    r0 = r0 + r4;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 92));
    r3 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r4 >> 16)) >> 16);
    r0 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r4 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 16)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 20)) = (uint32_t)r0;
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    r11 = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
