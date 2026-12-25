/*
 * app_fn_0832e71c -- S865 stock function at 0x0832E71C.
 *
 * C conversion (Task GT, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GT run, 2026-12-25): the seeded flat-fill corpora
 * produced no comparable case for this record (the
 * original faults / never returns on flat inputs), or
 * left its coverage partial. Formed-input generation
 * (tools/ft_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (4 pointer-arg accesses, 3 arg fields, 0 global fields); 14 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 1/1 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0832e71c__0832e71c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0832e71c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0832e71c;
L0832e71c:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint8_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20)) = (uint32_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 17)) = (uint8_t)r2;
    { int64_t _d = (int64_t)(r5) - (0x0000002Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000002Du)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r5) - (0x0000002Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000002Du)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r5) - (0x0000002Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000002Du)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r5) - (0x0000002Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000002Du)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r5));
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r5));
    return r0;
}
