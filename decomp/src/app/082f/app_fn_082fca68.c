/*
 * app_fn_082fca68 -- S865 stock function at 0x082FCA68.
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
 * instruction stream (5 pointer-arg accesses, 3 arg fields, 1 global fields); 47 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 15/15 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082fca68__082fca68.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9428(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e0c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08235900(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f7fec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f9230(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fca50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082fca68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082fca68;
L082fca68:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
    r4 = r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x060987E4u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235900(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x0000003Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fcb1a;
L082fca8a:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fcb1a;
L082fca90:
    r0 = ext_081fdb00(r0, r1, r2, r3);
    r3 = r4 + 0x00000065u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    { int64_t _d = (int64_t)(r3) - (0x00002000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00002000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    if (!fZ) goto L082fcad8;
L082fcaa4:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r5 = 0x142470A4u;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 428));
    if (!fZ) goto L082fcb20;
L082fcab2:
    r2 = (r2 & ~0x00000003u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 428)) = (uint32_t)r2;
    r3 = r6;
L082fcabc:
    r1 = 0x00006000u;
    r0 = 0x0D33u;
    r0 = ext_081d9428(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082fcacc:
    r1 = 0x0000F000u;
    r0 = 0x0D33u;
    r0 = ext_081d9428(r0, r1, r2, r3);
L082fcad8:
    { int64_t _d = (int64_t)(r7) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000040u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fcb1a;
L082fcadc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fcbcc;
L082fcae6:
    r2 = (uint32_t)(uintptr_t)(_frame + 904) + 0x0000000Cu;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x0000005Cu;
    r0 = ext_0820e0c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 916));
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 96));
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 92));
    r1 = 0x060981DAu;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235900(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 916));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = 0x000003E8u;
    r2 = r5;
    r0 = (uint32_t)(r3 == 0 ? 0 : ((int32_t)r0 == (-2147483647 - 1) && (int32_t)r3 == -1) ? (-2147483647 - 1) : (int32_t)r0 / (int32_t)r3);
    r0 = ext_082f9230(r0, r1, r2, r3);
L082fcb1a:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082fcb20:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fcb30;
L082fcb24:
    r2 = (r2 | 0x00000003u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 428)) = (uint32_t)r2;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082fcabc;
L082fcb30:
    r2 = (r2 & ~0x00000003u);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00006000u;
    r0 = 0x0D33u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 428)) = (uint32_t)r2;
    r0 = ext_081d9428(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082fca50(r0, r1, r2, r3);
    r2 = 0x00000054u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 904) + 0x0000000Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 936)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 148));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 152));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 536));
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x00000001u);
    r8 = 0x00000001u;
    r1 = (uint32_t)(uintptr_t)(_frame + 904) + 0x0000000Cu;
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 536)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 916)) = (uint8_t)r8;
    *(volatile uint8_t *)((_frame + 945)) = (uint8_t)r6;
    *(volatile uint16_t *)((_frame + 946)) = (uint16_t)r6;
    *(volatile uint16_t *)((_frame + 948)) = (uint16_t)r6;
    r0 = ext_082f7fec(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 945)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 536));
    r1 = (uint32_t)(uintptr_t)(_frame + 904) + 0x0000000Cu;
    r3 = (r3 & ~0x00000004u);
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 536)) = (uint16_t)r3;
    r0 = ext_082f7fec(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 945)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 536));
    r1 = (uint32_t)(uintptr_t)(_frame + 904) + 0x0000000Cu;
    r3 = (r3 & ~0x00000008u);
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 536)) = (uint16_t)r3;
    r0 = ext_082f7fec(r0, r1, r2, r3);
    r3 = r6;
    r2 = r8;
    goto L082fcacc;
L082fcbcc:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = r5;
    r0 = ext_082f7fec(r0, r1, r2, r3);
    goto L082fcb1a;
    return r0;
}
