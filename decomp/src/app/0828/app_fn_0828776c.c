/*
 * app_fn_0828776C -- S865 stock function at 0x0828776C.
 *
 * C conversion (Task HB, 2026-12-26) -- promoted to
 * C-semantic under the no-assembly rule. Acceptance is
 * behavioural equivalence on the emulator differential
 * runner, NOT byte identity.
 * Proof (ae2_probe VMA runner via the wired ae2run
 * daemon, formed-input cases, fresh Task HB run,
 * 2026-12-26): 104 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 7/7 (full).
 * HA production (tools/ha_produce.py): no HA production table entry was drawn by the deciding cases; the promotion rests on the formed chain with HA_EXT enabled (transport forms and/or produced locations in non-deciding cases).
 * Candidate generated locally by tools/gen_band.py
 * (sim backend); source of record for the proof is
 * cwork/fp-band1/sim/fn_0828776c__0828776c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08286ad4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0828776c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828776c;
L0828776c:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_08286ad4(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0828778a;
L08287778:
    r2 = r0;
    r1 = 0x0603A9A5u;
    r0 = 0x0830F7BFu;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r5 = r4;
L08287784:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828778a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 49));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 48));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082877b6;
L08287798:
    _res = (r2 & 0x00000010u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0x03FFFFFAu;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r5 = 0x00000000u;
    }
L082877a2:
    *(volatile uint32_t *)((_frame + 996)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 996)) + 4) = r5;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r1 = 0x0603AA27u;
    r0 = 0x0830F7BFu;
    r3 = r4;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    goto L08287784;
L082877b6:
    r5 = 0x03FFFFFAu;
    goto L082877a2;
    return r0;
}
