/*
 * app_fn_081ecaa0 -- S865 stock function at 0x081ECAA0.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 6 global fields); 136 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 11/11 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081ecaa0__081ecaa0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e10ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e10b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e1104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ed134(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309920(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309ea0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081ecaa0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ecaa0;
L081ecaa0:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14230E18u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    if (r3 != 0) goto L081ecac2;
L081ecaa8:
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000001Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081ed134(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r0;
    if (r0 != 0) goto L081ecac2;
L081ecab4:
    r1 = 0x0602138Cu;
    r2 = 0x0556u;
    r0 = r1 + 0x0000003Au;
    r0 = ext_08267e20(r0, r1, r2, r3);
L081ecac2:
    r5 = 0x14230DD4u;
    r4 = 0x14206F84u;
    r2 = 0x00000040u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x081EC151u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r3;
    r3 = 0x081EC12Fu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ecaf2;
L081ecade:
    r0 = 0x08329B29u;
    r0 = ext_081e10ac(r0, r1, r2, r3);
    r1 = 0x06021401u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r0;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x083393DCu;
    r0 = ext_08309260(r0, r1, r2, r3);
L081ecaf2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    if (r3 != 0) goto L081ecb26;
L081ecaf6:
    r2 = 0x081EBD99u;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r2;
    r0 = 0x0830EEE6u;
    r2 = r3;
    r1 = 0x2710u;
    r0 = ext_08309920(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r0;
    if (r0 != 0) goto L081ecb26;
L081ecb0a:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_081e1104(r0, r1, r2, r3);
    if (r0 == 0) goto L081ecb18;
L081ecb12:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_081e10b0(r0, r1, r2, r3);
L081ecb18:
    r1 = 0x06021447u;
    r2 = 0x000001EAu;
    r0 = r1 + 0x0000003Au;
    r0 = ext_08267e20(r0, r1, r2, r3);
L081ecb26:
    r3 = 0x081EBEA5u;
    r1 = 0x0001D4C0u;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0830EEF7u;
    r0 = ext_08309920(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_08309ea0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309850(r0, r1, r2, r3);
    r3 = 0x081EBBA9u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
