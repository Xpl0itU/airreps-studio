/*
 * app_fn_0823ff60 -- S865 stock function at 0x0823FF60.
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
 * instruction stream (9 pointer-arg accesses, 3 arg fields, 0 global fields); 45 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 17/17 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0823ff60__0823ff60.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083096d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309b70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309cb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a280(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823ff60(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0823ff60;
L0823ff60:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_08309b70(r0, r1, r2, r3);
    r9 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309cb0(r0, r1, r2, r3);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r5 = r7;
    r8 = r7;
L0823ff7a:
    if (r6 == 0) goto L0823ff86;
L0823ff7c:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 36));
    r0 = r9;
    r0 = ext_083096d0(r0, r1, r2, r3);
    if (r0 != 0) goto L0823ff9e;
L0823ff86:
    if (r5 != 0) goto L0823ffbc;
L0823ff88:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    if (r2 != 0) goto L0823ffd8;
L0823ff8e:
    if (r3 != 0) goto L0823ffdc;
L0823ff90:
    r0 = *(volatile uint32_t *)((_frame + 988));
    r0 = ext_0830a280(r0, r1, r2, r3);
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L0823ff9e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 + 0x00000001u;
    if (fZ) goto L0823ffb8;
L0823ffa8:
    r2 = r6 + 0x00000020u;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r7 = 0x00000001u;
    }
L0823ffb2:
    r8 = r6;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 32));
    goto L0823ff7a;
L0823ffb8:
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0823ffb2;
L0823ffbc:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint32_t)r5;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r6;
    if (r7 == 0) goto L0823ffca;
L0823ffc8:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r4;
L0823ffca:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823ff88;
L0823ffd0:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 32)) = (uint32_t)r3;
    goto L0823ff88;
L0823ffd8:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823ff90;
L0823ffdc:
    r1 = 0x060A0B4Eu;
    r2 = 0x00000055u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1 + 0x00000058u;
    r0 = ext_08267e20(r0, r1, r2, r3);
    goto L0823ff90;
    return r0;
}
