/*
 * app_fn_08281dac -- S865 stock function at 0x08281DAC.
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
 * instruction stream (4 pointer-arg accesses, 2 arg fields, 0 global fields); 82 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 9/9 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08281dac__08281dac.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281c58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281c98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ccc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296f04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296f08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08297ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08281dac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08281dac;
L08281dac:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    *(volatile uint32_t *)((_frame + 984)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r6;
    *(volatile uint32_t *)((_frame + 992)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r6;
    r4 = r1;
    r0 = ext_082832d0(r0, r1, r2, r3);
    if (r5 == 0) goto L08281dc6;
L08281dc4:
    if (r4 != 0) goto L08281dd2;
L08281dc6:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r5 = 0x03FFFFF1u;
L08281dcc:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08281dd2:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 22));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = ext_08296f04(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
    r7 = r0;
    if (r0 == 0) goto L08281e08;
L08281de0:
    r1 = r4;
    r0 = r3;
    r0 = ext_08296f08(r0, r1, r2, r3);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint32_t *)((_frame + 980));
    r1 = 0x06029B15u;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 968)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r6;
    r5 = r0;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0830F7FAu;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08281dcc;
L08281e08:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = ext_08297ea4(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000018u;
    r0 = ext_08281c58(r0, r1, r2, r3);
    r0 = r7;
    r0 = ext_08297ea4(r0, r1, r2, r3);
    r0 = r5;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000020u;
    r0 = ext_08281c98(r0, r1, r2, r3);
    r2 = *(volatile uint16_t *)((_frame + 996));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 992));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)((_frame + 988));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 984));
    r3 = *(volatile uint32_t *)((_frame + 980));
    r1 = 0x06029B15u;
    r0 = 0x0830F7FAu;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 984));
    r2 = *(volatile uint32_t *)((_frame + 992));
    r1 = *(volatile uint16_t *)((_frame + 996));
    r2 = r2 + r3;
    r3 = *(volatile uint16_t *)((_frame + 988));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    r3 = r3 + r1;
    r3 = r3 & 0xFFFFu;
    r1 = 0x04E1u;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r2 = (r2 & ~0xF0000000u);
    }
    if ((fC && !fZ)) {
        r3 = r3 - 0x000004E2u;
    }
    if ((fC && !fZ)) {
        r2 = (r2 & ~0x00000003u);
    }
    if ((!fC || fZ)) {
        *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r3;
    }
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r3;
    }
    if ((fC && !fZ)) {
        *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    }
    r5 = *(volatile uint32_t *)((_frame + 984));
    r3 = *(volatile uint16_t *)((_frame + 988));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r5;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint16_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000020u;
    r0 = r4;
    r0 = ext_08281ccc(r0, r1, r2, r3);
    if (r0 == 0) goto L08281e90;
L08281e8c:
    { int64_t _d = (int64_t)(r5) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000004u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r5;
L08281e90:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08281dcc;
    return r0;
}
