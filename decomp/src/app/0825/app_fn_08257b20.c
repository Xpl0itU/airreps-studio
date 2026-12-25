/*
 * app_fn_08257b20 -- S865 stock function at 0x08257B20.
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
 * instruction stream (2 pointer-arg accesses, 0 arg fields, 0 global fields); 83 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 8/8 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08257b20__08257b20.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c97c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e03c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e158(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08257594(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08257794(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08257b20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08257b20;
L08257b20:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r8 = r1;
    r6 = r2;
    r1 = r7;
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000000Cu;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r7;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000050u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x000000C8u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 980)) = (uint8_t)r3;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 984)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r3;
    *(volatile uint8_t *)((_frame + 960)) = (uint8_t)r4;
    r0 = ext_08257794(r0, r1, r2, r3);
    r2 = 0x00030D40u;
    r1 = r7;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000009u;
    r0 = ext_0820e03c(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000008u;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 965));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 961));
    r1 = 0x060B3E30u;
    r0 = 0x08338F98u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5;
    *(volatile uint32_t *)((_frame + 969)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 973)) = (uint8_t)r8;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r0 = ext_0820c97c(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L08257bac;
L08257b8c:
    r3 = r0;
    r1 = 0x060B3E80u;
    r0 = 0x08338F98u;
    r2 = r4;
    r0 = ext_0830a300(r0, r1, r2, r3);
    r3 = 0x03FFFFFAu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r7;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08257bd0;
L08257ba0:
    r0 = ext_08257594(r0, r1, r2, r3);
    r0 = 0x00000009u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08257ba6:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08257bac:
    r1 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000009u;
    r0 = ext_0820e158(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L08257bca;
L08257bba:
    r0 = 0x08338F98u;
    r1 = 0x060B3ED2u;
    r3 = r6;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r7;
    goto L08257ba6;
L08257bca:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r5;
    r0 = r5;
    goto L08257ba6;
L08257bd0:
    r0 = r4;
    goto L08257ba6;
    return r0;
}
