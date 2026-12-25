/*
 * app_fn_081dd6e8 -- S865 stock function at 0x081DD6E8.
 *
 * C conversion (Task GU, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task GU run, 2026-12-25): this
 * record entered Task GU in the coverage-partial successor
 * pool (a diagnosed stay of an earlier tranche).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (7 pointer-arg accesses, 4 arg fields, 6 global fields); 118 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 18/18 (full).
 * Joint steering drew 5 case(s) under the extended search (depth 12, budget 48).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081dd6e8__081dd6e8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cd35c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cd370(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dd6e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308e80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309fb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a0c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a390(uint32_t, uint32_t, uint32_t, uint32_t);

static inline __attribute__((always_inline)) float _f32(uint32_t b)
{   float f; __builtin_memcpy(&f, &b, 4); return f; }
static inline __attribute__((always_inline)) uint32_t _u32f(float f)
{   uint32_t b; __builtin_memcpy(&b, &f, 4); return b; }
uint32_t fn_081dd6e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t s13 = 0;
    uint32_t s14 = 0;
    uint32_t s15 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L081dd6e8;
L081dd6e8:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (fZ) goto L081dd71e;
L081dd6f4:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dd764;
L081dd6f8:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081dd7fc;
L081dd6fc:
    r3 = r0;
    r2 = 0x081DD6E9u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0xE678u;
    r0 = ext_081cd35c(r0, r1, r2, r3);
    r3 = r0;
    if (r0 == 0) goto L081dd718;
L081dd70e:
    r1 = 0x06010B04u;
    r0 = 0x08339318u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081dd718:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081dd71a:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint8_t)r3;
    goto L081dd7f0;
L081dd71e:
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x0000000Cu;
    r0 = ext_08309fb0(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r5;
    r0 = ext_0830a0c0(r0, r1, r2, r3);
    r1 = r4 + 0x0000000Cu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a0c0(r0, r1, r2, r3);
    r3 = 0x1420A7F8u;
    r0 = *(volatile uint32_t *)((_frame + 996));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 72));
    r3 = 0x1420A85Cu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r0 = ext_0830a390(r0, r1, r2, r3);
    r3 = r4;
    r2 = 0x081DD6E9u;
    r1 = 0x000F4240u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_081cd370(r0, r1, r2, r3);
    r3 = r0;
    if (r0 == 0) goto L081dd760;
L081dd756:
    r1 = 0x06010B54u;
    r0 = 0x08339318u;
    r2 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
L081dd760:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081dd71a;
L081dd764:
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x0000000Cu;
    r0 = ext_08309fb0(r0, r1, r2, r3);
    r1 = r4 + 0x00000008u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a0c0(r0, r1, r2, r3);
    r5 = 0x1420A7F8u;
    r1 = r4 + 0x00000010u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a0c0(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 996));
    r0 = ext_0830a390(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 73));
    if (r3 != 0) goto L081dd7f4;
L081dd78c:
    r3 = 0x1420A85Cu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 72));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081dd7d0;
L081dd798:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) + 4);
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000010u;
    r0 = ext_08308e80(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12)) + 4);
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000014u;
    r0 = ext_08308e80(r0, r1, r2, r3);
    s15 = *(volatile uint32_t *)((_frame + 1004));
    s14 = 0x49742400u;
    s15 = _u32f((float)s15);
    s15 = _u32f(_f32(s15) * _f32(s14));
    s14 = *(volatile uint32_t *)((_frame + 1000));
    s13 = _u32f((float)s14);
    s14 = _u32f(_f32(s15) / _f32(s13));
    s14 = (uint32_t)_f32(s14);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24)) = s14;
L081dd7d0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
L081dd7d2:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 73));
    r0 = 0x08339318u;
    r1 = 0x06010BA4u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint8_t)r3;
    r0 = r4;
    r0 = func_081dd6e8(r0, r1, r2, r3);
L081dd7f0:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081dd7f4:
    r3 = 0x00008000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    goto L081dd7d2;
L081dd7fc:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081dd71a;
    return r0;
}
