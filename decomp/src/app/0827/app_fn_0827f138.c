/*
 * app_fn_0827f138 -- S865 stock function at 0x0827F138.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 9/9 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0827f138__0827f138.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271170(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827ef3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082837e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0827f138(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827f138;
L0827f138:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14241518u;
    r1 = 0x060384BBu;
    r0 = 0x0830F840u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    if (r5 != 0) goto L0827f15c;
L0827f14c:
    r2 = 0x060DC6F8u;
    r3 = 0x00000240u;
    r1 = r2 + 0x00000044u;
    r0 = r5;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827f15c:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 72));
    r0 = ext_0827ef3c(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 960)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint16_t *)((_frame + 960)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 72));
    *(volatile uint8_t *)((_frame + 962)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r3) - (0x00000092u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000092u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827f196;
L0827f17c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 159));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x000FFFFFu) | ((r2 << 0) & 0x000FFFFFu);
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
L0827f188:
    r2 = (uint32_t)(uintptr_t)(_frame + 960);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x10000015u;
    r0 = ext_081fd558(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827f196:
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000008u;
    r0 = ext_082837e0(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 968));
    r2 = 0x000F423Fu;
    r3 = r2 ? (r1 / r2) : 0;
    r3 = r1 - r2 * r3;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 136));
    r3 = (r3 >> 0) & 0x000FFFFFu;
    r2 = (r2 & ~0x0FFFFF00u) | ((r3 << 8) & 0x0FFFFF00u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 136)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 964));
    r2 = (r2 & ~0x000FFFFFu) | ((r3 << 0) & 0x000FFFFFu);
    r3 = 0x0830BDCEu;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r2;
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000018u;
    r7 = r3 + 0x00000010u;
    r6 = r2;
L0827f1cc:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r4 = r2;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = r1;
    r4 += 8;
    { uint64_t _s = (uint64_t)(r3) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4;
    if (!fZ) goto L0827f1cc;
L0827f1dc:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = r6;
    r0 = ext_08271170(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827f188;
L0827f1e8:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = 0x142415A1u;
    r0 = ext_08283798(r0, r1, r2, r3);
    goto L0827f188;
    return r0;
}
