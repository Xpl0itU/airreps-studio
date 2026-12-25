/*
 * app_fn_082cb394 -- S865 stock function at 0x082CB394.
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
 * instruction stream (6 pointer-arg accesses, 2 arg fields, 4 global fields); 87 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 15/15 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082cb394__082cb394.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b870(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d287c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082cb394(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082cb394;
L082cb394:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x14242DCCu;
    r8 = 0x060C9820u;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r5 = r0;
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082cb3a4:
    r1 = r8;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r1 = r5;
    r0 = ext_082d2d38(r0, r1, r2, r3);
    if (r0 != 0) goto L082cb3c2;
L082cb3ba:
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082cb3bc:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082cb3c2:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082cb402;
L082cb3c8:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082cb416;
L082cb3cc:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082cb44e;
L082cb3d0:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 | 0x0000006Eu);
    r0 = r6 + 0x00000334u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082cb3bc;
L082cb3e6:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r4 = r4 + r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 170)) = (uint16_t)r3;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5d8(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r7;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint16_t)r0;
    goto L082cb3a4;
L082cb402:
    r0 = r5;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r1 = r0;
    r0 = r6;
    r0 = ext_0829b870(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    goto L082cb3a4;
L082cb416:
    r1 = 0x00000038u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd14(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082cb3ba;
L082cb424:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 680));
    if (r2 == 0) goto L082cb43e;
L082cb42a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r5 = r5 + r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 170));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint16_t)r3;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    goto L082cb3bc;
L082cb43e:
    r0 = r2;
    r1 = 0x060C9856u;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082cb3bc;
L082cb44e:
    r1 = 0x0833050Eu;
    r0 = 0x0832E881u;
    r2 = 0x00000126u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082cb3bc;
    return r0;
}
