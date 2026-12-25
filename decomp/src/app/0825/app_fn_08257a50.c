/*
 * app_fn_08257a50 -- S865 stock function at 0x08257A50.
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
 * instruction stream (5 pointer-arg accesses, 3 arg fields, 0 global fields); 59 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 8/8 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08257a50__08257a50.c.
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
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08257a50(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08257a50;
L08257a50:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r7 = r1;
    r5 = r2;
    r1 = r6;
    r2 = 0x00000019u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r6;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000050u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 948)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = 0x0000001Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    *(volatile uint8_t *)((_frame + 968)) = (uint8_t)r6;
    r0 = ext_08257794(r0, r1, r2, r3);
    r2 = 0x000003E8u;
    r2 = r7 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000029u;
    r0 = ext_0820e03c(r0, r1, r2, r3);
    r1 = r4;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000031u;
    *(volatile uint16_t *)((_frame + 993)) = (uint16_t)r7;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000028u;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 973));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 969));
    r1 = 0x060B3D3Fu;
    r0 = 0x08338F98u;
    *(volatile uint32_t *)((_frame + 928)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 928)) + 4) = r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000014u;
    r0 = ext_0820c97c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08257ae4;
L08257ac6:
    r3 = r0;
    r1 = 0x060B3D9Cu;
    r0 = 0x08338F98u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x03FFFFFAu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r6;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08257b08;
L08257ada:
    r0 = ext_08257594(r0, r1, r2, r3);
    r0 = 0x00000009u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08257ae0:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08257ae4:
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000029u;
    r0 = ext_0820e158(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L08257b02;
L08257af2:
    r0 = 0x08338F98u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x060B3DEFu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r6;
    goto L08257ae0;
L08257b02:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r4;
    r0 = r4;
    goto L08257ae0;
L08257b08:
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08257ae0;
    return r0;
}
