/*
 * app_fn_082f3990 -- S865 stock function at 0x082F3990.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 1/1 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082f3990__082f3990.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082f3108(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082f3990(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082f3990;
L082f3990:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r4 = r1;
    r7 = r2;
    r6 = r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 904);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082f3108(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000018u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082f3108(r0, r1, r2, r3);
    r0 = r5 + 0x00000008u;
    r1 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000030u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082f3108(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r3 = sh_asr(r3, r6);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r3 = (uint32_t)((int32_t)r8 >> (r6 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r3;
    r3 = (uint32_t)((int32_t)r12 >> (r6 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint32_t)r3;
    r0 = sh_asr(r0, r6);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint32_t)r0;
    r1 = sh_asr(r1, r6);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint32_t)r1;
    r2 = sh_asr(r2, r6);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r8 = (uint32_t)((int32_t)r3 >> (r6 & 0xFFu));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    r1 = (uint32_t)((int32_t)r0 >> (r6 & 0xFFu));
    r2 = *(volatile uint32_t *)((_frame + 912));
    r12 = (uint32_t)((int32_t)r2 >> (r7 & 0xFFu));
    r1 = r1 + r12;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r0 = (uint32_t)((int32_t)r3 >> (r6 & 0xFFu));
    r2 = *(volatile uint32_t *)((_frame + 920));
    r12 = (uint32_t)((int32_t)r2 >> (r7 & 0xFFu));
    r0 = r0 + r12;
    r3 = *(volatile uint32_t *)((_frame + 904));
    r2 = (uint32_t)((int32_t)r3 >> (r7 & 0xFFu));
    r2 = r2 + r8;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint32_t)r0;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68));
    r8 = (uint32_t)((int32_t)r1 >> (r6 & 0xFFu));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    r1 = (uint32_t)((int32_t)r0 >> (r6 & 0xFFu));
    r3 = *(volatile uint32_t *)((_frame + 916));
    r12 = (uint32_t)((int32_t)r3 >> (r7 & 0xFFu));
    r1 = r1 + r12;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    r0 = (uint32_t)((int32_t)r2 >> (r6 & 0xFFu));
    r3 = *(volatile uint32_t *)((_frame + 908));
    r2 = (uint32_t)((int32_t)r3 >> (r7 & 0xFFu));
    r0 = r0 + r2;
    r3 = *(volatile uint32_t *)((_frame + 924));
    r2 = (uint32_t)((int32_t)r3 >> (r7 & 0xFFu));
    r2 = r2 + r8;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 36)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 40)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 44)) = (uint32_t)r0;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r8 = (uint32_t)((int32_t)r1 >> (r6 & 0xFFu));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r1 = (uint32_t)((int32_t)r0 >> (r6 & 0xFFu));
    r3 = *(volatile uint32_t *)((_frame + 936));
    r12 = (uint32_t)((int32_t)r3 >> (r7 & 0xFFu));
    r1 = r1 + r12;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r0 = (uint32_t)((int32_t)r2 >> (r6 & 0xFFu));
    r3 = *(volatile uint32_t *)((_frame + 944));
    r2 = (uint32_t)((int32_t)r3 >> (r7 & 0xFFu));
    r0 = r0 + r2;
    r3 = *(volatile uint32_t *)((_frame + 928));
    r2 = (uint32_t)((int32_t)r3 >> (r7 & 0xFFu));
    r2 = r2 + r8;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56)) = (uint32_t)r0;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r8 = (uint32_t)((int32_t)r1 >> (r6 & 0xFFu));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r1 = (uint32_t)((int32_t)r0 >> (r6 & 0xFFu));
    r3 = *(volatile uint32_t *)((_frame + 940));
    r12 = (uint32_t)((int32_t)r3 >> (r7 & 0xFFu));
    r1 = r1 + r12;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r6 = (uint32_t)((int32_t)r2 >> (r6 & 0xFFu));
    r0 = *(volatile uint32_t *)((_frame + 932));
    r3 = (uint32_t)((int32_t)r0 >> (r7 & 0xFFu));
    r6 = r6 + r3;
    r2 = *(volatile uint32_t *)((_frame + 948));
    r7 = (uint32_t)((int32_t)r2 >> (r7 & 0xFFu));
    r0 = r8 + r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 60)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 64)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 68)) = (uint32_t)r6;
    r5 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r5;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r1;
    r6 = *(volatile uint32_t *)((_frame + 960));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r1;
    r3 = *(volatile uint32_t *)((_frame + 968));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r1;
    r7 = *(volatile uint32_t *)((_frame + 964));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint32_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint32_t)r1;
    r0 = *(volatile uint32_t *)((_frame + 956));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint32_t)r1;
    r5 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r5;
    r1 = *(volatile uint32_t *)((_frame + 980));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52)) = (uint32_t)r1;
    r6 = *(volatile uint32_t *)((_frame + 984));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56)) = (uint32_t)r6;
    r3 = *(volatile uint32_t *)((_frame + 988));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 60)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)((_frame + 992));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint32_t)r2;
    r7 = *(volatile uint32_t *)((_frame + 996));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68)) = (uint32_t)r7;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
