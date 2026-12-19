/*
 * app_fn_082f359c -- S865 stock function at 0x082f359c.
 *
 * C conversion (Task FJ, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FJ run,
 * 2026-12-19): standard seeded differential PASS (128 cases);
 * generic directed corpora 148+96 compared, zero failures;
 * bespoke formed corpus 1 compared, zero failures; block
 * coverage 7/7 (full).
 * Twin of 0x082f3308 (the negative-shift phase pair):
 * same bespoke shape, same Task FJ correction. The
 * bespoke case forms the stack-passed fifth argument
 * (r5, loaded from [sp, #0x80] at entry, poked to 3),
 * the gate for the second phase loop. Task FI2
 * convicted a "frame-as-data" ceiling for this case's
 * failure (exit r0: orig 0x00000000 vs cand 0x00101048);
 * Task FJ's frame trace refutes that diagnosis: the
 * candidate never took the r5 != 0 arm at all. The
 * case's absolute entry-stack poke lands in dead
 * window memory for the candidate, whose render reads
 * the argument from _frame + FRAME_PAD (gen_band's
 * caller-memory half, never seeded by the harness), so
 * the candidate's r5 stayed 0 and it ran the r5 == 0
 * arm end-to-end. The case now goes through the Task
 * EI frame-poke conversion (verify_ej._convert,
 * applied in the bespoke builder): the original keeps
 * the absolute entry-stack poke, the candidate receives
 * the same word in _frame. With the argument visible
 * both sides take the same arm, and the abstracted
 * callee ext_082f2d80's out-buffer read-backs agree
 * (zeroed under the plain abstraction, identically on
 * both sides). No callee writes-model is involved.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_082f2d80(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_082f359c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082f359c;
L082f359c:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r11 = r0;
    r6 = r1;
    r9 = r2;
    r4 = r3;
    r5 = *(volatile uint32_t *)((_frame + 1024));
    r0 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000010u;
    r1 = r11;
    r0 = ext_082f2d80(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f36f4;
L082f35ba:
    r7 = r11 + 0x00000044u;
    r1 = r6 + 0x00000008u;
    r2 = r11 + 0x00000020u;
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r2;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000030u;
    r8 = 0x08336BBCu;
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r11;
    r2 = r9;
L082f35d8:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r10 += -4;
    r11 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000010u;
    r11 = r11 + r3;
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 36));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r8));
    r6 = (uint32_t)(((int64_t)(int32_t)r5 * (int32_t)(int16_t)(r0 & 0xFFFFu)) >> 16);
    r9 = (uint32_t)((int32_t)r6 >> (r2 & 0xFFu));
    r5 = (uint32_t)(((int64_t)(int32_t)r5 * (int32_t)(int16_t)(r0 >> 16)) >> 16);
    r11 = (uint32_t)((int32_t)r5 >> (r2 & 0xFFu));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -4));
    r5 = (uint32_t)((int32_t)r6 >> (r4 & 0xFFu));
    r6 = r5 - r11;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -8));
    r5 = sh_asr(r5, r4);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = r5 + r9;
    r9 = *(volatile uint32_t *)((_frame + 900));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + r3)) = (uint32_t)r5;
    { int64_t _d = (int64_t)(r7) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000004u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4)) = (uint32_t)r6;
    r6 = (uint32_t)(((int64_t)(int32_t)r12 * (int32_t)(int16_t)(r0 >> 16)) >> 16);
    r0 = (uint32_t)(((int64_t)(int32_t)r12 * (int32_t)(int16_t)(r0 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -8)) = (uint32_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -4)) = (uint32_t)r0;
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r12 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000010u;
    r12 = r12 + r3;
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 36));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + r3));
    r5 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r6 & 0xFFFFu)) >> 16);
    r11 = (uint32_t)((int32_t)r5 >> (r2 & 0xFFu));
    r9 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r6 >> 16)) >> 16);
    r0 = (uint32_t)((int32_t)r9 >> (r2 & 0xFFu));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    { uint64_t _s = (uint64_t)(r1) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r9 = (uint32_t)((int32_t)r5 >> (r4 & 0xFFu));
    r5 = r9 - r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -8));
    r0 = sh_asr(r0, r4);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r0 + r11;
    r11 = *(volatile uint32_t *)((_frame + 900));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + r3)) = (uint32_t)r0;
    r9 = r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9)) = (uint32_t)r5;
    r9 += -4;
    r5 = (uint32_t)(((int64_t)(int32_t)r12 * (int32_t)(int16_t)(r6 >> 16)) >> 16);
    r6 = (uint32_t)(((int64_t)(int32_t)r12 * (int32_t)(int16_t)(r6 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -8)) = (uint32_t)r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -4)) = (uint32_t)r6;
    r12 = r3 + 0x00000004u;
    r0 = r1 + 0x00000008u;
    r10 = r10 - 0x00000008u;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 4));
    r11 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000010u;
    r11 = r11 + r12;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 36));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + r8));
    r11 = (uint32_t)(((int64_t)(int32_t)r6 * (int32_t)(int16_t)(r5 & 0xFFFFu)) >> 16);
    r11 = (uint32_t)((int32_t)r11 >> (r2 & 0xFFu));
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r11;
    r6 = (uint32_t)(((int64_t)(int32_t)r6 * (int32_t)(int16_t)(r5 >> 16)) >> 16);
    r11 = (uint32_t)((int32_t)r6 >> (r2 & 0xFFu));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r6 = sh_asr(r6, r4);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r6 = r6 - r11;
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r6;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + -8));
    r6 = sh_asr(r6, r4);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r11 = *(volatile uint32_t *)((_frame + 904));
    r6 = r6 + r11;
    r11 = *(volatile uint32_t *)((_frame + 900));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + r12)) = (uint32_t)r6;
    { int64_t _d = (int64_t)(r7) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000008u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r6 = *(volatile uint32_t *)((_frame + 896));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4)) = (uint32_t)r6;
    r6 = (uint32_t)(((int64_t)(int32_t)r9 * (int32_t)(int16_t)(r5 >> 16)) >> 16);
    r5 = (uint32_t)(((int64_t)(int32_t)r9 * (int32_t)(int16_t)(r5 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + -8)) = (uint32_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4)) = (uint32_t)r5;
    { uint64_t _s = (uint64_t)(r3) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r12 = *(volatile uint32_t *)((_frame + 908));
    { int64_t _d = (int64_t)(r7) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r12)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f35d8;
L082f36f2:
    goto L082f3820;
L082f36f4:
    r0 = r11 + 0x00000044u;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = r1 + sh_lsl(r1, 3u);
    r3 = 0x08335C10u;
    r7 = r3 + sh_lsl(r2, 3u);
    r3 = r7 + 0x00000008u;
    r1 = r6 + 0x00000008u;
    r7 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000034u;
    r8 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000030u;
    r5 = r8;
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r0;
    r2 = r9;
L082f3718:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r5 += -4;
    { uint64_t _s = (uint64_t)(r7) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + -4));
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -8));
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -4));
    r0 = (uint32_t)(((int64_t)(int32_t)r6 * (int32_t)(int16_t)(r10 >> 16)) >> 16);
    r9 = (uint32_t)((int32_t)r0 >> (r2 & 0xFFu));
    r6 = (uint32_t)(((int64_t)(int32_t)r6 * (int32_t)(int16_t)(r10 & 0xFFFFu)) >> 16);
    r10 = (uint32_t)((int32_t)r6 >> (r2 & 0xFFu));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -4));
    r6 = (uint32_t)((int32_t)r0 >> (r4 & 0xFFu));
    r10 = r10 + r6;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -8));
    r6 = (uint32_t)((int32_t)r0 >> (r4 & 0xFFu));
    r6 = r6 + r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11)) = (uint32_t)r6;
    r11 += 4;
    r9 = *(volatile uint32_t *)((_frame + 900));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9)) = (uint32_t)r10;
    r9 += -4;
    r6 = (uint32_t)(((int64_t)(int32_t)r12 * (int32_t)(int16_t)(r8 >> 16)) >> 16);
    r0 = (uint32_t)(((int64_t)(int32_t)r12 * (int32_t)(int16_t)(r8 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -8)) = (uint32_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -4)) = (uint32_t)r0;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r8 = r7;
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r8 += 4;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 += 8;
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -4));
    r10 = (uint32_t)(((int64_t)(int32_t)r6 * (int32_t)(int16_t)(r0 >> 16)) >> 16);
    r10 = (uint32_t)((int32_t)r10 >> (r2 & 0xFFu));
    r6 = (uint32_t)(((int64_t)(int32_t)r6 * (int32_t)(int16_t)(r0 & 0xFFFFu)) >> 16);
    r0 = (uint32_t)((int32_t)r6 >> (r2 & 0xFFu));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    { uint64_t _s = (uint64_t)(r1) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r6 = sh_asr(r6, r4);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r6 = r6 + r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -8));
    r0 = sh_asr(r0, r4);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r0 + r10;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9)) = (uint32_t)r6;
    r6 = (uint32_t)(((int64_t)(int32_t)r12 * (int32_t)(int16_t)(r8 >> 16)) >> 16);
    r0 = (uint32_t)(((int64_t)(int32_t)r12 * (int32_t)(int16_t)(r8 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -8)) = (uint32_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -4)) = (uint32_t)r0;
    r8 = r3;
    r6 = r1 + 0x00000008u;
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { uint64_t _s = (uint64_t)(r7) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r8 += 8;
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + -4));
    r0 = (uint32_t)(((int64_t)(int32_t)r12 * (int32_t)(int16_t)(r10 >> 16)) >> 16);
    r0 = sh_asr(r0, r2);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r0;
    r0 = (uint32_t)(((int64_t)(int32_t)r12 * (int32_t)(int16_t)(r10 & 0xFFFFu)) >> 16);
    r12 = (uint32_t)((int32_t)r0 >> (r2 & 0xFFu));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r10 = (uint32_t)((int32_t)r0 >> (r4 & 0xFFu));
    r12 = r12 + r10;
    r11 = r11 + 0x00000008u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + -8));
    r0 = sh_asr(r0, r4);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r10 = *(volatile uint32_t *)((_frame + 904));
    r0 = r0 + r10;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + -4)) = (uint32_t)r0;
    r9 = r9 - 0x00000008u;
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 4)) = (uint32_t)r12;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + -4));
    r12 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r8 >> 16)) >> 16);
    r8 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r8 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + -8)) = (uint32_t)r12;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4)) = (uint32_t)r8;
    { uint64_t _s = (uint64_t)(r3) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r6 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000058u;
    { int64_t _d = (int64_t)(r7) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r6)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f3718;
L082f3820:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
