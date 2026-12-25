/*
 * app_fn_081ecd40 -- S865 stock function at 0x081ECD40.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 0 global fields); 105 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 8/8 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081ecd40__081ecd40.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ebe20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ed06a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ed0f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ed10c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f42fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f9548(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081ecd40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ecd40;
L081ecd40:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r4 = r1;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r1;
    r3 = r0;
    r1 = 0x0602151Cu;
    r0 = 0x083393DCu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r5 == 0) goto L081ecdc6;
L081ecd58:
    r0 = r5;
    r0 = ext_081ed06a(r0, r1, r2, r3);
    r3 = (r4 ^ 0x00000080u);
    { int64_t _d = (int64_t)(r3) - (0x0000007Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000007Eu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if ((fC && !fZ)) goto L081ecd94;
L081ecd68:
    { int64_t _d = (int64_t)(r4) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x000000FFu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r4 = (r4 & 0x0000007Fu);
    }
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = r4;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_081f9548(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = ext_081ed10c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000001u;
    }
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L081ecd90:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ecd94:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r4) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x000000FFu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1003)) = (uint32_t)r3;
    *(volatile uint8_t *)((_frame + 1007)) = (uint8_t)r3;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r4 = (r4 & 0x0000007Fu);
    }
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 1000)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 1002)) = (uint8_t)r4;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_081ed0f0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r0;
    if (r0 != 0) goto L081ecdcc;
L081ecdbc:
    r2 = r0;
    r1 = 0x06021560u;
    r0 = 0x083393DCu;
    r0 = ext_08309e10(r0, r1, r2, r3);
L081ecdc6:
    r0 = 0xFFFFFFFFu;
    goto L081ecd90;
L081ecdcc:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r3;
    r0 += 4;
    { uint64_t _s = (uint64_t)(r5) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    r1 = r4;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000008u;
    r0 = ext_081ebe20(r0, r1, r2, r3);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_081f42fc(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_081ed10c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ecd90;
    return r0;
}
