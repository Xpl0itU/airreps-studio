/*
 * app_fn_08226cd8 -- S865 stock function at 0x08226CD8.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 4/4 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08226cd8__08226cd8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08225e0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08225e3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08225e48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822644c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08226cd8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08226cd8;
L08226cd8:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = 0x14235210u;
    r8 = (uint32_t)(uintptr_t)(_frame + 768) + 0x00000018u;
    r4 = r0;
    r6 = r1;
    r2 = 0x000000C0u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r7)));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4;
    r1 = 0x0608AFD8u;
    r0 = 0x08338908u;
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r6;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x0831146Au;
    r3 = r2 + sh_lsl(r4, 2u);
    r11 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + (r4 << 2)));
    r10 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    *(volatile uint32_t *)((_frame + 788)) = (uint32_t)r3;
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r7)));
    { int64_t _d = (int64_t)(r3) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000013u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L08226d8a;
L08226d24:
    r3 = 0x14235224u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_08225e3c(r0, r1, r2, r3);
    r0 = ext_08225e0c(r0, r1, r2, r3);
    r3 = 0x14235224u;
    r5 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_08225e48(r0, r1, r2, r3);
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r7)));
    r1 = 0x0608B019u;
    r0 = 0x08338908u;
    *(volatile uint32_t *)((_frame + 768)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 768)) + 4) = r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 788));
    *(volatile uint8_t *)((_frame + 798)) = (uint8_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 772)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 772)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r8;
    r1 = r2;
    r0 = r3;
    *(volatile uint8_t *)((_frame + 792)) = (uint8_t)r5;
    *(volatile uint8_t *)((_frame + 793)) = (uint8_t)r4;
    *(volatile uint32_t *)((_frame + 828)) = (uint32_t)r6;
    *(volatile uint8_t *)((_frame + 794)) = (uint8_t)r2;
    *(volatile uint8_t *)((_frame + 795)) = (uint8_t)r11;
    *(volatile uint8_t *)((_frame + 796)) = (uint8_t)r10;
    *(volatile uint8_t *)((_frame + 797)) = (uint8_t)r9;
    r0 = ext_0822644c(r0, r1, r2, r3);
L08226d82:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08226d8a:
    r5 = 0xFFFFFFFFu;
    goto L08226d82;
    return r0;
}
