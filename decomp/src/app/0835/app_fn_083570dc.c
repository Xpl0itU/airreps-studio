/*
 * app_fn_083570dc -- S865 stock function at 0x083570DC.
 *
 * C conversion (Task GW, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task GW run, 2026-12-25): this
 * record entered Task GW in the M1 re-run pool (a
 * coverage-partial stay of Task GU whose recorded draws
 * and diagnosis implicated per-target call_model
 * ambiguity).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering, the
 * Task GI steering-vocabulary extensions and Task GW's
 * M1 per-callsite call_model enabled): the input
 * structure was derived from the function's own
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 30 global fields); 56 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 18/18 (full).
 * Joint steering drew 3 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance: per-callsite callee-return steering (M1).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_083570dc__083570dc.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834b7b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834baf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083562d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08356558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08356838(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e598(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08361e94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08363ee0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366478(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_083570dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L083570dc;
L083570dc:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x0402445Cu;
    r7 = 0x04026C30u;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r5 = 0x000000F8u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x1A48u;
    r8 = 0x00000648u;
    r8 = (uint32_t)((int32_t)(int16_t)(r5 & 0xFFFFu) * (int32_t)(int16_t)(r6 & 0xFFFFu) + (int32_t)r8);
    r5 = r5 * r6 + r7;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + r3));
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1648));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 86)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1611));
    r1 = sh_lsl(r3, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r8 = r8 + r7;
    if (!fN) goto L0835714c;
L08357110:
    r0 = ext_0834b7b4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0835714c;
L08357118:
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08363ee0(r0, r1, r2, r3);
    r1 = r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1628)) = (uint32_t)r0;
    if (r0 != 0) goto L0835714c;
L08357126:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1648));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1622));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10)) = (uint8_t)r2;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1656));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1648));
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08361e94(r0, r1, r2, r3);
    r0 = r8;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L0835714c:
    r5 = 0x000000F8u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 * r6 + r7;
    r0 = 0x0000001Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0834baf4(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1636));
    { uint64_t _s = (uint64_t)(r0) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0835e598(r0, r1, r2, r3);
    r3 = 0xB0010000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1632));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 388)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1611));
    r2 = sh_lsl(r2, 0x0000001Du);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08357222;
L08357174:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1776));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 12));
    r11 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1814));
    { uint64_t _s = (uint64_t)(r1) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = sh_lsr(r0, 0x00000007u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_08366478(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835720e;
L0835718c:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1814));
    { int64_t _d = (int64_t)(r1) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x000000FFu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835720e;
L08357194:
    r11 = r11 + sh_lsl(r11, 2u);
    r11 = r11 + sh_lsl(r11, 2u);
    r11 = r11 + r9;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 6));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0835720e;
L083571a6:
    r3 = 0x14242C4Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = r1 + sh_lsl(r1, 1u);
    r1 = r3 + sh_lsl(r1, 4u);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 12));
    r0 = (r0 & 0x00000001u);
L083571b8:
    r0 = ext_083562d8(r0, r1, r2, r3);
L083571bc:
    r3 = 0x000000F8u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r3 * r6 + r7;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 1628));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1611));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint32_t)r8;
    _res = (r3 & 0x00000010u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint8_t)r2;
    r3 = 0xB0010000u;
    if (!fZ) goto L08357242;
L083571de:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 428));
    r2 = (r2 | 0x00020000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 428)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 1776));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 796)) = (uint32_t)r2;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint8_t)r3;
    r0 = ext_08356838(r0, r1, r2, r3);
    r3 = 0x04014011u;
L083571fe:
    r2 = 0x14245CF6u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 26));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 26)) = (uint16_t)r3;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0835720e:
    r3 = 0x000000F8u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r6 + r7;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 12));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1776));
    r0 = sh_lsr(r0, 0x00000007u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r1) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L083571b8;
L08357222:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1610));
    if (r2 == 0) goto L08357234;
L08357228:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 744));
    r2 = (r2 | 0x80000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 744)) = (uint32_t)r2;
L08357234:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 736));
    r2 = (r2 & ~0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 736)) = (uint32_t)r2;
    goto L083571bc;
L08357242:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 428));
    r1 = (r1 & ~0x00020000u) | ((r2 << 17) & 0x00020000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 428)) = (uint32_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint8_t)r2;
    r0 = ext_08356558(r0, r1, r2, r3);
    r3 = 0x04013D31u;
    goto L083571fe;
    return r0;
}
