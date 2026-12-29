/*
 * app_fn_08210fc4 -- S865 stock function at 0x08210FC4.
 *
 * C conversion (Task MU, 2026-12-29) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task MU run, 2026-12-29): this
 * record entered Task MU in the coverage-partial
 * 1-2-uncovered-block tail (a diagnosed stay of
 * Task HM).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix): the
 * input structure was derived from the function's own
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 0 global fields); 107 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 15/15 (full).
 * Joint steering drew 4 case(s) under the extended search (depth 12, budget 48).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08210fc4__08210fc4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e5d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ec04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ec9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210878(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210ab8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210eaa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212ec4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288c94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08210fc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08210fc4;
L08210fc4:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r0;
    r6 = r1;
    r0 = ext_08212ec4(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L08210fde;
L08210fd4:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08210ab8(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L08211044;
L08210fde:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 164));
    r0 = ext_0820ec9c(r0, r1, r2, r3);
    r4 = r0;
    if (r7 != 0) goto L0821104a;
L08210fea:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08211058;
L08210fee:
    { int64_t _d = (int64_t)(r0) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Eu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08210ff6;
L08210ff2:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L08210ff4:
    r4 = r4 & 0xFFu;
L08210ff6:
    r1 = r4;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 164));
    r0 = ext_0820ec04(r0, r1, r2, r3);
    r0 = r5 + 0x00000008u;
    r1 = r4;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    r0 = ext_08210878(r0, r1, r2, r3);
    r3 = (r4 | ~0x0000000Fu);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r0 = *(volatile uint32_t *)((_frame + 980));
    *(volatile uint8_t *)((_frame + 984)) = (uint8_t)r3;
    r0 = ext_08210eaa(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0820e5d4(r0, r1, r2, r3);
    r1 = 0x0000000Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x08310984u;
    r3 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + r1;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Cu;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Cu;
    r2 = r0 & 0xFFFFu;
    r0 = r4;
    r0 = ext_08288c94(r0, r1, r2, r3);
L08211044:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0821104a:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08210ff6;
L0821104e:
    if (r6 != 0) goto L0821105c;
L08211050:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08210ff6;
L08211054:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L08210ff4;
L08211058:
    r4 = 0x0000000Fu;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08210ff6;
L0821105c:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08210ff6;
    return r0;
}
