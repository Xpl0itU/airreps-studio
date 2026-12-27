/*
 * app_fn_081d1738 -- S865 stock function at 0x081D1738.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 0 global fields); 38 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 12/12 (full).
 * Joint steering drew 3 case(s) under the extended search (depth 12, budget 48).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081d1738__081d1738.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d1738(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d1738;
L081d1738:
    r2 = r1;
    { int64_t _d = (int64_t)(r0) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Bu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d1782;
L081d173e:
    switch (r0) {
    case 0: goto L081d174e;
    case 1: goto L081d1756;
    case 2: goto L081d175c;
    case 3: goto L081d1764;
    case 4: goto L081d176a;
    case 5: goto L081d1770;
    case 6: goto L081d1776;
    case 7: goto L081d1782;
    case 8: goto L081d1782;
    case 9: goto L081d1782;
    case 10: goto L081d1782;
    case 11: goto L081d177c;
    default: return r0; }
L081d174e:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d1752:
    return r0;
L081d1756:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    goto L081d1752;
L081d175c:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d1752;
L081d1764:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d1752;
L081d176a:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d1752;
L081d1770:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d1752;
L081d1776:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d1752;
L081d177c:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d1752;
L081d1782:
    return r0;
    return r0;
}
