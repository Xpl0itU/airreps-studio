/*
 * app_fn_08264d78 -- S865 stock function at 0x08264D78.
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
 * instruction stream (3 pointer-arg accesses, 3 arg fields, 0 global fields); 91 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 15/15 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08264d78__08264d78.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa540(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fcd20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822b1f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08264d78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08264d78;
L08264d78:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r1 = 0x060C10D0u;
    r0 = 0x08338C18u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08264d94;
L08264d8c:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08264db0;
L08264d90:
    r5 = 0x00000080u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08264e00;
L08264d94:
    r0 = ext_081fa540(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08264dfe;
L08264d9c:
    r3 = 0x03FFFFFAu;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08264dfe;
L08264da2:
    r3 = r0;
    r1 = 0x060C1105u;
    r0 = 0x08338C18u;
    r2 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08264d90;
L08264db0:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x0830F869u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + r3;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08264d90;
L08264dc6:
    r2 = r0;
    r1 = 0x060C1144u;
    r0 = 0x08338C18u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x082644D1u;
    r0 = 0x88010009u;
    r2 = 0x4E20u;
    r1 = 0x1234u;
    r0 = ext_081fcd20(r0, r1, r2, r3);
    if (r0 == 0) goto L08264dec;
L08264de2:
    r1 = 0x060C1177u;
    r0 = 0x08338C18u;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
L08264dec:
    r3 = 0x1234u;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r1 = 0x060C11A8u;
    r3 = 0x88010009u;
    r0 = 0x08338C18u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L08264dfe:
    r5 = 0x00000040u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08264e00:
    r0 = 0x00000408u;
    r0 = ext_08309830(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08264e36;
L08264e0c:
    r2 = 0x00000408u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082665c0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r5;
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    r0 = r4;
    r0 = ext_0822b1f4(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08309e90(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08264e32:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08264e36:
    r0 = ~0x0000007Fu;
    goto L08264e32;
    return r0;
}
