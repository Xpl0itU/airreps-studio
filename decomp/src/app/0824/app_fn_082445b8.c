/*
 * app_fn_082445b8 -- S865 stock function at 0x082445B8.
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
 * instruction stream (19 pointer-arg accesses, 2 arg fields, 0 global fields); 43 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 10/10 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082445b8__082445b8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824701c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082445b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082445b8;
L082445b8:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082446e4;
L082445c4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1));
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r5 = 0x00000009u;
    }
    if (fZ) {
        r5 = 0x0000000Au;
    }
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824469c;
L082445d4:
    r2 = 0x00000011u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r0 = r5;
    r0 = ext_0824701c(r0, r1, r2, r3);
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x0000000Bu;
    { uint64_t _s = (uint64_t)(r5) + (0x00000007u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000007u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0824701c(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x0000000Fu;
    r0 = r5 + 0x0000000Bu;
    r0 = ext_0824701c(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if (fZ) goto L08244698;
L08244606:
    r3 = *(volatile uint8_t *)((_frame + 988));
    r2 = *(volatile uint8_t *)((_frame + 989));
    r1 = (r3 & 0x00000003u);
    r2 = (r2 | sh_lsl(r1, 8u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 164)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)((_frame + 990));
    r1 = (r3 >> 2) & 0x00000003u;
    r2 = (r2 | sh_lsl(r1, 8u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 560)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)((_frame + 991));
    r3 = (r3 >> 4) & 0x00000003u;
    r3 = (r2 | sh_lsl(r3, 8u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 956)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 992));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 166)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 993));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 562)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 994));
    r2 = *(volatile uint8_t *)((_frame + 995));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 958)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 996));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 18)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)((_frame + 997));
    r3 = *(volatile uint8_t *)((_frame + 998));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)((_frame + 999));
    r3 = *(volatile uint8_t *)((_frame + 1000));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)((_frame + 1001));
    r3 = *(volatile uint8_t *)((_frame + 1002));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 26)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)((_frame + 1003));
    r3 = *(volatile uint8_t *)((_frame + 1004));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint16_t)r3;
L08244698:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0824469c:
    if (r3 != 0) goto L082446ea;
L0824469e:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r0 = r5;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r3;
    r0 = ext_0824701c(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if (fZ) goto L08244698;
L082446b2:
    r3 = *(volatile uint8_t *)((_frame + 988));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 164)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 989));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 560)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 990));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 956)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 991));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 166)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 992));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 562)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 993));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 958)) = (uint16_t)r3;
    goto L08244698;
L082446e4:
    r0 = 0xFFFFFFFFu;
    goto L08244698;
L082446ea:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08244698;
    return r0;
}
