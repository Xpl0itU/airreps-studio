/*
 * app_fn_08212574 -- S865 stock function at 0x08212574.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 0 global fields); 107 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 16/16 (full).
 * Joint steering drew 4 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance (Task GI extensions): callee-return object field steering (E-PROV callret).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fv/cand/sim/fn_08212574__08212574.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212ec4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08212574(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08212574;
L08212574:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_08212ec4(r0, r1, r2, r3);
    if (r0 == 0) goto L08212590;
L0821257c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000200u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000200u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821259c;
L08212584:
    if ((fC && !fZ)) goto L082125aa;
L08212586:
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082125b6;
L0821258a:
    if ((fC && !fZ)) goto L08212592;
L0821258c:
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082125b6;
L08212590:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08212592:
    { int64_t _d = (int64_t)(r3) - (0x00000080u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000080u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821259c;
L08212596:
    { int64_t _d = (int64_t)(r3) - (0x00000100u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000100u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0821259a:
    if (!fZ) goto L08212590;
L0821259c:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r0 = 0x08310E1Au;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310E1Au;
    r2 = r0 & 0xFFFFu;
    goto L082125c2;
L082125aa:
    { int64_t _d = (int64_t)(r3) - (0x00000400u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000400u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082125cc;
L082125b0:
    { int64_t _d = (int64_t)(r3) - (0x00000800u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000800u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821259a;
L082125b6:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r0 = 0x08310E12u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310E12u;
    r2 = r0 & 0xFFFFu;
L082125c2:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L082125cc:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r0 = 0x08310E24u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310E24u;
    r2 = r0 & 0xFFFFu;
    goto L082125c2;
    return r0;
}
