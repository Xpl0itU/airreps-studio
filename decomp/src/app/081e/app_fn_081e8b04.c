/*
 * app_fn_081e8b04 -- S865 stock function at 0x081E8B04.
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
 * instruction stream (1 pointer-arg accesses, 0 arg fields, 3 global fields); 81 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 6/6 (full).
 * Joint steering drew 3 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance: per-callsite callee-return steering (M1).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fv/cand/sim/fn_081e8b04__081e8b04.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e5ee0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e6270(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e83bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e87d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e8b04(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e8b04;
L081e8b04:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r7 = r1;
    r8 = r3;
    r0 = ext_081e6270(r0, r1, r2, r3);
    r2 = 0x14230368u;
    r3 = 0x0000001Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r3 = r5 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r0;
    r1 = r7;
    r0 = r5;
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + r3));
    r9 = r2 + r3;
    r0 = ext_081e83bc(r0, r1, r2, r3);
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
L081e8b30:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L081e8b4a;
L081e8b34:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r1 = r6;
    r0 = r5;
    r0 = ext_081e87d8(r0, r1, r2, r3);
    r1 = r7;
    r0 = r5;
    r0 = ext_081e83bc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((fN != fV)) goto L081e8b30;
L081e8b4a:
    if (r6 == 0) goto L081e8b5e;
L081e8b4c:
    r3 = *(volatile uint32_t *)((_frame + 1028));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r0 = 0x0830EC2Du;
    r3 = *(volatile uint32_t *)((_frame + 1024));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r6;
    r2 = r5;
    r1 = r10;
    r0 = ext_081e5ee0(r0, r1, r2, r3);
L081e8b5e:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 20));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 4));
    r3 = r4 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r2) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Cu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + r3));
    r0 = r4;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r2;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
