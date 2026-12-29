/*
 * app_fn_083539c4 -- S865 stock function at 0x083539C4.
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
 * instruction stream (3 pointer-arg accesses, 2 arg fields, 10 global fields); 126 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 14/14 (full).
 * Joint steering drew 2 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance (Task GI extensions): pointer-value steering (E-PTRVAL).
 * Steering drew 45 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_083539c4__083539c4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834b484(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e52c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_083539c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L083539c4;
L083539c4:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_0835e52c(r0, r1, r2, r3);
    if (r4 == 0) goto L083539e4;
L083539ce:
    r3 = 0x14245CB0u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 50));
    { int64_t _d = (int64_t)(r0) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r1)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = r3 + (r1 & 0xFFFFu);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 50)) = (uint16_t)r3;
    r1 = r1 & 0xFFFFu;
    r0 = ext_0834b484(r0, r1, r2, r3);
L083539e4:
    r3 = 0x142423F3u;
    r4 = 0x04025B98u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L08353a02;
L083539ec:
    r3 = 0x101Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 22));
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000000u;
    }
    if (fZ) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 250)) = (uint16_t)r3;
    }
    if (fZ) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 252)) = (uint16_t)r3;
    }
L08353a02:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08353a10;
L08353a0a:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08353a40;
L08353a10:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 250));
    if (r3 != 0) goto L08353a1c;
L08353a16:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 252));
    if (r3 == 0) goto L08353a2e;
L08353a1c:
    r3 = 0xB0010000u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 260));
    r3 = (r3 & ~0xF0000000u);
    r3 = (r3 & ~0x00000003u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 244)) = (uint32_t)r3;
L08353a2e:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 224)) = (uint8_t)r3;
L08353a34:
    r3 = 0x0402445Cu;
    r2 = 0x000000FFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 28)) = (uint32_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r2;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08353a40:
    if (r3 != 0) goto L08353a4e;
L08353a42:
    r1 = 0x08330F60u;
    r0 = 0x0832E881u;
    r2 = 0x00000138u;
    r0 = ext_08366848(r0, r1, r2, r3);
L08353a4e:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 250)) = (uint16_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 252)) = (uint16_t)r3;
    goto L08353a34;
    return r0;
}
