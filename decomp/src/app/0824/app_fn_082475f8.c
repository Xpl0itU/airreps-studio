/*
 * app_fn_082475F8 -- S865 stock function at 0x082475F8.
 *
 * C conversion (Task FZ, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task FZ run, 2026-12-22): this record was a
 * coverage-partial PASS in its origin tranche (Task FX, formed-input at stratum scale):
 * formed cases compared identical but the one-change-at-
 * a-time steering sweep could not draw the remaining
 * blocks. Task FZ widened the steering vocabulary to
 * JOINT values (tools/ft_formed.py): the predicates of
 * the branches gating each uncovered block were read off
 * the function's own compare instructions and solved
 * jointly over the derived structure's scalar fields,
 * globals, nested fields and scalar arguments, with
 * callee-return variation through the runner's call
 * model where an arm sits behind a call's return value.
 * Joint steering drew 2 case(s) (2 passed) with assignments over glob0x142077fa, gnull0x1423ada8; every joint case's target block and solved assignments are recorded in the raw chain output (adjudication-fz-raw-*). 113 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 6/6 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_082475f8__082475f8.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ce8a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082473e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309280(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082475f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082475f8;
L082475f8:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x1423ADA8u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    if (r3 == 0) goto L0824763e;
L08247600:
    r4 = 0x142077E8u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    if (r2 != 0) goto L0824762e;
L08247606:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081ce8a0(r0, r1, r2, r3);
    r0 = ext_082473e0(r0, r1, r2, r3);
    r0 = 0x0000000Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309280(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = 0x14207828u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 28));
    r5 = 0x00000007u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r5;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 21)) = (uint8_t)r5;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0824762a:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0824762e:
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r2;
    r1 = 0x060A23E3u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000065u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824762a;
L0824763e:
    r0 = 0x00000064u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824762a;
    return r0;
}
