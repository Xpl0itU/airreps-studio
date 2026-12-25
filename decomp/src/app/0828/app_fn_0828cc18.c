/*
 * app_fn_0828cc18 -- S865 stock function at 0x0828CC18.
 *
 * C conversion (Task GW, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task GW run, 2026-12-25): this
 * record entered Task GW in the M1 re-run pool (a
 * coverage-partial stay of Task GU whose recorded draws
 * and diagnosis implicated per-target call_model
 * ambiguity).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering, the
 * Task GI steering-vocabulary extensions and Task GW's
 * M1 per-callsite call_model enabled): the input
 * structure was derived from the function's own
 * instruction stream (2 pointer-arg accesses, 1 arg fields, 0 global fields); 95 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 16/16 (full).
 * Joint steering drew 9 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance: per-callsite callee-return steering (M1); pointer-value steering (E-PTRVAL).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0828cc18__0828cc18.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc270(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827bcec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827bd10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285d08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285efc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083064a6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0828cc18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828cc18;
L0828cc18:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r1;
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828ccb6;
L0828cc24:
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r1 = 0x0832DC72u;
    r0 = 0x0832DCA4u;
    r3 = r6;
    r2 = r4;
    r0 = ext_081fc270(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r3 = (r3 & 0x000000F8u);
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828cc50;
L0828cc42:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r4 = 0x03FFFFFAu;
L0828cc48:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828cc50:
    r0 = r4;
    r0 = ext_08285efc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828cc42;
L0828cc5a:
    r1 = 0x08310EF9u;
    r0 = r6;
    r0 = ext_083064a6(r0, r1, r2, r3);
    if (r0 == 0) goto L0828cc8e;
L0828cc64:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r3 = (r3 | 0x00000020u);
L0828cc6a:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r3;
    r0 = r6;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r8 = r0 & 0xFFFFu;
    r5 = r8;
    { uint64_t _s = (uint64_t)(r5) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0827bcec(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r0 = ext_0827bd10(r0, r1, r2, r3);
    if (r0 != 0) goto L0828ccba;
L0828cc86:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r4 = 0x03FFFFF2u;
    goto L0828cc48;
L0828cc8e:
    r1 = 0x0832DCADu;
    r0 = r6;
    r0 = ext_083064a6(r0, r1, r2, r3);
    if (r0 == 0) goto L0828cca0;
L0828cc98:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r3 = (r3 | 0x00000040u);
    goto L0828cc6a;
L0828cca0:
    r1 = 0x0832DCB5u;
    r0 = r6;
    r0 = ext_083064a6(r0, r1, r2, r3);
    if (r0 == 0) goto L0828ccb2;
L0828ccaa:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r3 = (r3 | 0x00000080u);
    goto L0828cc6a;
L0828ccb2:
    r0 = ext_082832ec(r0, r1, r2, r3);
L0828ccb6:
    r4 = 0x03FFFFF1u;
    goto L0828cc48;
L0828ccba:
    r2 = r8;
    r1 = r6;
    r0 = r7;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x0000000Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r8)) = (uint8_t)r3;
    r2 = r4;
    r3 = r8;
    r1 = 0x0832D420u;
    r0 = 0x0832DCA4u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r7;
    r0 = ext_081fc270(r0, r1, r2, r3);
    r2 = r8 + 0x00000001u;
    r2 = r2 & 0xFFFFu;
    r1 = r7;
    r0 = r4;
    r0 = ext_08285d08(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L0828cc48;
    return r0;
}
