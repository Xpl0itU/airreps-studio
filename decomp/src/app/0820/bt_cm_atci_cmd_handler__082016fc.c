/*
 * bt_cm_atci_cmd_handler__082016fc -- S865 stock function at 0x082016fc.
 *
 * C conversion (Task EW, 2026-12-18) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, full chain, 2026-12-18): standard seeded differential PASS (128/128); generic directed corpora 148+96 compared, zero failures; bespoke 117 cases (CQ corpus + EW hand choreography in verify_ej.py HAND 0x082016fc), zero failures; block coverage 85/85. The 3 residual blocks (Task EV ceiling) fell to a multi-callee return choreography: single-0 sweeps of the ext_0820c214 probe sequence with trailing ones cover the two late-probe arms (0x08201cbe, 0x08201cf4), and adding ext_081ff2dc := 1 forms the table-loop bound that opens 0x08201850.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc618(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fda92(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdb26(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff1cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff2dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff3cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff8a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff8f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820145c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082021a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08202230(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08203060(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820307c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c22e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e8c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ff1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ff74(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ffc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221a10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221a30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221d94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082339f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826c5e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082716fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08274bc8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275004(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827539c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277240(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082773ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082776ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277764(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082779e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277a68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277cfc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305484(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306678(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308db0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t bt_cm_atci_cmd_handler__082016fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082016fc;
L082016fc:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x0830FB1Fu;
    r1 = 0x0830FDC3u;
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r0;
    r2 = 0x01F1u;
    r5 = r0;
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
    r0 = 0x08338C50u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308db0(r0, r1, r2, r3);
    r0 = ext_08221b84(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x0830FC15u;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FC15u;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L0820175c;
L08201732:
    _res = (r4 & 0x00000030u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820174a;
L08201738:
    r1 = r0;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    if (r0 != 0) goto L0820174a;
L08201740:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081ff8a0(r0, r1, r2, r3);
L08201746:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08201754;
L0820174a:
    _res = (r4 & 0x000000BFu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08201740;
L08201750:
    r4 = 0xFFFFFFFFu;
L08201754:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0820175c:
    r0 = 0x0830FC10u;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FC10u;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08201776;
L08201770:
    r0 = ext_081ff8a0(r0, r1, r2, r3);
    goto L08201754;
L08201776:
    r0 = 0x0830FC19u;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FC19u;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 != 0) goto L082017c4;
L08201788:
    r0 = ext_08221b84(r0, r1, r2, r3);
    _res = (r0 & 0x000000BFu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082017ae;
L08201792:
    r0 = ext_081ff1cc(r0, r1, r2, r3);
    r3 = 0x00010012u;
L08201798:
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    if (r0 == 0) goto L082017b8;
L0820179c:
    r1 = r0;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000028u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
L082017a6:
    r0 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000028u;
    r0 = ext_081ff8f0(r0, r1, r2, r3);
    goto L08201746;
L082017ae:
    r0 = ext_08221a30(r0, r1, r2, r3);
    r3 = 0x00000100u;
    goto L08201798;
L082017b8:
    r2 = r0;
    r1 = 0x060614A9u;
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08201746;
L082017c4:
    r0 = 0x0830FC1Du;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FC1Du;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 != 0) goto L082017ea;
L082017d6:
    r3 = 0x00000820u;
    r1 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000028u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r0 = ext_0820145c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08201746;
L082017e8:
    goto L082017a6;
L082017ea:
    r0 = 0x08310254u;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x08310254u;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08201872;
L08201800:
    r0 = ext_0821e998(r0, r1, r2, r3);
    r7 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000028u;
    r3 = 0xFFFFFFFFu;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r6 = r0;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 932)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 932)) + 4) = r4;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    r1 = 0x060614E2u;
    r10 = 0x06061531u;
    r11 = 0x08338C50u;
    r3 = r0;
    r5 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r9 = 0x00000006u;
L08201836:
    { int64_t _d = (int64_t)(r4) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r5)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08201746;
L0820183a:
    r3 = r9 * r4;
    r8 = r7 + r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = r6;
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 == 0) goto L0820186e;
L08201850:
    r3 = *(volatile uint32_t *)((_frame + 924));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + r3));
    r1 = r10;
    r0 = r11;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = (uint32_t)(uintptr_t)(_frame + 904) + 0x0000001Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 904) + 0x0000001Cu;
    r0 = ext_081ff3cc(r0, r1, r2, r3);
L0820186e:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L08201836;
L08201872:
    r0 = 0x0830FC21u;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FC21u;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L082018b6;
L08201886:
    r2 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000028u;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x0000000Au;
    r0 = ext_082339f8(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 904) + 0x0000002Au;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x0000000Eu;
    r0 = ext_082339f8(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 904) + 0x0000002Bu;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000010u;
    r0 = ext_082339f8(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 944));
    r0 = ext_08277cfc(r0, r1, r2, r3);
    goto L08201754;
L082018b6:
    r0 = 0x0830E80Du;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830E80Du;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L082018d0;
L082018ca:
    r0 = ext_0821e8c8(r0, r1, r2, r3);
    goto L08201754;
L082018d0:
    r0 = 0x083106EBu;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x083106EBu;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L082018f4;
L082018e4:
    r2 = r0;
    r1 = 0x0606156Cu;
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_082716fc(r0, r1, r2, r3);
    goto L08201754;
L082018f4:
    r0 = 0x0830FC2Bu;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FC2Bu;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 != 0) goto L08201932;
L08201906:
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r0;
    *(volatile uint16_t *)((_frame + 948)) = (uint16_t)r0;
    r1 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000028u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000007u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000007u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0820145c(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000028u;
    r0 = ext_081fda92(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08201746;
L08201920:
    r0 = ext_08277764(r0, r1, r2, r3);
    r1 = 0x06061597u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0820192a:
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08201746;
L08201932:
    r0 = 0x0830FC32u;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FC32u;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 != 0) goto L0820196c;
L08201944:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000028u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    *(volatile uint16_t *)((_frame + 948)) = (uint16_t)r3;
    r0 = ext_0820145c(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000028u;
    r0 = ext_081fda92(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08201746;
L08201960:
    r0 = ext_082776ec(r0, r1, r2, r3);
    r1 = 0x060615CFu;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820192a;
L0820196c:
    r0 = 0x0830FC38u;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FC38u;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0820198a;
L08201980:
    r1 = r0;
L08201982:
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081ff830(r0, r1, r2, r3);
    goto L08201754;
L0820198a:
    r0 = 0x0830FC46u;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FC46u;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L082019a2;
L0820199e:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08201982;
L082019a2:
    r0 = 0x0830FC53u;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FC53u;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L082019c8;
L082019b6:
    *(volatile uint8_t *)((_frame + 944)) = (uint8_t)r0;
    r3 = r0;
    r2 = r0;
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000028u;
    r0 = ext_08274bc8(r0, r1, r2, r3);
    goto L08201754;
L082019c8:
    r0 = 0x0830FC5Eu;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FC5Eu;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08201a44;
L082019dc:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0821ff74(r0, r1, r2, r3);
    goto L08201754;
L08201a44:
    r0 = 0x0830FC69u;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FC69u;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08201a60;
L08201a58:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0821ff1c(r0, r1, r2, r3);
    goto L08201754;
L08201a60:
    r0 = 0x0830FC73u;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FC73u;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08201a7a;
L08201a74:
    r0 = ext_081fdb26(r0, r1, r2, r3);
    goto L08201754;
L08201a7a:
    r0 = 0x0830FC7Au;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FC7Au;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08201a92;
L08201a8e:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08201a74;
L08201a92:
    r0 = 0x0830FC80u;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FC80u;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08201ab2;
L08201aa6:
    r1 = r0;
    r2 = 0x009E8B11u;
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08277a68(r0, r1, r2, r3);
    goto L08201754;
L08201ab2:
    r0 = 0x0830FC8Eu;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FC8Eu;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08201ad0;
L08201ac6:
    r1 = r0;
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08277240(r0, r1, r2, r3);
    goto L08201754;
L08201ad0:
    r0 = 0x0830FC9Cu;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FC9Cu;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 != 0) goto L08201aee;
L08201ae2:
    r2 = 0x009E8B00u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08277a68(r0, r1, r2, r3);
    goto L08201746;
L08201aee:
    r0 = 0x0830FCAAu;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FCAAu;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08201b10;
L08201b02:
    r3 = 0x009E8B11u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000028u;
    r0 = ext_082779e0(r0, r1, r2, r3);
    goto L08201754;
L08201b10:
    r0 = 0x0830FCB6u;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FCB6u;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08201b34;
L08201b24:
    r0 = r5 + 0x0000000Eu;
    r0 = ext_08305484(r0, r1, r2, r3);
    r0 = r0 & 0xFFu;
    r0 = ext_082773ec(r0, r1, r2, r3);
    goto L08201754;
L08201b34:
    r0 = 0x0830FCC4u;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FCC4u;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08201b5c;
L08201b48:
    r0 = r5 + 0x00000009u;
    r0 = ext_08305484(r0, r1, r2, r3);
    r2 = r4;
    r1 = r4;
    r0 = r0 & 0xFFu;
    r0 = ext_0821ffc4(r0, r1, r2, r3);
    goto L08201754;
L08201b5c:
    r0 = 0x0830FCCDu;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FCCDu;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08201bb2;
L08201b70:
    r0 = ext_081fdb00(r0, r1, r2, r3);
    r1 = r4;
    r5 = r0;
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000030u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = 0x00000088u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 981)) = (uint8_t)r3;
    r3 = 0x0000000Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 949)) = (uint8_t)r3;
    r4 = 0x03FFFFF9u;
    *(volatile uint8_t *)((_frame + 948)) = (uint8_t)r5;
    r3 = 0x2116u;
    *(volatile uint16_t *)((_frame + 950)) = (uint16_t)r3;
L08201b9e:
    r0 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000028u;
    r0 = ext_082021a8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r4)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08201746;
L08201baa:
    r0 = 0x000000C8u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc618(r0, r1, r2, r3);
    goto L08201b9e;
L08201bb2:
    r0 = 0x0830FCDCu;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FCDCu;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08201bcc;
L08201bc6:
    r0 = ext_08202230(r0, r1, r2, r3);
    goto L08201754;
L08201bcc:
    r0 = 0x0830FCEAu;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FCEAu;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08201bfe;
L08201be0:
    r0 = r5 + 0x00000012u;
    r0 = ext_08305484(r0, r1, r2, r3);
    r1 = 0x06061603u;
    r5 = r0;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_0827539c(r0, r1, r2, r3);
    goto L08201754;
L08201bfe:
    r0 = 0x0830FCFEu;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FCFEu;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08201c18;
L08201c12:
    r0 = ext_08203060(r0, r1, r2, r3);
    goto L08201754;
L08201c18:
    r0 = 0x0830FCFCu;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FCFCu;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08201c32;
L08201c2c:
    r0 = ext_0820307c(r0, r1, r2, r3);
    goto L08201754;
L08201c32:
    r0 = 0x0830FD11u;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FD11u;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08201cac;
L08201c46:
    r1 = r0;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x0000000Cu;
    r0 = ext_08306678(r0, r1, r2, r3);
    r1 = r4;
    *(volatile uint16_t *)((_frame + 944)) = (uint16_t)r0;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000011u;
    r0 = ext_08306678(r0, r1, r2, r3);
    r1 = r4;
    *(volatile uint16_t *)((_frame + 946)) = (uint16_t)r0;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000016u;
    r0 = ext_08306678(r0, r1, r2, r3);
    r1 = r4;
    *(volatile uint16_t *)((_frame + 948)) = (uint16_t)r0;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x0000001Bu;
    r0 = ext_08306678(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 948));
    *(volatile uint16_t *)((_frame + 950)) = (uint16_t)r0;
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r3;
    r0 = r0 & 0xFFFFu;
    r3 = *(volatile uint16_t *)((_frame + 946));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
    r1 = 0x06061649u;
    r3 = *(volatile uint16_t *)((_frame + 944));
    r0 = 0x08338C50u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000028u;
    r0 = ext_08275004(r0, r1, r2, r3);
    goto L08201754;
L08201cac:
    r0 = 0x0830FD1Du;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FD1Du;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 != 0) goto L08201cdc;
L08201cbe:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000011u;
    r0 = ext_08306678(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 944)) = (uint8_t)r0;
    r1 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000028u;
    r0 = 0xFC10u;
    r0 = ext_0826c5e0(r0, r1, r2, r3);
    goto L08201746;
L08201cdc:
    r0 = 0x0830FD2Eu;
    r0 = ext_0820c22e(r0, r1, r2, r3);
    r1 = 0x0830FD2Eu;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08201750;
L08201cf4:
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r0;
    *(volatile uint16_t *)((_frame + 948)) = (uint16_t)r0;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08221d94(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08221b50(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000028u;
    r0 = ext_08221a10(r0, r1, r2, r3);
    r0 = ext_08221b9c(r0, r1, r2, r3);
    goto L08201754;
    return r0;
}
