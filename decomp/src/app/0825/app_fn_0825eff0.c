/*
 * app_fn_0825eff0 -- S865 stock function at 0x0825EFF0.
 *
 * C conversion (Task GI, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GI run, 2026-12-23): this record entered Task GI as a
 * coverage-partial PASS of the GC/GE/GH formed runs.
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 2 global fields); 113 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 6/6 (full).
 * Joint steering drew 1 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance (Task GI extensions): pointer-value steering (E-PTRVAL).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0825eff0__0825eff0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0825eff0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0825eff0;
L0825eff0:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = r0;
    r4 = r0;
    r2 = 0x00000001u;
    if ((!fC || fZ)) goto L0825f00c;
L0825f000:
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r1 = 0x060BAC05u;
    r0 = 0x08339008u;
    return ext_08309260(r0, r1, r2, r3);
L0825f00c:
    r1 = 0x060BAC68u;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x1423B3A4u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L0825f02a;
L0825f01a:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13));
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825f02a;
L0825f020:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13)) = (uint8_t)r4;
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L0825f02a:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
