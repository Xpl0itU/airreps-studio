/*
 * app_fn_0820bc84 -- S865 stock function at 0x0820BC84.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 5 global fields); 114 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 15/15 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0820bc84__0820bc84.c.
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
uint32_t fn_0820bc84(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0820bc84;
L0820bc84:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r0 = ext_0820c178(r0, r1, r2, r3);
    r0 = ext_081fa5c8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (!fZ) goto L0820bca8;
L0820bc96:
    r0 = ext_0820c17c(r0, r1, r2, r3);
    r0 = 0x08338CA4u;
    r1 = 0x0606FECEu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4;
L0820bca6:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0820bca8:
    r5 = 0x142329ECu;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 36));
    r1 = (r1 & 0x00000001u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820bcba;
L0820bcb2:
    r0 = ext_0820c17c(r0, r1, r2, r3);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820bca6;
L0820bcba:
    r4 = 0x142329B8u;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0820c180(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r6;
    r0 = ext_08209c20(r0, r1, r2, r3);
    r6 = r4;
    if (r0 != 0) goto L0820bd00;
L0820bcce:
    r0 = ext_08209388(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0820bd00;
L0820bcd6:
    r0 = ext_082096c0(r0, r1, r2, r3);
L0820bcda:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082096f4(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (r2 == 0) goto L0820bcea;
L0820bce6:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0820bcea:
    if (r4 == 0) goto L0820bd0e;
L0820bcec:
    if (r3 == 0) goto L0820bd0e;
L0820bcee:
    r0 = 0x08338CA4u;
    r1 = 0x0606FF27u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0820c17c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820bca6;
L0820bd00:
    r3 = 0x1423298Au;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r4 = (r4 ^ 0x00000001u);
    r4 = (r4 & 0x00000001u);
    goto L0820bcda;
L0820bd0e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 36));
    r0 = 0x08338CA4u;
    r1 = 0x0606FF6Eu;
    r3 = (r3 | 0x00000001u);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 36)) = (uint16_t)r3;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0820c17c(r0, r1, r2, r3);
    r0 = 0x0000000Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820bca6;
    return r0;
}
