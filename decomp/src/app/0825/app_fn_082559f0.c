/*
 * app_fn_082559f0 -- S865 stock function at 0x082559F0.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 0 global fields); 104 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 6/6 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082559f0__082559f0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ece64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ece72(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ee06a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4288(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4784(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824079c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08240854(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082559f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082559f0;
L082559f0:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r1;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r1;
    r6 = r0;
    r1 = 0x060B0F3Fu;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000001Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08240854(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 992)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 984)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r4;
    r3 = r4;
    r2 = 0x0000001Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0824079c(r0, r1, r2, r3);
    if (r5 == 0) goto L08255a8a;
L08255a26:
    r0 = ext_081f4784(r0, r1, r2, r3);
    r1 = 0x060B0FBBu;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0xFFFFu;
    { int64_t _d = (int64_t)(r5) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r0)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000007u;
    }
    if (fZ) {
        r0 = 0x00000006u;
    }
    r0 = ext_081ece64(r0, r1, r2, r3);
    r0 = ext_081ece72(r0, r1, r2, r3);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
    r7 = r0;
    r1 = 0x2C82u;
    r0 = 0x0000005Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081f4214(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L08255a90;
L08255a60:
    { int64_t _d = (int64_t)(r6) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r4)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r6 = 0x00000001u;
    }
    r2 = r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1)) = (uint8_t)r4;
    r1 = r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r6;
    r0 = ext_081ee06a(r0, r1, r2, r3);
    r1 = 0x060B100Fu;
    r4 = r0;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r4 == 0) goto L08255a8a;
L08255a84:
    r0 = r5;
    r0 = ext_081f4288(r0, r1, r2, r3);
L08255a8a:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08255a90:
    r2 = r0;
    r1 = 0x060B1058u;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08255a8a;
    return r0;
}
