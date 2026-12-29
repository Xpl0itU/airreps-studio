/*
 * app_fn_0833db58 -- S865 stock function at 0x0833DB58.
 *
 * C conversion (Task LN, 2026-12-28) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task LN run, 2026-12-28): re-run of a
 * KZ-poisoned derivation on the fixed derive (standing: Task GU);
 * 43 formed cases completed on the original and
 * compared identical on the candidate, zero failures. Block
 * coverage 12/12 (full).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix).
 * Joint steering drew 1 case(s); steering drew 14 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/cwork/fp-band1/sim/fn_0833db58__0833db58.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833ccb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833d9bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833f2ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833f324(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083401c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0833db58(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0833db58;
L0833db58:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r1;
    r4 = r0;
    if (r0 != 0) goto L0833db80;
L0833db60:
    r1 = 0x06015471u;
    r2 = 0x010Bu;
    r0 = r1 + 0x0000003Au;
    r0 = ext_083401c0(r0, r1, r2, r3);
L0833db6e:
    r1 = 0x060154B3u;
    r2 = 0x00000134u;
    r0 = r1 + 0x0000003Au;
    r0 = ext_083401c0(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0833dbda;
L0833db80:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 60));
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0833db6e;
L0833db86:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 64));
    { uint64_t _p = (uint64_t)r3 * (uint64_t)r5; r3 = (uint32_t)_p; r5 = (uint32_t)(_p >> 32); }
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0833db6e;
L0833db90:
    r0 = ext_0833f2ac(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 60)) + 4);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56)) = (uint32_t)r5;
    r3 = r1 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r2) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 + r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r3;
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 68)) = (uint8_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 69)) = (uint8_t)r3;
    if (r6 != 0) goto L0833dbdc;
L0833dbb6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    if (r3 == 0) goto L0833dbd4;
L0833dbba:
    r0 = r4 + 0x00000010u;
    r0 = ext_0833ccb4(r0, r1, r2, r3);
    if (r0 == 0) goto L0833dbd4;
L0833dbc4:
    r3 = 0xE000ED04u;
    r2 = 0x10000000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    /* dsb (no observable effect in model) */
    /* isb (no observable effect in model) */
L0833dbd4:
    r0 = ext_0833f324(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0833dbda:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0833dbdc:
    r0 = r4 + 0x00000010u;
    r0 = ext_0833d9bc(r0, r1, r2, r3);
    r0 = r4 + 0x00000024u;
    r0 = ext_0833d9bc(r0, r1, r2, r3);
    goto L0833dbd4;
    return r0;
}
