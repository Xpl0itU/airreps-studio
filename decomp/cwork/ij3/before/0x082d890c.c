/*
 * app_fn_082d890c -- S865 stock function at 0x082D890C.
 *
 * C conversion (Task GU, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task GU run, 2026-12-25): this
 * record entered Task GU in the coverage-partial successor
 * pool (a diagnosed stay of an earlier tranche).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (14 pointer-arg accesses, 5 arg fields, 0 global fields); 28 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 8/8 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082d890c__082d890c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d890c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d890c;
L082d890c:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 38));
    { int64_t _d = (int64_t)(r4) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r1)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = (uint32_t)((int32_t)(r2 << 16) >> 16);
    { int64_t _d = (int64_t)(r5) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r1)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)((int32_t)(r1 << 16) >> 16);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r2 = 0x00000000u - r2;
    }
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r1 = 0x00000000u - r1;
    }
    r2 = r2 & 0xFFFFu;
    r3 = r0;
    r0 = r1 & 0xFFFFu;
    if (r2 != 0) goto L082d8930;
L082d892e:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 16));
L082d8930:
    if (r0 != 0) goto L082d8934;
L082d8932:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 34));
L082d8934:
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r0 = r2;
    }
    { int64_t _d = (int64_t)(r4) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r5)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d8954;
L082d893e:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r2 = r2 + r4;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 34));
    r4 = r4 + r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 38)) = (uint16_t)r4;
L082d894a:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = (r2 & ~0x00000006u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082d8954:
    /* itete: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    }
    if (fC) {
        r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 34));
    }
    if (!fC) {
        r4 = r4 + r2;
    }
    if (fC) {
        r5 = r5 + r2;
    }
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint16_t)r4;
    }
    if (fC) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 38)) = (uint16_t)r5;
    }
    goto L082d894a;
    return r0;
}
