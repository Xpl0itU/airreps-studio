/*
 * app_fn_082f2d80 -- S865 stock function at 0x082f2d80.
 *
 * C conversion (Task FH, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FH run,
 * 2026-12-19): standard seeded differential PASS (127 cases);
 * generic directed corpora 148+96 compared, zero failures;
 * block coverage 2/2 (full).
 * The CQ-era generator produced no candidate for this record (FE class (iv-a)): its smlawt insn was an unsupported generator shape. Task FH taught the generator the smlawb/smlawt forms (32x16 -> high word, accumulated) in gen_band.py; the generated candidate then passes the full chain at full coverage.
 * Callees are external symbols (ext_*), resolved by the link map.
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
uint32_t app_fn_082f2d80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082f2d80;
L082f2d80:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = r11;
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 68));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 64));
    r3 = 0x08336B18u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r9 = (uint32_t)(((int64_t)(int32_t)r12 * (int32_t)(int16_t)(r4 >> 16)) >> 16);
    r8 = 0x00000000u - r6;
    r10 = (uint32_t)((int32_t)r9 + (int32_t)(((int64_t)(int32_t)r8 * (int32_t)(int16_t)(r4 & 0xFFFFu)) >> 16));
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r10;
    r10 = (uint32_t)(((int64_t)(int32_t)r12 * (int32_t)(int16_t)(r4 & 0xFFFFu)) >> 16);
    r11 = (uint32_t)((int32_t)r10 + (int32_t)(((int64_t)(int32_t)r6 * (int32_t)(int16_t)(r4 >> 16)) >> 16));
    *(volatile uint32_t *)((_frame + 868)) = (uint32_t)r11;
    r6 = (uint32_t)(((int64_t)(int32_t)r7 * (int32_t)(int16_t)(r2 & 0xFFFFu)) >> 16);
    r11 = 0x00000000u - r5;
    r12 = (uint32_t)((int32_t)r6 + (int32_t)(((int64_t)(int32_t)r11 * (int32_t)(int16_t)(r2 >> 16)) >> 16));
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r12;
    r12 = (uint32_t)(((int64_t)(int32_t)r7 * (int32_t)(int16_t)(r2 >> 16)) >> 16);
    r4 = (uint32_t)((int32_t)r12 + (int32_t)(((int64_t)(int32_t)r5 * (int32_t)(int16_t)(r2 & 0xFFFFu)) >> 16));
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r4;
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 12));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 60));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 56));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r9 = (uint32_t)(((int64_t)(int32_t)r10 * (int32_t)(int16_t)(r6 >> 16)) >> 16);
    r8 = 0x00000000u - r4;
    r9 = (uint32_t)((int32_t)r9 + (int32_t)(((int64_t)(int32_t)r8 * (int32_t)(int16_t)(r6 & 0xFFFFu)) >> 16));
    r11 = (uint32_t)(((int64_t)(int32_t)r10 * (int32_t)(int16_t)(r6 & 0xFFFFu)) >> 16);
    r8 = (uint32_t)((int32_t)r11 + (int32_t)(((int64_t)(int32_t)r4 * (int32_t)(int16_t)(r6 >> 16)) >> 16));
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r8;
    r6 = (uint32_t)(((int64_t)(int32_t)r5 * (int32_t)(int16_t)(r2 & 0xFFFFu)) >> 16);
    r12 = 0x00000000u - r7;
    r12 = (uint32_t)((int32_t)r6 + (int32_t)(((int64_t)(int32_t)r12 * (int32_t)(int16_t)(r2 >> 16)) >> 16));
    r4 = (uint32_t)(((int64_t)(int32_t)r5 * (int32_t)(int16_t)(r2 >> 16)) >> 16);
    r10 = (uint32_t)((int32_t)r4 + (int32_t)(((int64_t)(int32_t)r7 * (int32_t)(int16_t)(r2 & 0xFFFFu)) >> 16));
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r10;
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 16));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 52));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 48));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    r6 = (uint32_t)(((int64_t)(int32_t)r8 * (int32_t)(int16_t)(r4 >> 16)) >> 16);
    r10 = 0x00000000u - r7;
    r6 = (uint32_t)((int32_t)r6 + (int32_t)(((int64_t)(int32_t)r10 * (int32_t)(int16_t)(r4 & 0xFFFFu)) >> 16));
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r6;
    r6 = (uint32_t)(((int64_t)(int32_t)r8 * (int32_t)(int16_t)(r4 & 0xFFFFu)) >> 16);
    r10 = (uint32_t)((int32_t)r6 + (int32_t)(((int64_t)(int32_t)r7 * (int32_t)(int16_t)(r4 >> 16)) >> 16));
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r10;
    r11 = (uint32_t)(((int64_t)(int32_t)r5 * (int32_t)(int16_t)(r2 & 0xFFFFu)) >> 16);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 20));
    { int64_t _d = (int64_t)(0x00000000u) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r6)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r7 = (uint32_t)((int32_t)r11 + (int32_t)(((int64_t)(int32_t)r7 * (int32_t)(int16_t)(r2 >> 16)) >> 16));
    r8 = (uint32_t)(((int64_t)(int32_t)r5 * (int32_t)(int16_t)(r2 >> 16)) >> 16);
    r8 = (uint32_t)((int32_t)r8 + (int32_t)(((int64_t)(int32_t)r6 * (int32_t)(int16_t)(r2 & 0xFFFFu)) >> 16));
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r8;
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 24));
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 40));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 28));
    r11 = (uint32_t)(((int64_t)(int32_t)r10 * (int32_t)(int16_t)(r6 >> 16)) >> 16);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 44));
    { int64_t _d = (int64_t)(0x00000000u) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r5)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r4 = (uint32_t)((int32_t)r11 + (int32_t)(((int64_t)(int32_t)r4 * (int32_t)(int16_t)(r6 & 0xFFFFu)) >> 16));
    r10 = (uint32_t)(((int64_t)(int32_t)r10 * (int32_t)(int16_t)(r6 & 0xFFFFu)) >> 16);
    r11 = (uint32_t)((int32_t)r10 + (int32_t)(((int64_t)(int32_t)r5 * (int32_t)(int16_t)(r6 >> 16)) >> 16));
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r11;
    r11 = (uint32_t)(((int64_t)(int32_t)r8 * (int32_t)(int16_t)(r2 & 0xFFFFu)) >> 16);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 28));
    { int64_t _d = (int64_t)(0x00000000u) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r5)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r11 = (uint32_t)((int32_t)r11 + (int32_t)(((int64_t)(int32_t)r6 * (int32_t)(int16_t)(r2 >> 16)) >> 16));
    r6 = (uint32_t)(((int64_t)(int32_t)r8 * (int32_t)(int16_t)(r2 >> 16)) >> 16);
    r6 = (uint32_t)((int32_t)r6 + (int32_t)(((int64_t)(int32_t)r5 * (int32_t)(int16_t)(r2 & 0xFFFFu)) >> 16));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r6;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 32));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 36));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 32));
    r8 = (uint32_t)(((int64_t)(int32_t)r2 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    { int64_t _d = (int64_t)(0x00000000u) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r1)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r6 = (uint32_t)((int32_t)r8 + (int32_t)(((int64_t)(int32_t)r5 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16));
    r10 = (uint32_t)(((int64_t)(int32_t)r2 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    r8 = (uint32_t)((int32_t)r10 + (int32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r3 >> 16)) >> 16));
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r8;
    r10 = r12 + r7;
    r5 = r12 - r7;
    r12 = r4 + r9;
    r4 = r4 - r9;
    r7 = *(volatile uint32_t *)((_frame + 860));
    r7 = r7 + r11;
    r8 = *(volatile uint32_t *)((_frame + 852));
    r8 = r8 + r6;
    r2 = *(volatile uint32_t *)((_frame + 852));
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r1 = *(volatile uint32_t *)((_frame + 864));
    r1 = r1 + r7;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r1;
    r3 = r10 + r12;
    r3 = r3 + r8;
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r3;
    r3 = 0x083366D4u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 848)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)((_frame + 860));
    r2 = r2 - r11;
    r11 = (uint32_t)(((int64_t)(int32_t)r2 * (int32_t)(int16_t)(r1 >> 16)) >> 16);
    r9 = r5 - r4;
    r9 = r9 + r6;
    r1 = (uint32_t)(((int64_t)(int32_t)r9 * (int32_t)(int16_t)(r1 >> 16)) >> 16);
    *(volatile uint32_t *)((_frame + 876)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r2 = r12 - r8;
    r9 = (uint32_t)(((int64_t)(int32_t)r2 * (int32_t)(int16_t)(r1 >> 16)) >> 16);
    r2 = r10 - r8;
    r8 = (uint32_t)(((int64_t)(int32_t)r2 * (int32_t)(int16_t)(r1 & 0xFFFFu)) >> 16);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r10 = r10 - r12;
    r10 = (uint32_t)(((int64_t)(int32_t)r10 * (int32_t)(int16_t)(r2 >> 16)) >> 16);
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r10;
    r12 = r4 + r6;
    r10 = (uint32_t)(((int64_t)(int32_t)r12 * (int32_t)(int16_t)(r2 & 0xFFFFu)) >> 16);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    { int64_t _d = (int64_t)(r5) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r6)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r6 = (uint32_t)(((int64_t)(int32_t)r6 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    r4 = r4 + r5;
    r4 = (uint32_t)(((int64_t)(int32_t)r4 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    r11 = r11 << (0x00000001u & 0xFFu);
    r12 = *(volatile uint32_t *)((_frame + 864));
    r7 = r12 - sh_asr(r7, 1u);
    r10 = r10 << (0x00000001u & 0xFFu);
    r9 = r9 << (0x00000001u & 0xFFu);
    r6 = sh_lsl(r6, 0x00000001u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r8 = r8 << (0x00000001u & 0xFFu);
    r12 = *(volatile uint32_t *)((_frame + 852));
    r5 = 0x00000000u - r12;
    r12 = *(volatile uint32_t *)((_frame + 856));
    r5 = r5 - r12;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r5;
    r4 = sh_lsl(r4, 0x00000001u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r12 = r6 + r11;
    r5 = r4 - r12;
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r5;
    r5 = *(volatile uint32_t *)((_frame + 880));
    r12 = r5 << (0x00000001u & 0xFFu);
    r5 = r9 + r7;
    r5 = r12 - r5;
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r5;
    r5 = *(volatile uint32_t *)((_frame + 876));
    r5 = sh_lsl(r5, 0x00000001u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 876)) = (uint32_t)r5;
    r5 = r7 - r9;
    r9 = r5 - r8;
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r9;
    r5 = r11 - r10;
    { int64_t _d = (int64_t)(r5) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r6)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)((_frame + 884)) = (uint32_t)r6;
    r6 = *(volatile uint32_t *)((_frame + 852));
    r5 = *(volatile uint32_t *)((_frame + 856));
    r6 = sh_asr(r5, 1u) - r6;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r6;
    r11 = r11 + r10;
    r11 = r11 + r4;
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r11;
    r7 = r7 + r8;
    r7 = r7 + r12;
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r7;
    r12 = *(volatile uint32_t *)((_frame + 896));
    r7 = *(volatile uint32_t *)((_frame + 904));
    r12 = r12 + r7;
    r11 = *(volatile uint32_t *)((_frame + 896));
    r10 = r11 - r7;
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r10;
    r7 = *(volatile uint32_t *)((_frame + 908));
    r8 = *(volatile uint32_t *)((_frame + 872));
    r7 = r7 + r8;
    r9 = *(volatile uint32_t *)((_frame + 908));
    r4 = r9 - r8;
    r9 = *(volatile uint32_t *)((_frame + 892));
    r5 = *(volatile uint32_t *)((_frame + 912));
    r9 = r9 + r5;
    r8 = *(volatile uint32_t *)((_frame + 916));
    r6 = *(volatile uint32_t *)((_frame + 868));
    r8 = r8 + r6;
    r11 = *(volatile uint32_t *)((_frame + 916));
    r6 = r11 - r6;
    r10 = *(volatile uint32_t *)((_frame + 900));
    r10 = r10 + r9;
    *(volatile uint32_t *)((_frame + 868)) = (uint32_t)r10;
    r11 = r12 + r7;
    r11 = r11 + r8;
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r11;
    r10 = *(volatile uint32_t *)((_frame + 892));
    r5 = r10 - r5;
    r11 = r5;
    r5 = *(volatile uint32_t *)((_frame + 848));
    r10 = (uint32_t)(((int64_t)(int32_t)r11 * (int32_t)(int16_t)(r5 >> 16)) >> 16);
    r5 = *(volatile uint32_t *)((_frame + 896));
    r11 = r5 - r4;
    r11 = r11 + r6;
    r5 = *(volatile uint32_t *)((_frame + 848));
    r5 = (uint32_t)(((int64_t)(int32_t)r11 * (int32_t)(int16_t)(r5 >> 16)) >> 16);
    *(volatile uint32_t *)((_frame + 848)) = (uint32_t)r5;
    r5 = r7 - r8;
    r5 = (uint32_t)(((int64_t)(int32_t)r5 * (int32_t)(int16_t)(r1 >> 16)) >> 16);
    r8 = r12 - r8;
    r8 = (uint32_t)(((int64_t)(int32_t)r8 * (int32_t)(int16_t)(r1 & 0xFFFFu)) >> 16);
    r1 = r12 - r7;
    r12 = (uint32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r2 >> 16)) >> 16);
    { uint64_t _s = (uint64_t)(r4) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r2 = (uint32_t)(((int64_t)(int32_t)r7 * (int32_t)(int16_t)(r2 & 0xFFFFu)) >> 16);
    r1 = *(volatile uint32_t *)((_frame + 896));
    { int64_t _d = (int64_t)(r1) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r6)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r6 = (uint32_t)(((int64_t)(int32_t)r6 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    r4 = r4 + r1;
    r3 = (uint32_t)(((int64_t)(int32_t)r4 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    r10 = r10 << (0x00000001u & 0xFFu);
    r4 = *(volatile uint32_t *)((_frame + 900));
    r9 = r4 - sh_asr(r9, 1u);
    r2 = sh_lsl(r2, 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = r2 + r10;
    goto L082f304c;
L082f304c:
    r11 = r5 << (0x00000001u & 0xFFu);
    r7 = r11 + r9;
    r2 = r10 - r2;
    r11 = r9 - r11;
    r6 = sh_lsl(r6, 0x00000001u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r10 = r10 + r6;
    r8 = r8 << (0x00000001u & 0xFFu);
    r9 = r9 + r8;
    r12 = r12 << (0x00000001u & 0xFFu);
    r9 = r9 + r12;
    r5 = *(volatile uint32_t *)((_frame + 860));
    r1 = r5 - r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r1;
    r9 = 0x00000000u - r9;
    r1 = r9 - r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint32_t)r1;
    r3 = sh_lsl(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = r4 + r3;
    r5 = *(volatile uint32_t *)((_frame + 864));
    { int64_t _d = (int64_t)(r5) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r4)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint32_t)r1;
    { int64_t _d = (int64_t)(0x00000000u) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r4)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r4) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r5)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16)) = (uint32_t)r5;
    r1 = *(volatile uint32_t *)((_frame + 868));
    r4 = *(volatile uint32_t *)((_frame + 872));
    r9 = r1 - sh_asr(r4, 1u);
    r5 = *(volatile uint32_t *)((_frame + 876));
    r5 = r5 + r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = (uint32_t)r5;
    r1 = *(volatile uint32_t *)((_frame + 876));
    r4 = r9 - r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24)) = (uint32_t)r4;
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r2 = *(volatile uint32_t *)((_frame + 880));
    r2 = r2 + r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 28)) = (uint32_t)r2;
    r5 = *(volatile uint32_t *)((_frame + 880));
    { int64_t _d = (int64_t)(r6) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r5)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 32)) = (uint32_t)r1;
    r11 = r11 - r8;
    r4 = *(volatile uint32_t *)((_frame + 884));
    r6 = r11 - r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 36)) = (uint32_t)r6;
    r4 = r4 + r11;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 40)) = (uint32_t)r4;
    r8 = *(volatile uint32_t *)((_frame + 848));
    r9 = r8 << (0x00000001u & 0xFFu);
    r5 = *(volatile uint32_t *)((_frame + 852));
    r2 = r9 - r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 44)) = (uint32_t)r2;
    r1 = r5;
    r1 = r1 + r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 48)) = (uint32_t)r1;
    r7 = r12 - r7;
    r4 = *(volatile uint32_t *)((_frame + 856));
    { int64_t _d = (int64_t)(r7) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r4)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 52)) = (uint32_t)r6;
    r4 = r4 + r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 56)) = (uint32_t)r4;
    r10 = r3 - r10;
    r5 = *(volatile uint32_t *)((_frame + 888));
    r3 = r10 - r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 60)) = (uint32_t)r3;
    r2 = r5;
    r2 = r2 + r10;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 64)) = (uint32_t)r2;
    r1 = *(volatile uint32_t *)((_frame + 868));
    r7 = *(volatile uint32_t *)((_frame + 872));
    r1 = r1 + r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 68)) = (uint32_t)r1;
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
