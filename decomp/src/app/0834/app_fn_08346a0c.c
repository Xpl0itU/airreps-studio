/*
 * app_fn_08346a0c -- S865 stock function at 0x08346A0C.
 *
 * C conversion (Task KZ, 2026-12-28) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task KZ run, 2026-12-28): the index case of the Task KS root cause, re-run on the chain carrying the Task KZ derive fix: ft_formed.derive's branch-join reconciliation keys the second gate's load ('gld', 0x0402445c) instead of the phantom ('gld', 1) produced by the sibling arm's immediate redefinition, and the joint case (glob0x40244c4=0x1, glob0x402445c=0x8) enters the final block and passes.
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix): 56 formed
 * cases completed on the original and compared identical
 * on the candidate, zero failures. Block
 * coverage 7/7 (full).
 * Joint steering drew 3 case(s); steering drew 18 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/cwork/fp-band1/sim/fn_08346a0c__08346a0c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083469dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08351e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e26c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e328(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e544(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e578(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08365fc8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083663b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08346a0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08346a0c;
L08346a0c:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0xB0000000u;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 268)) = (uint32_t)r5;
    r3 = 0x0402445Cu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 104));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08346a46;
L08346a22:
    r4 = 0x142453A6u;
    r0 = ext_0835e328(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r0 = ext_08351e18(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r5;
    r0 = ext_083663b8(r0, r1, r2, r3);
    r0 = ext_08365fc8(r0, r1, r2, r3);
L08346a3a:
    r0 = ext_083469dc(r0, r1, r2, r3);
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L08346a46:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08346a62;
L08346a4c:
    r3 = 0xB0010000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 276));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 280));
    r1 = r1 & 0xFFFFu;
    r0 = ext_0835e544(r0, r1, r2, r3);
L08346a5c:
    r0 = ext_0835e26c(r0, r1, r2, r3);
    goto L08346a3a;
L08346a62:
    r0 = ext_0835e578(r0, r1, r2, r3);
    goto L08346a5c;
    return r0;
}
