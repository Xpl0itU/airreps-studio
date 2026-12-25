/*
 * app_fn_082c5460 -- S865 stock function at 0x082C5460.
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
 * instruction stream (2 pointer-arg accesses, 1 arg fields, 4 global fields); 89 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 13/13 (full).
 * Joint steering drew 4 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance: per-callsite callee-return steering (M1).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082c5460__082c5460.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2ac4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082c5460(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082c5460;
L082c5460:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x14242DCCu;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r7 = r0;
    if (r4 == 0) goto L082c547e;
L082c546c:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c54a8;
L082c5470:
    r1 = 0x0832FF87u;
    r0 = 0x0832E881u;
    r2 = 0x000012C0u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082c54a4;
L082c547e:
    r1 = 0x00000016u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd14(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c550a;
L082c548c:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + r6;
    { uint64_t _s = (uint64_t)(r5) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r3;
L082c54a4:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c54e2;
L082c54a8:
    r1 = 0x040Du;
    r0 = r5 + 0x00000334u;
    r0 = ext_082d2ac4(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082c54e4;
L082c54b8:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 466));
    r1 = r1 + r0;
    r3 = (r3 | 0x00000010u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 466)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 210)) = (uint8_t)r3;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x0000000Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000000Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r5 + 0x000001BCu;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r0 = r4;
L082c54dc:
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c54e2:
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082c54e4:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x040Eu;
    r0 = r0 + 0x00000334u;
    r0 = ext_082d2ac4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c54e2;
L082c54f6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 466));
    r3 = (r3 & ~0x00000010u) | ((r4 << 4) & 0x00000010u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 466)) = (uint8_t)r3;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 206)) = (uint8_t)r3;
    goto L082c54dc;
L082c550a:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c54e2;
    return r0;
}
