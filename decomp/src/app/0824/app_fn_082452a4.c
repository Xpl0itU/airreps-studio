/*
 * app_fn_082452a4 -- S865 stock function at 0x082452A4.
 *
 * C conversion (Task GU, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task GU run, 2026-12-25): this
 * record entered Task GU in the coverage-partial successor
 * pool (a diagnosed stay of an earlier tranche).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (16 pointer-arg accesses, 4 arg fields, 5 global fields); 47 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 8/8 (full).
 * Joint steering drew 3 case(s) under the extended search (depth 12, budget 48).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082452a4__082452a4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082445b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08244df8(uint32_t, uint32_t, uint32_t, uint32_t);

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

static inline __attribute__((always_inline)) float _f32(uint32_t b)
{   float f; __builtin_memcpy(&f, &b, 4); return f; }
static inline __attribute__((always_inline)) uint32_t _u32f(float f)
{   uint32_t b; __builtin_memcpy(&b, &f, 4); return b; }
uint32_t fn_082452a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t s13 = 0;
    uint32_t s14 = 0;
    uint32_t s15 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082452a4;
L082452a4:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x1423A680u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 1006)) = (uint8_t)r3;
    *(volatile uint8_t *)((_frame + 1007)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 25));
    r4 = r0;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08245356;
L082452ba:
    r0 = ext_082445b8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824535c;
L082452c4:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r3 = sh_lsr(r2, 0x00000008u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r3 + sh_lsl(r3, 2u);
    r2 = r2 & 0xFFu;
    r3 = r3 + sh_lsl(r3, 2u);
    r3 = r2 + sh_lsl(r3, 1u);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 560));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 164)) = (uint16_t)r3;
    r3 = sh_lsr(r2, 0x00000008u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r3 + sh_lsl(r3, 2u);
    r2 = r2 & 0xFFu;
    r3 = r3 + sh_lsl(r3, 2u);
    r3 = r2 + sh_lsl(r3, 1u);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 956));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 560)) = (uint16_t)r3;
    r3 = sh_lsr(r2, 0x00000008u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r3 + sh_lsl(r3, 2u);
    r3 = r3 + sh_lsl(r3, 2u);
    r2 = r2 & 0xFFu;
    r3 = r2 + sh_lsl(r3, 1u);
L08245308:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 956)) = (uint16_t)r3;
L0824530c:
    r6 = 0x1423A576u;
    r2 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000007u;
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000006u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08244df8(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)((_frame + 1006));
    r3 = *(volatile uint8_t *)((_frame + 1007));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 162)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 163)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 6)) = (uint8_t)r2;
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000006u;
    r2 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000007u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 7)) = (uint8_t)r3;
    r0 = ext_08244df8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 1007));
    r2 = *(volatile uint8_t *)((_frame + 1006));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 559)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 19)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 558)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 18)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 25)) = (uint8_t)r3;
L08245356:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0824535c:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824530c;
L08245360:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r2 = sh_lsr(r3, 0x00000004u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 & 0x0000000Fu);
    s13 = r2;
    s15 = r3;
    s13 = _u32f((float)(int32_t)s13);
    s15 = _u32f((float)(int32_t)s15);
    s14 = 0x41480000u;
    s15 = _u32f(__builtin_fmaf(_f32(s13), _f32(s14), _f32(s15)));
    s15 = (uint32_t)_f32(s15);
    r3 = s15;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 164)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 560));
    r2 = sh_lsr(r3, 0x00000004u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 & 0x0000000Fu);
    s13 = r2;
    s15 = r3;
    s13 = _u32f((float)(int32_t)s13);
    s15 = _u32f((float)(int32_t)s15);
    s15 = _u32f(__builtin_fmaf(_f32(s13), _f32(s14), _f32(s15)));
    s15 = (uint32_t)_f32(s15);
    r3 = s15;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 560)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 956));
    r2 = sh_lsr(r3, 0x00000004u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 & 0x0000000Fu);
    s15 = r3;
    s13 = r2;
    s15 = _u32f((float)(int32_t)s15);
    s13 = _u32f((float)(int32_t)s13);
    s15 = _u32f(__builtin_fmaf(_f32(s13), _f32(s14), _f32(s15)));
    s15 = (uint32_t)_f32(s15);
    r3 = s15;
    goto L08245308;
    return r0;
}
