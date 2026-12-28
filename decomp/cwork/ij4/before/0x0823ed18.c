/*
 * app_fn_0823ed18 -- S865 stock function at 0x0823ED18.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 4 global fields); 114 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 10/10 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0823ed18__0823ed18.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0f8c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e479c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823dd64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823dff0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823ebe4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823ecc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823ed18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0823ed18;
L0823ed18:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = 0x14239FE8u;
    r6 = r0;
    r0 = 0x0609FA16u;
    r0 = ext_081e479c(r0, r1, r2, r3);
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    if (r0 == 0) goto L0823ed82;
L0823ed34:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r4;
    r3 = r4;
    r2 = r4;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309850(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823ed82;
L0823ed46:
    r3 = 0x0428FD28u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r0;
    r3 = 0x142077A4u;
    *(volatile uint8_t *)((_frame + 985)) = (uint8_t)r4;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint8_t *)((_frame + 981)) = (uint8_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Cu;
    r0 = ext_0823dff0(r0, r1, r2, r3);
    r1 = r4;
    r5 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = ext_0823dd64(r0, r1, r2, r3);
    r0 = ext_0823ebe4(r0, r1, r2, r3);
L0823ed6a:
    if (r6 != 0) goto L0823ed8e;
L0823ed6c:
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0823ed6e:
    r0 = ext_081d0f8c(r0, r1, r2, r3);
    r1 = 0x0609FA78u;
    r0 = 0x08338F0Cu;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0823ed82:
    r0 = 0x0609FA29u;
    r0 = ext_081e479c(r0, r1, r2, r3);
    r5 = ~0x00000002u;
    goto L0823ed6a;
L0823ed8e:
    r3 = 0x1423A026u;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 13));
    r0 = ext_0823ecc4(r0, r1, r2, r3);
    r4 = r0;
    r1 = r0;
    r0 = 0x0609FA4Du;
    r0 = ext_081e479c(r0, r1, r2, r3);
    if (r4 == 0) goto L0823eda8;
L0823eda4:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0823ed6e;
L0823eda8:
    r0 = r4;
    goto L0823ed6e;
    return r0;
}
