/*
 * app_fn_082a6f4c -- S865 stock function at 0x082A6F4C.
 *
 * C conversion (Task MU-MW, 2026-12-29) -- promoted to
 * C-semantic under the no-assembly rule. Acceptance is
 * behavioural equivalence on the emulator differential
 * runner, NOT byte identity.
 * Proof (ae2run daemon, x86-64-v2 build admitted through
 * gv_admit, 2026-12-29): this record stood coverage-partial
 * with 1 uncovered block(s) after Task MU's sweep
 * (a diagnosed stay of Task GU). Task MU-MW solved the
 * guard condition of each uncovered block with Z3 over
 * the record's modelled path condition (RESULTS-MW
 * Phase 3 adopted route); the solved seeds entered as
 * ordinary ft_formed cases and replayed GREEN through
 * the daemon (run_case), each hitting its target block.
 * The full formed gate was then re-run: 39
 * comparable cases in total (gate cases plus the
 * 1 added seed case(s) — the comparable increase
 * over the Task MU standing is exactly those seed
 * cases), zero failures, block coverage 9/9 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082a6f4c__082a6f4c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082a6f4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082a6f4c;
L082a6f4c:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r0;
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x2005u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L082a6fc0;
L082a6f60:
    r4 = 0x14242404u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 204));
    r2 = sh_lsl(r2, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r3 + r0;
    if (!fN) goto L082a6f76;
L082a6f6e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2044));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082a6fba;
L082a6f76:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 844));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 988));
    r2 = (r2 & 0x00000001u);
    r2 = (r2 | r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a6fba;
L082a6f86:
    { uint64_t _s = (uint64_t)(r7) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x142424F3u;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r1;
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 996));
    r0 = 0x142424C7u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 238)) = (uint8_t)r6;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309de0(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 194)) = (uint8_t)r6;
L082a6fa8:
    r0 = r7;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082a6fb6:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082a6fba:
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    goto L082a6fa8;
L082a6fc0:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082a6fb6;
    return r0;
}
