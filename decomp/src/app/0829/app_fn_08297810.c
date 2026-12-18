/*
 * app_fn_08297810 -- S865 stock function at 0x08297810 (ledger extent 678 bytes).
 *
 * C conversion (Task EC, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ec.py, 2026-12-15): span 678; standard seeded differential PASS under the declared environment model (RAM-resident indirect callee returns swept [0, 1, 2, 3], direct callees return 0; identical for both sides); generic directed corpora 24+17 compared, zero failures; bespoke corpus 10 cases, zero failures; block coverage 49/49. The two EA-uncovered blocks are closed: the callback block 0x082978F6 was unreached because the EA bespoke builder's pokes dict aliased the callback variable and the ==3 gate variable -- they are the SAME RAM word (0x14241A28, one shared literal-pool entry) and the gate value overwrote the callback pointer; the EC builder installs the pointer value, which also satisfies the gate's nonzero test on the ctr == 3 route. The phase-2 length-overflow fall-through 0x082979A4 is formed by ctr = 8 with a length byte of 10 (r5 = 14 > ctr).
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc270(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc368(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281af0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829688c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082968cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e6628(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_08297810(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08297810;
L08297810:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x0605054Cu;
    r0 = 0x0830F84Du;
    r4 = 0x14241A3Cu;
    r6 = 0x14241A20u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x14241A0Cu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x00000800u;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = r3 + r0;
    r5 = r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    if (r0 == 0) goto L08297872;
L0829783c:
    r1 = 0x0832E71Du;
    r0 = 0x0832E72Bu;
    r8 = 0x08331632u;
    r9 = 0x0832E72Bu;
    r10 = 0x0604E56Bu;
    r0 = ext_081fc270(r0, r1, r2, r3);
    r1 = 0x0604EDA9u;
    r0 = 0x0830F84Du;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829785c:
    { int64_t _d = (int64_t)(r7) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r5)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829789e;
L08297860:
    r1 = 0x0832E733u;
    r0 = 0x0832E72Bu;
    r0 = ext_081fc270(r0, r1, r2, r3);
    r1 = 0x0604ED48u;
    r0 = 0x0830F84Du;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
L08297872:
    r2 = r5;
    r1 = 0x0832E743u;
    r0 = 0x0832E72Bu;
    r0 = ext_081fc270(r0, r1, r2, r3);
    r1 = 0x0832E758u;
    r0 = 0x0832E72Bu;
    r0 = ext_081fc270(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08297956;
L0829788a:
    r9 = 0x0604E56Bu;
    r10 = 0x0830F84Du;
    r11 = 0x083177B5u;
    r8 = 0x00000000u;
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082978e4;
L0829789e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = r8;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r7));
    r0 = r9;
    r0 = ext_081fc270(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = 0x0830F84Du;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r7));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r10;
    r0 = ext_081fc310(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L0829785c;
L082978bc:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r5));
    r1 = r9;
    r0 = r10;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = 0x0832E72Bu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r5));
    r1 = r11;
    r0 = ext_081fc270(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r5));
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r7 = 0x00000000u;
    }
    r8 = r8 + 0x00000001u;
L082978e4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r5 = r8 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082978bc;
L082978ee:
    if (r7 == 0) goto L082978fe;
L082978f0:
    r3 = 0x14241A28u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L082978fe;
L082978f6:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082978f8:
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
L082978fe:
    r1 = 0x0832BBFFu;
    r0 = 0x0832E72Bu;
    r10 = 0x0832E72Bu;
    r0 = ext_081fc270(r0, r1, r2, r3);
    r11 = 0x00000000u;
    r9 = 0x00000002u;
    r5 = r11;
    r7 = r11;
L08297916:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082979ca;
L0829791c:
    r8 = r3 - r7;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x0832E765u;
    { uint64_t _s = (uint64_t)(r3) + (r7);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r10;
    *(volatile uint32_t *)((_frame + 976)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r3;
    r0 = ext_081fc270(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r7));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082979d0;
L08297938:
    r1 = 0x0832E779u;
    r0 = r10;
    r0 = ext_081fc270(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r8) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000003u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08297982;
L08297946:
    r1 = 0x0605044Eu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829794a:
    r0 = 0x0830F84Du;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_081fc2e4(r0, r1, r2, r3);
L08297956:
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082978fe;
L0829795a:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08297960:
    r0 = r1 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08297976;
L08297966:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082978fe;
L0829796a:
    r3 = 0x14241A28u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082978fe;
L08297972:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082978f8;
L08297976:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r0));
    { int64_t _d = (int64_t)(r0) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000FFu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000000u;
    }
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L08297960;
L08297982:
    r3 = *(volatile uint32_t *)((_frame + 976));
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    r9 = 0x00000002u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
L0829798c:
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060503A3u;
    r0 = 0x0830F84Du;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r7) + (r5);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { uint64_t _s = (uint64_t)(r7) + (r5);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08297a30;
L082979a4:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = r8;
    { uint64_t _s = (uint64_t)(r0) + (r7);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = 0x0832E794u;
    r0 = 0x0832E72Bu;
    r0 = ext_081fc270(r0, r1, r2, r3);
    r3 = r8;
    r1 = 0x06050351u;
    r0 = 0x0830F84Du;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r7;
L082979ca:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082979d0:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082979f6;
L082979d4:
    r1 = 0x0832E782u;
    r0 = r10;
    r0 = ext_081fc270(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r8) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000004u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082979e8;
L082979e2:
    r1 = 0x06050410u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829794a;
L082979e8:
    r3 = *(volatile uint32_t *)((_frame + 976));
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    r9 = 0x00000001u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L0829798c;
L082979f6:
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08297a16;
L082979fa:
    r1 = 0x0832E78Bu;
    r0 = r10;
    r0 = ext_081fc270(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r8) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000004u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082979ca;
L08297a08:
    r3 = *(volatile uint32_t *)((_frame + 976));
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    r9 = 0x00000004u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L0829798c;
L08297a16:
    r1 = 0x060503DDu;
    r0 = 0x0830F84Du;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = 0x060E41BDu;
    r3 = 0x000000D0u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000005Au;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    goto L0829798c;
L08297a30:
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000000u;
    }
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    }
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x0605031Bu;
    r0 = 0x0830F84Du;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r1 = r5;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08281af0(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L08297a54;
L08297a4e:
    r1 = 0x060502DBu;
    r2 = r0;
    goto L0829794a;
L08297a54:
    r1 = *(volatile uint32_t *)((_frame + 976));
    r2 = r5;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = r5;
    r1 = r7;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc368(r0, r1, r2, r3);
    r0 = ext_0829688c(r0, r1, r2, r3);
    r2 = (r9 & 0x00000005u);
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08297a98;
L08297a72:
    r8 = 0x142418B4u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
L08297a7a:
    r1 = r7 - 0x00000013u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08281ea4(r0, r1, r2, r3);
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
L08297a88:
    r0 = ext_082968cc(r0, r1, r2, r3);
    r1 = r11;
    r0 = r9;
    r0 = ext_082e6628(r0, r1, r2, r3);
    r7 = *(volatile uint32_t *)((_frame + 980));
    goto L08297916;
L08297a98:
    { int64_t _d = (int64_t)(r9) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000002u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08297aaa;
L08297a9e:
    r8 = 0x14241898u;
L08297aa2:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08297a7a;
L08297aaa:
    { int64_t _d = (int64_t)(r9) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000004u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08297a88;
L08297ab0:
    r8 = 0x14241A2Cu;
    goto L08297aa2;
    return r0;
}
