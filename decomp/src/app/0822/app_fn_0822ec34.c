/*
 * app_fn_0822ec34 -- S865 stock function at 0x0822EC34.
 *
 * C conversion (Task MU, 2026-12-29) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task MU run, 2026-12-29): this
 * record entered Task MU in the coverage-partial
 * 1-2-uncovered-block tail (a diagnosed stay of
 * Task HM).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix): the
 * input structure was derived from the function's own
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 0 global fields); 111 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 14/14 (full).
 * Joint steering drew 8 case(s) under the extended search (depth 12, budget 48).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0822ec34__0822ec34.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081dab64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dabac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dabf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dac44(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_0822ec34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0822ec34;
L0822ec34:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x0830A71Cu;
    r2 = r0;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r7 = (uint32_t)(uintptr_t)(_frame + 968);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r7 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r7 + 4) = r1;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) + 4);
    r5 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 4) = r1;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16)) + 4);
    r4 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = r1;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 24)) + 4);
    r6 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000018u;
    { int64_t _d = (int64_t)(r2) - (0x00000080u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000080u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 4) = r1;
    if (!fZ) goto L0822ecca;
L0822ec68:
    r3 = 0x0831349Du;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0822ec6e:
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r2 = r5;
    r3 = 0x0831348Du;
    r1 = r7;
    r0 = r4;
    r0 = ext_081dab64(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (fZ) goto L0822ecdc;
L0822ec80:
    r3 = 0x0831348Du;
    r2 = r5;
    r1 = r4;
    r0 = r6;
    r0 = ext_081dabac(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (fZ) goto L0822ecdc;
L0822ec90:
    r2 = *(volatile uint32_t *)((_frame + 972));
    r1 = *(volatile uint32_t *)((_frame + 992));
    r0 = *(volatile uint32_t *)((_frame + 968));
    r0 = ext_083056a8(r0, r1, r2, r3);
    if (r0 != 0) goto L0822ecdc;
L0822ec9c:
    r2 = r5;
    r1 = r7;
    r0 = r4;
    r0 = ext_081dabf4(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (fZ) goto L0822ecdc;
L0822ecaa:
    r2 = r5;
    r1 = r4;
    r0 = r6;
    r0 = ext_081dac44(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (fZ) goto L0822ecdc;
L0822ecb8:
    r2 = *(volatile uint32_t *)((_frame + 972));
    r1 = *(volatile uint32_t *)((_frame + 992));
    r0 = *(volatile uint32_t *)((_frame + 968));
    r0 = ext_083056a8(r0, r1, r2, r3);
    r0 = r0 ? (uint32_t)__builtin_clz(r0) : 32u;
    r0 = sh_lsr(r0, 0x00000005u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    goto L0822ecde;
L0822ecca:
    { int64_t _d = (int64_t)(r2) - (0x000000C0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000C0u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822ecd6;
L0822ecce:
    r3 = 0x083134ADu;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = 0x00000018u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0822ec6e;
L0822ecd6:
    { int64_t _d = (int64_t)(r2) - (0x00000100u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000100u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822ece2;
L0822ecdc:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0822ecde:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0822ece2:
    r3 = 0x083134C5u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = 0x00000020u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0822ec6e;
    return r0;
}
