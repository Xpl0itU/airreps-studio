/*
 * app_fn_082aec08 -- S865 stock function at 0x082AEC08.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 11/11 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082aec08__082aec08.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082aeb7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082aec08(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082aec08;
L082aec08:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x14242404u;
    r4 = r0;
    r3 = 0x00000054u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = (uint32_t)((int32_t)(int16_t)(r0 & 0xFFFFu) * (int32_t)(int16_t)(r3 & 0xFFFFu));
    r3 = r3 * r4 + r6;
    r0 = r5 + 0x00000118u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 209));
    r0 = r0 + r6;
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082aecac;
L082aec28:
    switch (r3) {
    case 0: goto L082aec38;
    case 1: goto L082aec9c;
    case 2: goto L082aec30;
    case 3: goto L082aec94;
    default: return r0; }
L082aec30:
    r0 = ext_082aeb7c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082aec5a;
L082aec38:
    r3 = 0x00000054u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r4 + r6;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 280)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 245));
    if (r2 == 0) goto L082aec54;
L082aec4a:
    { uint64_t _s = (uint64_t)(r5) + (0x000000F6u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x000000F6u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
L082aec4c:
    r5 = r5 + r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 284)) = (uint32_t)r5;
    goto L082aec5a;
L082aec54:
    r2 = 0xB0010300u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 284)) = (uint32_t)r2;
L082aec5a:
    r0 = 0x00000054u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0 * r4 + r6;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000010u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1000));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 1004));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 280));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 209));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 207));
    r1 = 0x060C636Eu;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082aec94:
    r0 = ext_082aeb7c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082aec5a;
L082aec9c:
    r3 = 0x00000054u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r4 + r6;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 280)) = (uint8_t)r2;
    { uint64_t _s = (uint64_t)(r5) + (0x000000EFu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x000000EFu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L082aec4c;
L082aecac:
    r1 = 0x0832F9D8u;
    r0 = 0x0832E881u;
    r2 = 0x0141u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082aec5a;
    return r0;
}
