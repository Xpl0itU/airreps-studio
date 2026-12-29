/*
 * app_fn_082c03b4 -- S865 stock function at 0x082C03B4.
 *
 * C conversion (Task MU, 2026-12-29) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task MU run, 2026-12-29): this
 * record entered Task MU in the coverage-partial
 * 1-2-uncovered-block tail (a diagnosed stay of
 * Task HB).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix): the
 * input structure was derived from the function's own
 * instruction stream (3 pointer-arg accesses, 1 arg fields, 2 global fields); 98 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 16/16 (full).
 * Joint steering drew 3 case(s) under the extended search (depth 12, budget 48).
 * Steering drew 16 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082c03b4__082c03b4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cc2b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2ac4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d31c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d32dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082c03b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082c03b4;
L082c03b4:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r5 = 0x14242DCCu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x0605AC22u;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r6 + 0x000002E8u;
    if (fZ) goto L082c0412;
L082c03d2:
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c0436;
L082c03d6:
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c044a;
L082c03da:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x0811u;
    r0 = r0 + 0x00000334u;
    r0 = ext_082d2ac4(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L082c03f8;
L082c03ec:
    r1 = 0x0832FF16u;
    r0 = 0x0832E881u;
    r2 = 0x058Au;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082c03f8:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r7;
    r0 = ext_082d32dc(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c040a:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
L082c040c:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c040e:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082c0412:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    if (r3 != 0) goto L082c0422;
L082c0416:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000324u;
    r0 = ext_082cc2b8(r0, r1, r2, r3);
L082c0422:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000017u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c040a;
L082c0436:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    if (r4 != 0) goto L082c0446;
L082c043a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000324u;
    r0 = ext_082cc2b8(r0, r1, r2, r3);
L082c0446:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c040e;
L082c044a:
    r1 = 0x0832FF16u;
    r0 = 0x0832E881u;
    r2 = 0x05B1u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082c040c;
    return r0;
}
