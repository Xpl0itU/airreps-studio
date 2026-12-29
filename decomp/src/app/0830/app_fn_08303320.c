/*
 * app_fn_08303320 -- S865 stock function at 0x08303320.
 *
 * C conversion (Task MU, 2026-12-29) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task MU run, 2026-12-29): this
 * record entered Task MU in the coverage-partial
 * 1-2-uncovered-block tail (a diagnosed stay of
 * Task GU).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix): the
 * input structure was derived from the function's own
 * instruction stream (9 pointer-arg accesses, 5 arg fields, 19 global fields); 48 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 43/43 (full).
 * Joint steering drew 2 case(s) under the extended search (depth 12, budget 48).
 * Steering drew 18 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08303320__08303320.c.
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
uint32_t fn_08303320(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08303320;
L08303320:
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
    r11 = r2;
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083034a8;
L0830332c:
    r2 = 0x00000064u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = 0x0000000Au;
L08303332:
    r3 = 0x2710u;
    { int64_t _d = (int64_t)(r11) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000010u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = r3;
    }
    r3 = 0x14247B44u;
    r7 = 0x0000000Au;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08303342:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    if (!fZ) goto L0830350e;
L08303348:
    r3 = 0x14247AA8u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 124)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 164)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 204)) = (uint32_t)r1;
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    r6 = 0x14247A9Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 244)) = (uint32_t)r10;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    lr_ = 0x14247AA0u;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r8 = 0x14247A94u;
    r1 = r1 * r1;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x0149u;
    r1 = sh_asr(r1, 8u) - r5;
    r1 = r4 * r1;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + 0x00000800u;
    r1 = r5 + sh_asr(r1, 12u);
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)lr_));
    r1 = r1 * r1;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = sh_asr(r1, 8u) - r6;
    r1 = r4 * r1;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + 0x00000800u;
    r6 = r6 + sh_asr(r1, 12u);
    r1 = 0x14247AA4u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)lr_)) = (uint32_t)r6;
    lr_ = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r9 = r9 * r9;
    r9 = sh_asr(r9, 8u) - lr_;
    r9 = r4 * r9;
    r9 = r9 + 0x00000800u;
    r9 = lr_ + sh_asr(r9, 12u);
    lr_ = 0x14247A98u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)lr_));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r9;
    r1 = *(volatile uint32_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r4) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r5)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r1 = r1 + r6;
    { uint64_t _s = (uint64_t)(r4) + (0x00000040u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000040u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r1 = r1 + r9;
    r4 = (uint32_t)((int32_t)(r4 << 3) >> 10);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r1;
    { int64_t _d = (int64_t)(r12) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (r1)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r5 + r4;
    r12 = 0x14247BA4u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)lr_)) = (uint32_t)r8;
    if ((!fZ && (fN == fV))) goto L083035a6;
L083033f4:
    { int64_t _d = (int64_t)(r11) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000010u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12));
    }
    if (fZ) {
        r1 = 0x000000FAu;
    }
    if (!fZ) {
        r1 = r1 + 0x00000001u;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12));
    { int64_t _d = (int64_t)(r1) - (0x000000FAu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x000000FAu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = 0x00000000u;
    if (!fZ) goto L08303596;
L08303414:
    lr_ = 0x14247AA8u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 248)) = (uint32_t)r7;
    r1 = r7;
    r8 = r7;
L08303420:
    { int64_t _d = (int64_t)(r8) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x0000000Au)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0830351e;
L08303426:
    if (r7 == 0) goto L0830342c;
L08303428:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 248)) = (uint32_t)r1;
L0830342c:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 120));
    r5 = *(volatile uint32_t *)((_frame + 980));
    r1 = r1 * r10;
    r10 = r1 + 0x00000001u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 248));
    r1 = r1 + sh_asr(r10, 2u);
    r1 = r1 + 0x00000800u;
    r1 = sh_asr(r1, 0x0000000Cu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 248)) = (uint32_t)r1;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    { int64_t _d = (int64_t)(r0) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r1)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = 0x0C4Au;
    r1 = r0 * r1;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 + r2;
    r6 = r6 + r2;
    r5 = (uint32_t)(r5 == 0 ? 0 : ((int32_t)r1 == (-2147483647 - 1) && (int32_t)r5 == -1) ? (-2147483647 - 1) : (int32_t)r1 / (int32_t)r5);
    r2 = r2 + r9;
    r6 = (uint32_t)(r6 == 0 ? 0 : ((int32_t)r1 == (-2147483647 - 1) && (int32_t)r6 == -1) ? (-2147483647 - 1) : (int32_t)r1 / (int32_t)r6);
    r9 = (uint32_t)(r2 == 0 ? 0 : ((int32_t)r1 == (-2147483647 - 1) && (int32_t)r2 == -1) ? (-2147483647 - 1) : (int32_t)r1 / (int32_t)r2);
    r1 = 0x14247AA8u;
    lr_ = 0x00000000u;
L0830346c:
    { int64_t _d = (int64_t)(lr_) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (0x0000000Au)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08303556;
L08303472:
    r2 = 0x000000F9u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12)) = (uint32_t)r2;
L08303478:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r4 = 0x00000000u - r4;
    }
    r2 = 0x0BB8u;
    { int64_t _d = (int64_t)(r4) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r2)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L083034a2;
L08303486:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12));
    { int64_t _d = (int64_t)(r2) - (0x000000F9u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000F9u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083034a2;
L0830348e:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x14247AA8u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12)) = (uint32_t)r2;
    r4 = r2;
L08303498:
    { int64_t _d = (int64_t)(r2) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Au)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0830359a;
L0830349c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 120));
L0830349e:
    r2 = sh_asr(r2, 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 120)) = (uint32_t)r2;
L083034a2:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L083034a8:
    { int64_t _d = (int64_t)(r1) - (0x0000001Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000001Au)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000FA0u;
    r12 = 0x00000032u;
    if (!fZ) goto L083034ba;
L083034b4:
    r2 = 0xC350u;
    goto L08303332;
L083034ba:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08303332;
L083034c0:
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083034ca;
L083034c4:
    r2 = 0x3A98u;
    goto L08303332;
L083034ca:
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083034d2;
L083034ce:
    { int64_t _d = (int64_t)(r1) - (0x00000017u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000017u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083034d8;
L083034d2:
    r12 = 0x00000001u;
    goto L08303332;
L083034d8:
    { int64_t _d = (int64_t)(r1) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000004u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08303332;
L083034de:
    { int64_t _d = (int64_t)(r1) - (0x00000019u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000019u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08303332;
L083034e4:
    { int64_t _d = (int64_t)(r1) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000008u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083034f2;
L083034e8:
    r2 = 0x000003E8u;
    r12 = 0x0000012Cu;
    goto L08303332;
L083034f2:
    { int64_t _d = (int64_t)(r1) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000009u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08303504;
L083034f6:
    { int64_t _d = (int64_t)(r1) - (0x00000012u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000012u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x0000012Cu;
    }
    if (fZ) {
        r12 = 0x00000064u;
    }
    goto L08303332;
L08303504:
    r2 = 0x0000012Cu;
    r12 = 0x00000064u;
    goto L08303332;
L0830350e:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 += -4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 44));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 48)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 84));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 88)) = (uint32_t)r1;
    goto L08303342;
L0830351e:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)lr_));
    lr_ += 4;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)lr_ + 120));
    r7 = r5 * r7;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r1 = r1 + sh_asr(r7, 2u);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)lr_ + 36));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)lr_ + 160));
    r7 = r5 * r7;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r7 = r1 + sh_asr(r7, 2u);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)lr_ + 76));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)lr_ + 200));
    r1 = r5 * r1;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = r7 + sh_asr(r1, 2u);
    r8 = r8 + 0x00000001u;
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08303420;
L08303556:
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 4;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 120));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 36));
    r7 = r5 * r7;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r7 + 0x00002000u;
    r7 = r8 + sh_asr(r7, 14u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -4)) = (uint32_t)r7;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 160));
    r7 = r6 * r7;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r7 + 0x00002000u;
    r7 = r2 + sh_asr(r7, 14u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 36)) = (uint32_t)r7;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 200));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 76));
    r7 = r7 * r9;
    r7 = r7 + 0x00002000u;
    r7 = r2 + sh_asr(r7, 14u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 76)) = (uint32_t)r7;
    lr_ = lr_ + 0x00000001u;
    goto L0830346c;
L08303596:
    r0 = r7;
    goto L08303478;
L0830359a:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r4;
    r1 += 4;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 36)) = (uint32_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 76)) = (uint32_t)r4;
    goto L08303498;
L083035a6:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 120));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12)) = (uint32_t)r7;
    r1 = r2 * r10;
    r1 = r1 + 0x00002000u;
    r1 = sh_asr(r1, 0x0000000Eu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 248)) = (uint32_t)r1;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r4 = r7;
    { int64_t _d = (int64_t)(r0) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r1)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = r3;
L083035c2:
    { int64_t _d = (int64_t)(r7) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x0000000Au)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0830349e;
L083035c8:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r4;
    r1 += 4;
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 36)) = (uint32_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 76)) = (uint32_t)r4;
    goto L083035c2;
    return r0;
}
