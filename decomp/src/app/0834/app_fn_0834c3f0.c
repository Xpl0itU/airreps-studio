/*
 * app_fn_0834c3f0 -- S865 stock function at 0x0834C3F0.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 1 global fields); 39 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 15/15 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0834c3f0__0834c3f0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834c1d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834c2fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e764(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e938(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ea08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ea44(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_0834c3f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0834c3f0;
L0834c3f0:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000010u;
    r4 = r0;
    r5 = r1;
    r0 = 0x142450E0u;
    r1 = 0x142450E8u;
    r0 = ext_0835ea44(r0, r1, r2, r3);
    r1 = 0x14245100u;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000010u;
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000018u;
    r0 = ext_0835ea08(r0, r1, r2, r3);
    r1 = 0x142450F8u;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000018u;
    r0 = ext_0835e938(r0, r1, r2, r3);
    if (r0 != 0) goto L0834c466;
L0834c416:
    r0 = 0x142450F8u;
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000018u;
    r0 = ext_0835e764(r0, r1, r2, r3);
    r2 = 0x04E1u;
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0834c45e;
L0834c426:
    r3 = r0 - 0x000004E2u;
L0834c42a:
    r0 = 0x04E2u;
    r2 = r0 ? (r3 / r0) : 0;
    r1 = sh_lsl(r2, 0x00000002u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r3 - r0 * r2;
    r3 = sh_lsl(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r1) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000004u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r1;
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r3;
    if ((!fC || fZ)) goto L0834c476;
L0834c444:
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000010u;
    r2 = 0x142450E0u;
    r1 = 0x142450E8u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r4;
    r3 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r0 = ext_0834c2fc(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 984));
    if (r0 == 0) goto L0834c482;
L0834c456:
    r0 = r0 ? (uint32_t)__builtin_clz(r0) : 32u;
    r0 = sh_lsr(r0, 0x00000005u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    goto L0834c462;
L0834c45e:
    if (r5 != 0) goto L0834c470;
L0834c460:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0834c462:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0834c466:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0834c460;
L0834c46a:
    r3 = 0x0139u;
    goto L0834c42a;
L0834c470:
    r3 = 0x0271u;
    goto L0834c42a;
L0834c476:
    r0 = r4;
    r0 = ext_0834c1d8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0834c444;
L0834c480:
    goto L0834c460;
L0834c482:
    r1 = 0x04025B98u;
    r2 = 0x100Au;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r2));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r2)) = (uint8_t)r3;
    goto L0834c456;
    return r0;
}
