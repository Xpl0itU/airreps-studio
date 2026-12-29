/*
 * app_fn_082cbbd8 -- S865 stock function at 0x082CBBD8.
 *
 * C conversion (Task LN, 2026-12-28) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task LN run, 2026-12-28): re-run of a
 * KZ-poisoned derivation on the fixed derive (standing: Task GW);
 * 91 formed cases completed on the original and
 * compared identical on the candidate, zero failures. Block
 * coverage 19/19 (full).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix).
 * Joint steering drew 3 case(s); steering drew 8 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/cwork/fp-band1/sim/fn_082cbbd8__082cbbd8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cb490(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cb4a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf614(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d287c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082cbbd8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082cbbd8;
L082cbbd8:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x14242DCCu;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r4 = r0;
    r1 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = ext_082d2d38(r0, r1, r2, r3);
    if (r0 == 0) goto L082cbc10;
L082cbbea:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082cbc14;
L082cbbf0:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082cbc8a;
L082cbbf4:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082cbcbc;
L082cbbf8:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
L082cbc10:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082cbc56;
L082cbc14:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    if (r5 != 0) goto L082cbc24;
L082cbc18:
    r1 = 0x08330525u;
    r0 = 0x0832E881u;
    r2 = 0x039Du;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082cbc24:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = r3 + r5;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    if (r3 != 0) goto L082cbc58;
L082cbc2c:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf614(r0, r1, r2, r3);
    r0 = r4;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r1 = r0;
    r0 = r6;
    r0 = ext_082cb4a8(r0, r1, r2, r3);
L082cbc48:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r2;
L082cbc56:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082cbc58:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082cbc7c;
L082cbc5e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf614(r0, r1, r2, r3);
    r0 = r4;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r1 = r0;
    r0 = r6;
    r0 = ext_082cb490(r0, r1, r2, r3);
    goto L082cbc48;
L082cbc7c:
    r1 = 0x08330525u;
    r0 = 0x0832E881u;
    r2 = 0x000003B4u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082cbc48;
L082cbc8a:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 | 0x00000040u);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    if (r0 != 0) goto L082cbcb4;
L082cbc9e:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 | 0x0000003Eu);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082cbc56;
L082cbcb4:
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082cbc56;
L082cbcbc:
    r0 = 0x0832E881u;
    r1 = 0x08330525u;
    r2 = 0x000003CCu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082cbc56;
    return r0;
}
