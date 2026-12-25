/*
 * app_fn_082985b0 -- S865 stock function at 0x082985B0.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 9 global fields); 124 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 7/7 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082985b0__082985b0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd122(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd144(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd168(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd2c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08298124(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08298e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08298e34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08298e64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08298f28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b4e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cfa90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ddc10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e6044(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082985b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082985b0;
L082985b0:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08298124(r0, r1, r2, r3);
    r0 = ext_081fd2c0(r0, r1, r2, r3);
    if (r0 != 0) goto L082985c4;
L082985be:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309d90(r0, r1, r2, r3);
L082985c4:
    r5 = 0x14241A40u;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    if (r4 == 0) goto L082985e8;
L082985ca:
    r0 = ext_081fd144(r0, r1, r2, r3);
    r3 = 0x04024B70u;
    r2 = 0xB0010000u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 476)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1802));
    r3 &= ~0x0000000Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1802)) = (uint8_t)r3;
L082985e4:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082985e8:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08298f28(r0, r1, r2, r3);
    r3 = 0x142088D8u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08298f28(r0, r1, r2, r3);
    r3 = 0x142088E8u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    r0 = ext_08298e64(r0, r1, r2, r3);
    r0 = ext_082cfa90(r0, r1, r2, r3);
    r0 = ext_082e6044(r0, r1, r2, r3);
    r3 = 0xB0010000u;
    r2 = 0x0000003Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 266)) = (uint8_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 2176)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 764)) = (uint32_t)r4;
    r4 = 0x14241A70u;
    r0 = ext_082ddc10(r0, r1, r2, r3);
    r0 = ext_08298e34(r0, r1, r2, r3);
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 56)) = (uint8_t)r3;
    r0 = 0x14241AB4u;
    r0 = ext_08298e20(r0, r1, r2, r3);
    r0 = 0x14241AC0u;
    r0 = ext_08298e20(r0, r1, r2, r3);
    r0 = 0x14241ACCu;
    r0 = ext_08298e20(r0, r1, r2, r3);
    r0 = ext_0829b4e0(r0, r1, r2, r3);
    r3 = 0x04290364u;
    r2 = 0x03010000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r0 = ext_081fd168(r0, r1, r2, r3);
    r0 = r0 & 0xFFu;
    r3 = 0x142088D4u;
    r1 = 0x0832E908u;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r0;
    r2 = 0x00000200u;
    r0 = 0x082CFAADu;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r4;
    r0 = ext_081fd122(r0, r1, r2, r3);
    r0 = ext_081fd144(r0, r1, r2, r3);
    r3 = 0x14245EE4u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r6;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082985e4;
L08298672:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
