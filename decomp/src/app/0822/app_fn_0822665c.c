/*
 * app_fn_0822665c -- S865 stock function at 0x0822665C.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 5/5 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0822665c__0822665c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08225e0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08225e3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08225e48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822644c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0822665c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0822665c;
L0822665c:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = 0x14235210u;
    r8 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000010u;
    r5 = r0;
    r6 = r1;
    r2 = 0x000000C0u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r7)));
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r3;
    r1 = 0x0608A9F9u;
    r0 = 0x08338908u;
    *(volatile uint32_t *)((_frame + 788)) = (uint32_t)r6;
    r3 = r5;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r7)));
    { int64_t _d = (int64_t)(r3) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000013u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L082266ea;
L08226692:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082266ea;
L08226696:
    r9 = 0x14235224u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    r0 = ext_08225e3c(r0, r1, r2, r3);
    r0 = ext_08225e0c(r0, r1, r2, r3);
    r4 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    r0 = ext_08225e48(r0, r1, r2, r3);
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r7)));
    r1 = 0x0608AA39u;
    r0 = 0x08338908u;
    *(volatile uint32_t *)((_frame + 784)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 784)) + 4) = r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 788)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 788)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r8;
    r1 = r2;
    r0 = r3;
    *(volatile uint8_t *)((_frame + 800)) = (uint8_t)r4;
    *(volatile uint32_t *)((_frame + 836)) = (uint32_t)r6;
    *(volatile uint8_t *)((_frame + 802)) = (uint8_t)r5;
    r0 = ext_0822644c(r0, r1, r2, r3);
L082266e2:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L082266ea:
    r4 = 0xFFFFFFFFu;
    goto L082266e2;
    return r0;
}
