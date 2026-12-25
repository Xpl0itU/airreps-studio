/*
 * app_fn_08209fbc -- S865 stock function at 0x08209FBC.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 6 global fields); 114 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 15/15 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08209fbc__08209fbc.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa5c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08209388(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082096c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082096f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08209c20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c178(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c17c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c180(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08209fbc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08209fbc;
L08209fbc:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r0 = ext_0820c178(r0, r1, r2, r3);
    r0 = ext_081fa5c8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (!fZ) goto L08209fe0;
L08209fce:
    r0 = 0x08338CA4u;
    r1 = 0x0606C9DFu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0820c17c(r0, r1, r2, r3);
    r0 = r4;
L08209fde:
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08209fe0:
    r7 = 0x142329ECu;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 36));
    r1 = (r1 & 0x00000001u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08209ffc;
L08209fea:
    r0 = 0x08338CA4u;
    r1 = 0x0606CA38u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0820c17c(r0, r1, r2, r3);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08209fde;
L08209ffc:
    r6 = 0x142329B8u;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_0820c180(r0, r1, r2, r3);
    r3 = 0x08209F6Du;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2)) = (uint8_t)r5;
    r0 = ext_08209c20(r0, r1, r2, r3);
    if (r0 != 0) goto L0820a044;
L0820a012:
    r0 = ext_08209388(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0820a044;
L0820a01a:
    r0 = ext_082096c0(r0, r1, r2, r3);
L0820a01e:
    r0 = r5;
    r0 = ext_082096f4(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (r2 == 0) goto L0820a02e;
L0820a02a:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0820a02e:
    if (r4 == 0) goto L0820a052;
L0820a030:
    if (r3 == 0) goto L0820a052;
L0820a032:
    r0 = 0x08338CA4u;
    r1 = 0x0606CA80u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0820c17c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08209fde;
L0820a044:
    r3 = 0x1423298Au;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r4 = (r4 ^ 0x00000001u);
    r4 = (r4 & 0x00000001u);
    goto L0820a01e;
L0820a052:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 36));
    r0 = 0x08338CA4u;
    r1 = 0x0606CAC7u;
    r3 = (r3 | 0x00000001u);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 36)) = (uint16_t)r3;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0820c17c(r0, r1, r2, r3);
    r0 = 0x0000000Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08209fde;
    return r0;
}
