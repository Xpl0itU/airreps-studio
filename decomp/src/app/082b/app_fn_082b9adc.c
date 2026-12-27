/*
 * app_fn_082B9ADC -- S865 stock function at 0x082B9ADC.
 *
 * C conversion (Task HM, 2026-12-27) -- promoted to
 * C-semantic under the no-assembly rule. Acceptance is
 * behavioural equivalence on the emulator differential
 * runner, NOT byte identity.
 * Proof (ae2_probe VMA runner via the wired ae2run
 * daemon, formed-input cases, fresh Task HM run,
 * 2026-12-27): 21 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 1/1 (full).
 * Mechanism: promoted under the Task HM chain (see RESULTS-HM for the item census this record belongs to).
 * Candidate generated locally by tools/gen_band.py
 * (sim backend); source of record for the proof is
 * cwork/hm-gen/sim/fn_082b9adc__082b9adc.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cf634(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082b9adc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082b9adc;
L082b9adc:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r1;
    r4 = r0;
    r3 = r0;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf634(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 139));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = sh_lsl(r2, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fN) {
        r2 = (r2 >> 1) & 0x00000001u;
    }
    if (fN) {
        r2 = 0x00000000u;
    }
    r2 = r2 + r5;
    r6 = 0x00000025u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r2 + 120)));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r1)) = (uint8_t)r6;
    { uint64_t _s = (uint64_t)(r4) + (r1);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 139));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r1;
    r1 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r2 + 124)));
    { int64_t _d = (int64_t)(r1) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r0)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r6)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r1) + (r6) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r6 = (r6 & ~0x00000001u) | ((r1 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r6;
    r1 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r2 + 122)));
    r12 = r1 - r0;
    { int64_t _d = (int64_t)(0x00000000u) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r12)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = r6 & 0xFFu;
    { uint64_t _s = (uint64_t)(r2) + (r12) + fC;
      _res = (uint32_t)_s; }
    r2 = _res;
    r1 = (r1 & 0x00000001u);
    r1 = (r1 | sh_lsl(r2, 1u));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r1;
    r2 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r5 + 137)));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint8_t)r2;
    r2 = 0x142422A4u;
    r1 = 0x0000000Au;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r2 + 130)));
    r2 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r2 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r2 / (int32_t)r1);
    r2 = r2 + r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r2;
    r0 = r4;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
