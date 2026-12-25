/*
 * app_fn_08204ea8 -- S865 stock function at 0x08204EA8.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 2 global fields); 106 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 9/9 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08204ea8__08204ea8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08203f18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08204ea8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08204ea8;
L08204ea8:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x1423206Cu;
    r7 = 0x0830FE9Eu;
    r8 = 0x06064E11u;
    r6 = 0x08338C6Cu;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08204eba:
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08204ec4;
L08204ebe:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08204ec4:
    r0 = r5 + 0x00001840u;
    r3 = 0x000000A1u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 824) + 0x00000008u;
    r1 = (uint32_t)(uintptr_t)(_frame + 824) + 0x0000000Cu;
    r0 = r0 & 0xFFFFu;
    *(volatile uint32_t *)((_frame + 832)) = (uint32_t)r3;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    if (r0 == 0) goto L08204eec;
L08204ed8:
    *(volatile uint32_t *)((_frame + 824)) = (uint32_t)r0;
    r1 = 0x06064D5Cu;
    r3 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
L08204ee6:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000094u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000094u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L08204eba;
L08204eec:
    r2 = 0x0000008Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 824) + 0x0000000Cu;
    r0 = r4;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 824) + 0x0000009Au;
    r0 = r4 + 0x00000090u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r7;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 != 0) goto L08204f1c;
L08204f10:
    r1 = 0x06064DB6u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
L08204f1c:
    r0 = r4;
    r0 = ext_08203f18(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 144));
    *(volatile uint32_t *)((_frame + 824)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5;
    r1 = r8;
    r0 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 976));
    *(volatile uint32_t *)((_frame + 824)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5;
    r1 = 0x06064E5Cu;
    r0 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 140));
    r2 = *(volatile uint16_t *)((_frame + 976));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 140)) = (uint16_t)r3;
    goto L08204ee6;
    return r0;
}
