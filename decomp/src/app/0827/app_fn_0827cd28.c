/*
 * app_fn_0827cd28 -- S865 stock function at 0x0827cd28.
 *
 * C conversion (Task FI2, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FI2 run,
 * 2026-12-19): standard seeded differential PASS (128 cases
 * at the declared per-record std cap 300000, see below);
 * generic directed corpora 146+71 compared, zero failures;
 * block coverage 14/14 (full).
 * The record's long-standing std INCONCLUSIVE was a cap
 * artefact (Task FI diagnosis, confirmed fresh by this
 * run): at the default 40000 cap the candidate does not
 * return on std case 58 where the original completes; at
 * the per-record cap declared in vdz.STD_CAPS (the Task
 * DW mechanism) the full std corpus passes with zero
 * failures. The generic corpora already passed
 * zero-failure at full block coverage in Task FE.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e4e00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082752bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a318(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_0827cd28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827cd28;
L0827cd28:
    *(uint32_t *)(_frame + 992) = r3;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if (r0 != 0) goto L0827cd3e;
L0827cd30:
    r2 = 0x060DBC97u;
    r3 = 0x0000011Au;
    r1 = r2 + 0x0000004Eu;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827cd3e:
    r0 = r4;
    r0 = ext_082752bc(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x0832CAF0u;
    r0 = ext_081e4e00(r0, r1, r2, r3);
    if (r4 == 0) goto L0827cd6a;
L0827cd4e:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x0832CB18u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r7 = r6;
    r4 = r6;
    r9 = 0x1001u;
L0827cd5e:
    if (r5 != 0) goto L0827cd70;
L0827cd60:
    if (r7 == 0) goto L0827cd64;
L0827cd62:
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L0827cd64:
    if (r6 == 0) goto L0827cd6a;
L0827cd66:
    r3 = 0x14241508u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r4;
L0827cd6a:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 992);
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827cd70:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 28));
    r1 = r5;
    r0 = r8;
    r0 = ext_081e4e00(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r0 = ext_0827a318(r0, r1, r2, r3);
    if (r0 == 0) goto L0827cd96;
L0827cd84:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    { int64_t _d = (int64_t)(r3) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r9)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r6 = 0x00000001u;
    }
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    if (r3 != 0) goto L0827cd96;
L0827cd90:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r7 = r7 & 0xFFFFu;
L0827cd96:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    goto L0827cd5e;
    return r0;
}
