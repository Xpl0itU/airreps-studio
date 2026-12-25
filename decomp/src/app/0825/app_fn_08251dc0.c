/*
 * app_fn_08251dc0 -- S865 stock function at 0x08251DC0.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 3 global fields); 106 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 5/5 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08251dc0__08251dc0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822b06c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823c74c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823c764(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309920(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309ea0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08251dc0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08251dc0;
L08251dc0:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = 0x08251B71u;
    r0 = ext_0823c74c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08251ddc;
L08251dcc:
    r1 = 0x060AC820u;
    r0 = 0x08339008u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L08251ddc:
    r0 = 0x00000009u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0823c764(r0, r1, r2, r3);
    r3 = 0x1423AFFCu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    r0 = r4;
    r0 = ext_0823c764(r0, r1, r2, r3);
    r3 = 0x1423AFF8u;
    r1 = 0x060AC85Au;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x14207844u;
    r0 = ext_0822b06c(r0, r1, r2, r3);
    r1 = 0x060AC885u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x08251CE9u;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r0 = 0x08317290u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0xEA60u;
    r0 = ext_08309920(r0, r1, r2, r3);
    r3 = 0x1423B004u;
    r5 = r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    if (r0 == 0) goto L08251e3c;
L08251e2a:
    r0 = ext_08309ea0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r4;
    r2 = r0;
    r3 = r4;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08309850(r0, r1, r2, r3);
L08251e3c:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
