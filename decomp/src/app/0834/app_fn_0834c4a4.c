/*
 * app_fn_0834c4a4 -- S865 stock function at 0x0834C4A4.
 *
 * C conversion (Task MU, 2026-12-29) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task MU run, 2026-12-29): this
 * record entered Task MU in the coverage-partial
 * 1-2-uncovered-block tail (a diagnosed stay of
 * Task GX).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix): the
 * input structure was derived from the function's own
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 0 global fields); 36 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 9/9 (full).
 * Joint steering drew 1 case(s) under the extended search (depth 12, budget 48).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0834c4a4__0834c4a4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834c2fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e6c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ea44(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0834c4a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0834c4a4;
L0834c4a4:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    { int64_t _d = (int64_t)(r0) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000FFu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (fZ) goto L0834c528;
L0834c4ae:
    { int64_t _d = (int64_t)(r0) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000005u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = r1 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0834c52c;
L0834c4b6:
    r2 = 0x04026C30u;
    r1 = 0x00000170u;
    r1 = r3 * r1;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r2) + (r1);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = 0x1654u;
    r5 = 0x15E4u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r0));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r5));
    r1 = r1 + 0x00001600u;
    { uint64_t _s = (uint64_t)(r3) + (0x0000006Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x0000006Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
L0834c4d4:
    r1 = r1 + r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r2;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)((_frame + 1004)) = (uint16_t)r3;
    r3 = 0x04E2u;
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0835e6c4(r0, r1, r2, r3);
    r2 = 0xB0010000u;
L0834c4ee:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 260));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 264));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 260));
    { int64_t _d = (int64_t)(r1) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r0)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 & 0xFFFFu;
    if (!fZ) goto L0834c4ee;
L0834c500:
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r1;
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000008u;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000028u;
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r3;
    r0 = ext_0835ea44(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000018u;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000020u;
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000008u;
    r0 = ext_0835ea44(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r4;
    r3 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000018u;
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000028u;
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000008u;
    r0 = ext_0834c2fc(r0, r1, r2, r3);
L0834c528:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0834c52c:
    r1 = r0 - 0x0000001Au;
    r3 = r1 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0834c528;
L0834c536:
    r2 = 0x04026C30u;
    r1 = 0x0000024Cu;
    r1 = r3 * r1;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r2) + (r1);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = r1 + 0x00000C04u;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3036));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 3164));
    { uint64_t _s = (uint64_t)(r3) + (0x0000006Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x0000006Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0834c4d4;
    return r0;
}
