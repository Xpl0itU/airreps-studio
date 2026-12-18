/*
 * app_fn_08275c98 -- S865 stock function at 0x08275c98 (ledger extent 106 bytes).
 *
 * C conversion (Task DR, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dr.py, 2026-12-15): span 106; standard 128-case seeded differential PASS; generic directed corpora 148/96 compared, zero failures; bespoke corpus (5 cases: get-or-create: ext_08281ef2 hit/miss, ext_08274f34 create, ext_082953fc modelled with a write setting the object halfword +0x14 to 5 so the final check block runs, ext_08295434 both outcomes) zero failures; block coverage 8/8.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271234(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08274f34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827502c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275c34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082953fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295434(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_08275c98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08275c98;
L08275c98:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x14241518u;
    r5 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r1 = 0x08274F21u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 368));
    r2 = r5;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08275cfa;
L08275cb2:
    r2 = r0;
    r1 = 0x0604C32Eu;
    r0 = 0x0830F803u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r1 = r4;
    r0 = r5;
    r0 = ext_08274f34(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08275cfa;
L08275cc8:
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = (uint16_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 25)) = (uint8_t)r5;
    r0 = ext_082953fc(r0, r1, r2, r3);
    if (r0 != 0) goto L08275ce4;
L08275cd4:
    r0 = r4;
    r0 = ext_08295434(r0, r1, r2, r3);
    if (r0 != 0) goto L08275ce4;
L08275cdc:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 449)) = (uint8_t)r5;
    r0 = ext_08271234(r0, r1, r2, r3);
L08275ce4:
    r0 = ext_08275c34(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08275cfa;
L08275cee:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r5;
    r0 = r4;
    r0 = ext_0827502c(r0, r1, r2, r3);
    r4 = r5;
L08275cfa:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
