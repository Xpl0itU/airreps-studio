/*
 * app_fn_082c3198 -- S865 stock function at 0x082C3198.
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
 * instruction stream (46 pointer-arg accesses, 15 arg fields, 0 global fields); 56 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 37/37 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082c3198__082c3198.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082c3124(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t fn_082c3198(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082c3198;
L082c3198:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r3;
    r6 = r1;
    r7 = r2;
    r1 = r0;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000014u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = r4;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r8 = 0x0832FFBEu;
    r9 = 0x083300BEu;
    r10 = 0x00000001u;
L082c31c4:
    r11 = r10 << (0x00000001u & 0xFFu);
    r11 = r11 & 0xFFu;
    r2 = r11 + 0xFFFFFFFFu;
    { int64_t _d = (int64_t)(r10) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000009u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 & 0xFFu;
    r5 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000004u;
    if (!fZ) goto L082c31f2;
L082c31da:
    r2 = 0x00000011u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000014u;
    r0 = ext_082c3124(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c31e6:
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3 & 0xFFu;
    if (!fZ) goto L082c32ec;
L082c31ec:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082c31f2:
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000014u;
    r0 = ext_082c3124(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c31fc:
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3 & 0xFFu;
    if (!fZ) goto L082c3222;
L082c3202:
    r2 = r11;
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000014u;
    r0 = ext_082c3124(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c320e:
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3 & 0xFFu;
    if (!fZ) goto L082c3268;
L082c3214:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r4 + 0x00000012u;
L082c321a:
    { int64_t _d = (int64_t)(r1) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000004u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c32e2;
L082c321e:
    r2 = r4;
    goto L082c329a;
L082c3222:
    r2 = (r2 & 0x00000003u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    if (fZ) goto L082c322e;
L082c322a:
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c324c;
L082c322e:
    if (r7 == 0) goto L082c323c;
L082c3230:
    { int64_t _d = (int64_t)(r10) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000003u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r3));
    }
    if (fZ) {
        r1 = (r1 ^ r2);
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3)) = (uint8_t)r1;
    }
L082c323c:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    r2 = (r2 ^ r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r2));
L082c3246:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3)) = (uint8_t)r2;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L082c31fc;
L082c324c:
    if (r7 == 0) goto L082c325a;
L082c324e:
    { int64_t _d = (int64_t)(r10) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000003u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r3));
    }
    if (fZ) {
        r1 = r1 + r2;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3)) = (uint8_t)r1;
    }
L082c325a:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    r2 = r2 + r1;
    r2 = r2 & 0xFFu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + r2));
    goto L082c3246;
L082c3268:
    r1 = (r2 & 0x00000003u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    if (fZ) goto L082c3274;
L082c3270:
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c327e;
L082c3274:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    r2 = r2 + r1;
L082c3278:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3)) = (uint8_t)r2;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L082c320e;
L082c327e:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    r2 = (r2 ^ r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c3278;
L082c3284:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + -2));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + -1));
    r3 = r3 + r0;
    r3 = r3 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + -1)) = (uint8_t)r3;
    r3 = r3 + r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + -2)) = (uint8_t)r3;
L082c329a:
    { uint64_t _s = (uint64_t)(r2) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r5)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c3284;
L082c32a0:
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c32dc;
L082c32a4:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 15));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 15)) = (uint8_t)r2;
L082c32dc:
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = r1 & 0xFFu;
    goto L082c321a;
L082c32e2:
    r10 = r10 + 0x00000001u;
    r10 = r10 & 0xFFu;
    goto L082c31c4;
L082c32ec:
    r2 = (r2 & 0x00000003u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    if (fZ) goto L082c32f8;
L082c32f4:
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c3302;
L082c32f8:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    r1 = (r1 ^ r2);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c32fc:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3)) = (uint8_t)r1;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L082c31e6;
L082c3302:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    r1 = r1 + r2;
    goto L082c32fc;
    return r0;
}
