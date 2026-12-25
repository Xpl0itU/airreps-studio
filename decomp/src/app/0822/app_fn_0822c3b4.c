/*
 * app_fn_0822c3b4 -- S865 stock function at 0x0822C3B4.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GJ run, 2026-12-23): the seeded flat-fill corpora
 * produced no comparable case for this record (the
 * original faults / never returns on flat inputs), or
 * left its coverage partial. Formed-input generation
 * (tools/ft_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (7 pointer-arg accesses, 5 arg fields, 0 global fields); 65 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 18/18 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0822c3b4__0822c3b4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ddc1e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ddc66(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ddc9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305484(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_0822c3b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0822c3b4;
L0822c3b4:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x0830A6D0u;
    r5 = r0;
    r4 = r2;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 8);
    r3 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000020u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 - 12)) = r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 - 8)) = r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 - 4)) = r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_08305484(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (0x00000047u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000047u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0 & 0xFFu;
    if (fZ) goto L0822c44c;
L0822c3d8:
    { int64_t _d = (int64_t)(r7) - (0x00000053u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000053u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822c480;
L0822c3dc:
    { int64_t _d = (int64_t)(r7) - (0x00000043u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000043u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822c4ac;
L0822c3e0:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r0 = ext_08305484(r0, r1, r2, r3);
    r7 = r0 & 0xFFu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r0 = ext_08305484(r0, r1, r2, r3);
    r2 = r7 ? (uint32_t)__builtin_clz(r7) : 32u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = sh_lsr(r2, 0x00000005u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = (r0 & 0x000000FFu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 980)) = (uint8_t)r6;
    *(volatile uint8_t *)((_frame + 981)) = (uint8_t)r3;
    *(volatile uint8_t *)((_frame + 982)) = (uint8_t)r2;
    if (!fZ) goto L0822c49e;
L0822c408:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 984)) = (uint8_t)r3;
L0822c40e:
    *(volatile uint8_t *)((_frame + 983)) = (uint8_t)r5;
L0822c412:
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Cu;
    r0 = ext_081ddc1e(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822c4ac;
L0822c41c:
    r0 = 0x08311D12u;
    r3 = 0x08311D19u;
    r2 = 0x08311D57u;
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r7 = r0;
    }
    if (fZ) {
        r7 = r3;
    }
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000020u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r5 = 0x00000002u;
    }
    r5 = r3 + sh_lsl(r5, 2u);
    r1 = 0x00000400u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + -12));
    r0 = r4;
    *(volatile uint32_t *)((_frame + 968)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r3;
    r3 = r6;
    r0 = ext_083062e0(r0, r1, r2, r3);
    goto L0822c470;
L0822c44c:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Cu;
    r0 = r6;
    *(volatile uint8_t *)((_frame + 980)) = (uint8_t)r3;
    r0 = ext_081ddc9c(r0, r1, r2, r3);
    if (r0 != 0) goto L0822c4ac;
L0822c45c:
    r3 = *(volatile uint8_t *)((_frame + 980));
    r2 = 0x08311D1Fu;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = r6;
L0822c466:
    r1 = 0x00000400u;
    r0 = r4;
    r0 = ext_083062e0(r0, r1, r2, r3);
L0822c470:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028));
    r3 = (r3 | 0x00000040u);
L0822c478:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0822c480:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r0 = ext_08305484(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r5 = 0x00000001u;
    }
    r1 = r5;
    r0 = r6;
    r0 = ext_081ddc66(r0, r1, r2, r3);
    if (r0 != 0) goto L0822c4ac;
L0822c496:
    r2 = 0x08311D3Bu;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r5;
    r3 = r6;
    goto L0822c466;
L0822c49e:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 984)) = (uint8_t)r3;
    if (fZ) goto L0822c40e;
L0822c4a6:
    *(volatile uint8_t *)((_frame + 983)) = (uint8_t)r3;
    goto L0822c412;
L0822c4ac:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028));
    r3 = (r3 | 0x00000080u);
    goto L0822c478;
    return r0;
}
