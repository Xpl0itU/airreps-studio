/*
 * app_fn_082627b8 -- S865 stock function at 0x082627B8.
 *
 * C conversion (Task GT, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GT run, 2026-12-25): the seeded flat-fill corpora
 * produced no comparable case for this record (the
 * original faults / never returns on flat inputs), or
 * left its coverage partial. Formed-input generation
 * (tools/ft_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 2 global fields); 116 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 10/10 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082627b8__082627b8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e10ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082976ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08297800(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08297ba8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309db0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082627b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082627b8;
L082627b8:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x142404A8u;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08262804;
L082627c2:
    r0 = 0x08314E25u;
    r6 = 0x142404A9u;
    r0 = ext_081e10ac(r0, r1, r2, r3);
    r0 = ext_08309db0(r0, r1, r2, r3);
    r0 = 0x08314F00u;
    r0 = ext_08297800(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_08297ba8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x060BEF73u;
    r4 = r0;
    r2 = r5;
    r0 = 0x0833928Cu;
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r4 == 0) goto L082627fe;
L082627ea:
    r1 = 0x060BEFB6u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082627ee:
    r0 = 0x0833928Cu;
    r0 = ext_08309260(r0, r1, r2, r3);
L082627f4:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L082627fe:
    r1 = 0x060BEFF2u;
    r2 = r4;
    goto L082627ee;
L08262804:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082627f4;
L08262808:
    r0 = ext_082976ac(r0, r1, r2, r3);
    r2 = r0;
    if (r0 == 0) goto L08262816;
L08262810:
    r1 = 0x060BF02Bu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082627ee;
L08262816:
    r1 = 0x060BF065u;
    goto L082627ee;
    return r0;
}
