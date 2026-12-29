/*
 * app_fn_082c3cec -- S865 stock function at 0x082C3CEC.
 *
 * C conversion (Task LN, 2026-12-28) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task LN run, 2026-12-28): re-run of a
 * KZ-poisoned derivation on the fixed derive (standing: Task HB);
 * 57 formed cases completed on the original and
 * compared identical on the candidate, zero failures. Block
 * coverage 14/14 (full).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix).
 * Joint steering drew 1 case(s); steering drew 28 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/cwork/fp-band1/sim/fn_082c3cec__082c3cec.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082c3a3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082c3cec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082c3cec;
L082c3cec:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 968)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 976)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 984)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 992)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 548));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 201));
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r6 = 0x00000002u;
    }
    if (!fZ) {
        r6 = 0x00000001u;
    }
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r7 = r1;
    r4 = r2;
    if (fZ) goto L082c3d52;
L082c3d1c:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c3d82;
L082c3d20:
    r3 = r6 & 0xFFFFu;
    r1 = r4 + 0x00000120u;
    r6 = 0x14242F14u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r0 = r4 + 0x00000150u;
    r2 = r4 + 0x00000160u;
    r12 = r4 + 0x00000002u;
    if (r7 == 0) goto L082c3d98;
L082c3d38:
    *(volatile uint32_t *)((_frame + 944)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r12;
    r3 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000020u;
    r4 = r4 + 0x000001C8u;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r4;
    r3 = r0;
L082c3d48:
    r0 = r5;
    r0 = ext_082c3a3c(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082c3d52:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 457));
    if (r3 == 0) goto L082c3d64;
L082c3d58:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x000001A8u;
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000020u;
    r0 = ext_08309de0(r0, r1, r2, r3);
L082c3d64:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 460));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c3d20;
L082c3d6c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 548));
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (r3 == 0) goto L082c3d7e;
L082c3d74:
    r1 = 0x14242273u;
L082c3d76:
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000030u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    goto L082c3d20;
L082c3d7e:
    r1 = 0x14242210u;
    goto L082c3d76;
L082c3d82:
    r3 = r2 + 0x00000170u;
    r1 = r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000020u;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 964));
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c3d76;
L082c3d98:
    r3 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000030u;
    r4 = r4 + 0x000001CBu;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 944)) = r12;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r6;
    r3 = r2;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r4;
    r2 = r0;
    goto L082c3d48;
    return r0;
}
