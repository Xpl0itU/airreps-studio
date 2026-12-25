/*
 * app_fn_081f5cec -- S865 stock function at 0x081F5CEC.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 0 global fields); 39 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 13/13 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081f5cec__081f5cec.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ed0f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f7424(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t fn_081f5cec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081f5cec;
L081f5cec:
    *(uint32_t *)(_frame + 984) = r3;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r9 = *(volatile uint8_t *)((_frame + 1040));
    r8 = r0;
    r0 = r9;
    r5 = r1;
    r10 = r2;
    r7 = r3;
    r0 = ext_081f7424(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f5d82;
L081f5d08:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f5d14;
L081f5d0e:
    if (r5 == 0) goto L081f5d16;
L081f5d10:
    r4 = r8;
    goto L081f5d7c;
L081f5d14:
    if (r5 == 0) goto L081f5d86;
L081f5d16:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r11 = r5 + 0x0000000Au;
    r0 = r0 + r11;
    r0 = ext_081ed0f0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L081f5d7c;
L081f5d26:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + r11;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    if (r3 == 0) goto L081f5d3c;
L081f5d34:
    r1 = r11 & 0xFFFFu;
    r0 = r4;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L081f5d3c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r7 = (r7 & 0x0000000Fu);
    { uint64_t _s = (uint64_t)(r4) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r2 = (r7 | sh_lsl(r10, 4u));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3)) = (uint8_t)r2;
    r3 = *(volatile uint16_t *)((_frame + 1024));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 1)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 1028));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 3)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 1032));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 1036));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 5)) = (uint16_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 7)) = (uint8_t)r9;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint16_t)r5;
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f5d7c;
L081f5d72:
    r2 = r5;
    r1 = r8;
    { uint64_t _s = (uint64_t)(r0) + (0x0000000Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000000Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
L081f5d7c:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L081f5d82:
    r4 = r0;
    goto L081f5d7c;
L081f5d86:
    r4 = r5;
    goto L081f5d7c;
    return r0;
}
