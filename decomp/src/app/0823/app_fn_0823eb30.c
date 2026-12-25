/*
 * app_fn_0823eb30 -- S865 stock function at 0x0823EB30.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 6 global fields); 122 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 7/7 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0823eb30__0823eb30.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e479c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823dd64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823dff0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823eb0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823fac8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823eb30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0823eb30;
L0823eb30:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x1423A026u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r0 = ext_0823fac8(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x0609F882u;
    r0 = ext_081e479c(r0, r1, r2, r3);
    r3 = 0x0428FD28u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r5 = r4;
    if (r3 != 0) goto L0823eb9e;
L0823eb50:
    r6 = 0x14239FE8u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    if (r0 == 0) goto L0823eb96;
L0823eb56:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r1 = 0x000003E8u;
    r2 = r1 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r1 ? (r2 / r1) : 0;
    r1 = 0x00000009u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309850(r0, r1, r2, r3);
    if (r0 != 0) goto L0823eb96;
L0823eb6e:
    r0 = 0x0609F8A0u;
    r0 = ext_081e479c(r0, r1, r2, r3);
    r1 = 0x0609F8CCu;
    r2 = 0x0372u;
    r0 = r1 + 0x00000041u;
    r0 = ext_08267e20(r0, r1, r2, r3);
    r4 = ~0x00000002u;
L0823eb86:
    r1 = 0x0609F90Fu;
    r0 = 0x08338F0Cu;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0823eb96:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0823dd64(r0, r1, r2, r3);
L0823eb9e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    *(volatile uint8_t *)((_frame + 992)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 993)) = (uint8_t)r3;
    r3 = 0x142077A4u;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    *(volatile uint8_t *)((_frame + 989)) = (uint8_t)r3;
    r0 = ext_0823dff0(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_0823eb0c(r0, r1, r2, r3);
    goto L0823eb86;
    return r0;
}
