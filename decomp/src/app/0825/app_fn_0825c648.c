/*
 * app_fn_0825c648 -- S865 stock function at 0x0825C648.
 *
 * C conversion (Task MU, 2026-12-29) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task MU run, 2026-12-29): this
 * record entered Task MU in the coverage-partial
 * 1-2-uncovered-block tail (a diagnosed stay of
 * Task GU).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix): the
 * input structure was derived from the function's own
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 0 global fields); 104 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 10/10 (full).
 * Joint steering drew 1 case(s) under the extended search (depth 12, budget 48).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0825c648__0825c648.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c974(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309090(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083096b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0825c648(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0825c648;
L0825c648:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r2;
    { uint64_t _s = (uint64_t)(r2) + (0x00000015u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000015u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r6 = r0;
    r0 = r2;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r2;
    r7 = r1;
    r0 = ext_083096b0(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 996));
    r4 = r0;
    if (r7 != 0) goto L0825c678;
L0825c662:
    if (r0 == 0) goto L0825c668;
L0825c664:
    r0 = ext_08309090(r0, r1, r2, r3);
L0825c668:
    r1 = 0x060B820Bu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0825c66c:
    r0 = 0x08339008u;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08309e10(r0, r1, r2, r3);
L0825c678:
    if (r0 != 0) goto L0825c680;
L0825c67a:
    r1 = 0x060B8247u;
    r2 = r0;
    goto L0825c66c;
L0825c680:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000061u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4)) = (uint16_t)r3;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    r8 = 0x00000000u;
    r3 = r4 + 0x00000014u;
    r2 = r5;
    r1 = r7;
    r0 = r4 + 0x00000015u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r8;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint8_t)r6;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0820c974(r0, r1, r2, r3);
    if (r0 == 0) goto L0825c6bc;
L0825c6b2:
    r1 = 0x060B828Au;
    r0 = 0x08339008u;
    r2 = r8;
    r0 = ext_08309e10(r0, r1, r2, r3);
L0825c6bc:
    r0 = r4;
    r0 = ext_08309090(r0, r1, r2, r3);
    r1 = 0x060B82C9u;
    r0 = 0x08339008u;
    r3 = r6;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
