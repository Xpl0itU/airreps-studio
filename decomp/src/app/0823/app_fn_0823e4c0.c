/*
 * app_fn_0823e4c0 -- S865 stock function at 0x0823e4c0.
 *
 * C conversion (Task FD, 2026-12-18) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FD run,
 * 2026-12-18): standard seeded differential PASS (128 cases);
 * generic directed corpora 148+96 compared, zero failures;
 * bespoke 43 compared, zero failures; block coverage 84/84.
 * The function is a record-apply routine: a descriptor
 * at [sp+0x54] over a 0x20-byte record at [sp+0xa8] is
 * filled by ext_08225ed0, a count word is written by
 * ext_081e2a78 through its r2 out-pointer, and the
 * record's fields gate the whole body ([rec+0] == 5,
 * [rec+1] == 0x5a, [rec+2] halfword + 4 == the count,
 * [rec+7] == ext_08225ed0's return, the type byte
 * [rec+6] dispatching the apply arms). Task FD formed
 * the record with a register-relative write on
 * ext_08225ed0 (offset -4 from its r0) and closed every
 * arm (HAND builder _cases_0823e4c0 in verify_ej.py):
 * the type dispatch (2/4/5 direct, the 0x0823e698 join
 * for the rest), the type-0x0c string-buffer build with
 * its [sp+0x7b] TBB suffix byte formed through
 * ext_081e63e0's output buffer, the type-0x10/0x11/0x0f
 * arms, and the second-phase dispatch opened by
 * ext_0823dff0 returning 0 (type 0x0c commit arm, the
 * type-0x13 checksum arm seeded 0xa4 and its
 * ext_08221a7c / ext_08221ab4 / count-classification
 * loops, the type-0x16 callee-select arm, and the
 * ext_0830a200 commit block).
 * Callees are external symbols (ext_*), resolved by the
 * link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e2a78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e479c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221a7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221ab4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221c60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08225ed0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823c764(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823decc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823dff0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823e438(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08244270(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082442c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08244344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08244350(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08244388(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082443c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825b4a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825cdb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08263b0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306348(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309280(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309ea0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a200(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_0823e4c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0823e4c0;
L0823e4c0:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r2 = 0x0000001Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000ACu;
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r4;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000020u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000A8u;
    *(volatile uint32_t *)((_frame + 804)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 764)) = (uint32_t)r4;
    r0 = ext_08225ed0(r0, r1, r2, r3);
    r6 = 0x14239FCCu;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r4;
    r1 = r4;
    r2 = 0x0000001Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000CCu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r2 = (uint32_t)(uintptr_t)(_frame + 720) + 0x0000002Cu;
    r1 = (uint32_t)(uintptr_t)(_frame + 720) + 0x00000054u;
    r0 = ext_081e2a78(r0, r1, r2, r3);
    r3 = 0x1423A026u;
    r4 = *(volatile uint16_t *)((_frame + 890));
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r5 = r0;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823e664;
L0823e512:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0823e514:
    *(volatile uint32_t *)((_frame + 748)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 748)) + 4) = r5;
    r3 = *(volatile uint32_t *)((_frame + 764));
    r1 = 0x0609F527u;
    r0 = 0x08338F0Cu;
    *(volatile uint32_t *)((_frame + 744)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 736)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 736)) + 4) = r3;
    r3 = *(volatile uint8_t *)((_frame + 896));
    *(volatile uint32_t *)((_frame + 732)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 895));
    *(volatile uint32_t *)((_frame + 728)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 894));
    *(volatile uint32_t *)((_frame + 724)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 889));
    *(volatile uint32_t *)((_frame + 720)) = (uint32_t)r3;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)((_frame + 888));
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 764));
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0823e7d4;
L0823e54e:
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e7d4;
L0823e554:
    r3 = *(volatile uint8_t *)((_frame + 888));
    r4 = 0x14207799u;
    r8 = r7 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7)) = (uint8_t)r8;
    if (!fZ) goto L0823e7d4;
L0823e568:
    r3 = *(volatile uint8_t *)((_frame + 889));
    { int64_t _d = (int64_t)(r3) - (0x0000005Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000005Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e7d4;
L0823e572:
    r3 = *(volatile uint8_t *)((_frame + 894));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823e7d4;
L0823e57c:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823e588;
L0823e580:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0823e698;
L0823e588:
    r1 = *(volatile uint8_t *)((_frame + 896));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0823e58e:
    r0 = *(volatile uint8_t *)((_frame + 893));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r0;
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000005u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r0;
    if ((fC && !fZ)) goto L0823e5a6;
L0823e59e:
    r0 = 0x083167D5u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r3));
    r0 = ext_0823decc(r0, r1, r2, r3);
L0823e5a6:
    r3 = *(volatile uint8_t *)((_frame + 895));
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e7d4;
L0823e5b0:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x00000064u;
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r5;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 894));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r3;
    r0 = r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7)) = (uint8_t)r8;
    r0 = ext_0823c764(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 893));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r0;
    { int64_t _d = (int64_t)(r3) - (0x00000021u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000021u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e732;
L0823e5da:
    r3 = *(volatile uint8_t *)((_frame + 894));
    { int64_t _d = (int64_t)(r3) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e732;
L0823e5e4:
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000ECu;
    *(volatile uint32_t *)((_frame + 812)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 812)) + 4) = r5;
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r5;
    *(volatile uint32_t *)((_frame + 796)) = (uint32_t)r5;
    *(volatile uint16_t *)((_frame + 800)) = (uint16_t)r5;
    *(volatile uint8_t *)((_frame + 802)) = (uint8_t)r5;
    *(volatile uint32_t *)((_frame + 780)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 784)) = (uint8_t)r5;
    *(volatile uint32_t *)((_frame + 788)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 792)) = (uint8_t)r5;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r5;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x0000007Cu;
    *(volatile uint32_t *)((_frame + 840)) = (uint32_t)r5;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x00000090u;
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r5;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r2 = 0x08316788u;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x5F52u;
    }
    if (!fZ) {
        r3 = 0x5F4Cu;
    }
    *(volatile uint16_t *)((_frame + 812)) = (uint16_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 720) + 0x0000005Eu;
L0823e63e:
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r2 + 1));
    r3 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r2 = (uint32_t)_ea;
    if (r3 != 0) goto L0823e69e;
L0823e644:
    r2 = (uint32_t)(uintptr_t)(_frame + 720) + 0x00000038u;
    r1 = (uint32_t)(uintptr_t)(_frame + 720) + 0x00000078u;
    r0 = 0xFB14u;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 843));
    { int64_t _d = (int64_t)(r3) - (0x000000AAu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000AAu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0823e82c;
L0823e65c:
    switch (r3) {
    case 0: goto L0823e6a8;
    case 1: goto L0823e7da;
    case 2: goto L0823e7e0;
    case 3: goto L0823e7e6;
    default: return r0; }
L0823e664:
    r3 = 0x14239FE8u;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823e512;
L0823e672:
    r0 = ext_08309ea0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 720)) = (uint32_t)r8;
    r2 = r0;
    r3 = r8;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    r0 = ext_08309850(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e512;
L0823e68c:
    r0 = 0x0609F4FBu;
    r0 = ext_081e479c(r0, r1, r2, r3);
    r3 = ~0x00000002u;
    goto L0823e514;
L0823e698:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    goto L0823e58e;
L0823e69e:
    { int64_t _d = (int64_t)(r3) - (0x0000005Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000005Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823e644;
L0823e6a2:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r3;
    r1 += 1;
    goto L0823e63e;
L0823e6a8:
    r3 = 0x5753u;
L0823e6ac:
    *(volatile uint16_t *)((_frame + 772)) = (uint16_t)r3;
    r0 = ext_08263b0c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x0000002Du;
    }
    if (!fZ) {
        r3 = 0x0000002Bu;
    }
    *(volatile uint8_t *)((_frame + 796)) = (uint8_t)r3;
    r3 = 0x0000004Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 797)) = (uint8_t)r3;
    r3 = 0x0000005Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 798)) = (uint8_t)r3;
    r0 = ext_0825cdb4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x0000002Du;
    }
    if (!fZ) {
        r3 = 0x0000002Bu;
    }
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    *(volatile uint8_t *)((_frame + 799)) = (uint8_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000C8u;
    r3 = 0x00000054u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 800)) = (uint8_t)r3;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 720) + 0x00000044u;
    r1 = (uint32_t)(uintptr_t)(_frame + 720) + 0x0000003Cu;
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x0000008Cu;
    r0 = ext_0823e438(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 720) + 0x00000034u;
    *(volatile uint32_t *)((_frame + 728)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 841));
    *(volatile uint32_t *)((_frame + 724)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 840));
    r1 = 0x08316794u;
    *(volatile uint32_t *)((_frame + 720)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 720) + 0x0000003Cu;
    r3 = (uint32_t)(uintptr_t)(_frame + 720) + 0x0000005Cu;
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000C8u;
    r0 = ext_08306348(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r1 = 0x083167A4u;
    *(volatile uint32_t *)((_frame + 720)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 720) + 0x00000044u;
    r3 = (uint32_t)(uintptr_t)(_frame + 720) + 0x0000004Cu;
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000E8u;
    r0 = ext_08306348(r0, r1, r2, r3);
    r2 = r0 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000010u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r2 = 0x00000010u;
    }
    r1 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000E8u;
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000D8u;
    r0 = ext_08309de0(r0, r1, r2, r3);
L0823e732:
    r3 = *(volatile uint8_t *)((_frame + 893));
    { int64_t _d = (int64_t)(r3) - (0x00000021u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000021u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e750;
L0823e73a:
    r3 = *(volatile uint8_t *)((_frame + 894));
    { int64_t _d = (int64_t)(r3) - (0x00000011u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000011u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e750;
L0823e742:
    r3 = 0x142313ADu;
    r2 = *(volatile uint8_t *)((_frame + 896));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r0 = ext_0825b4a4(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r0;
L0823e750:
    r3 = *(volatile uint8_t *)((_frame + 893));
    { int64_t _d = (int64_t)(r3) - (0x00000021u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000021u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e77a;
L0823e758:
    r3 = *(volatile uint8_t *)((_frame + 894));
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e77a;
L0823e760:
    r3 = *(volatile uint8_t *)((_frame + 896));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e832;
L0823e768:
    r0 = 0x00000064u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000014u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r3;
    r0 = ext_08244270(r0, r1, r2, r3);
    r0 = 0x00000258u;
    r0 = ext_082442c4(r0, r1, r2, r3);
L0823e77a:
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309280(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 894));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint16_t)r3;
    { int64_t _d = (int64_t)(r3) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e79e;
L0823e78e:
    r3 = 0x1423A002u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 != 0) goto L0823e79e;
L0823e794:
    r3 = *(volatile uint8_t *)((_frame + 896));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 16)) = (uint8_t)r3;
    r3 = 0x14239FDCu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = (uint32_t)r3;
L0823e79e:
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 804)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 804)) + 4) = r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x00000064u;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 821)) = (uint8_t)r3;
    r0 = ext_0823dff0(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823e83e;
L0823e7b6:
    r3 = r0;
    r1 = 0x0609F5E1u;
    r0 = 0x08338F0Cu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
L0823e7c2:
    r3 = *(volatile uint32_t *)((_frame + 768));
    *(volatile uint32_t *)((_frame + 724)) = (uint32_t)r5;
    *(volatile uint32_t *)((_frame + 720)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r1 = 0x0609F715u;
    r0 = 0x08338F0Cu;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L0823e7d4:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L0823e7da:
    r3 = 0x4241u;
    goto L0823e6ac;
L0823e7e0:
    r3 = 0x4655u;
    goto L0823e6ac;
L0823e7e6:
    r3 = 0x4254u;
    goto L0823e6ac;
L0823e82c:
    r3 = 0x4343u;
    goto L0823e6ac;
L0823e832:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e77a;
L0823e836:
    r0 = ext_08244344(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r0;
    goto L0823e77a;
L0823e83e:
    r3 = *(volatile uint8_t *)((_frame + 893));
    { int64_t _d = (int64_t)(r3) - (0x00000021u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000021u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e916;
L0823e846:
    r3 = *(volatile uint8_t *)((_frame + 894));
    { int64_t _d = (int64_t)(r3) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e87c;
L0823e84e:
    r7 = 0x00000024u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r7;
    r1 = r0;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000ECu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r7;
    r7 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000E8u;
    r1 = 0x14207799u;
    r3 = 0x00000028u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000C8u;
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000F0u;
    r0 = ext_08309de0(r0, r1, r2, r3);
L0823e878:
    *(volatile uint32_t *)((_frame + 804)) = (uint32_t)r7;
    goto L0823e916;
L0823e87c:
    { int64_t _d = (int64_t)(r3) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000013u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e9ba;
L0823e882:
    r3 = *(volatile uint8_t *)((_frame + 890));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e976;
L0823e88a:
    r8 = (uint32_t)(uintptr_t)(_frame + 720) + 0x00000078u;
    r0 = r8;
    r0 = ext_08221a7c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823e968;
L0823e898:
    r7 = (uint32_t)(uintptr_t)(_frame + 720) + 0x0000008Cu;
    r0 = r7;
    r0 = ext_08221ab4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823e968;
L0823e8a4:
    r2 = 0x00000011u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000ECu;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r5;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 895));
    { int64_t _d = (int64_t)(r3) - (0x0000005Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000005Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    *(volatile uint8_t *)((_frame + 812)) = (uint8_t)r3;
    r2 = r5;
    r1 = r5;
L0823e8c0:
    { int64_t _d = (int64_t)(r2) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000006u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e94e;
L0823e8c4:
    if (r1 == 0) goto L0823e8ca;
L0823e8c6:
    *(volatile uint8_t *)((_frame + 812)) = (uint8_t)r3;
L0823e8ca:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)((_frame + 812));
    r1 = r2;
L0823e8d2:
    { int64_t _d = (int64_t)(r2) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000006u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e95c;
L0823e8d6:
    if (r1 == 0) goto L0823e8dc;
L0823e8d8:
    *(volatile uint8_t *)((_frame + 812)) = (uint8_t)r3;
L0823e8dc:
    r3 = 0x00000015u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000E8u;
    r1 = 0x14207799u;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000F0u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000F6u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 720) + 0x0000005Cu;
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000FCu;
    r0 = ext_08309de0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 804)) = (uint32_t)r9;
L0823e916:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r3 = (uint32_t)(uintptr_t)(_frame + 720) + 0x00000030u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 720) + 0x00000054u;
    r0 = ext_0830a200(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823e7c2;
L0823e928:
    r3 = r0;
    r1 = 0x0609F6CFu;
    r0 = 0x08338F0Cu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint16_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = (uint32_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x00000064u;
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 821)) = (uint8_t)r3;
    r0 = ext_0823dff0(r0, r1, r2, r3);
    r5 = r0;
    goto L0823e7c2;
L0823e94e:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r2));
    r3 = r3 + r1;
    r3 = r3 & 0xFFu;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0823e8c0;
L0823e95c:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r2));
    r3 = r3 + r1;
    r3 = r3 & 0xFFu;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0823e8d2;
L0823e968:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0609F62Eu;
    r0 = 0x08338F0Cu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r2;
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L0823e916;
L0823e976:
    { int64_t _d = (int64_t)(r3) - (0x00000011u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000011u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e916;
L0823e97a:
    r2 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000AFu;
    r7 = 0x0000000Eu;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x000000A4u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0823e982:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r7 = (r7 & 0x000000FFu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e9a2;
L0823e98a:
    r2 = *(volatile uint8_t *)((_frame + 908));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e9ac;
L0823e992:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)((_frame + 895));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000B0u;
    r0 = ext_08221c60(r0, r1, r2, r3);
    goto L0823e916;
L0823e9a2:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 1;
    r3 = r3 + r1;
    r3 = r3 & 0xFFu;
    goto L0823e982;
L0823e9ac:
    r1 = 0x0609F679u;
    r0 = 0x08338F0Cu;
    r2 = r7;
    r0 = ext_08309e10(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r7;
    goto L0823e916;
L0823e9ba:
    { int64_t _d = (int64_t)(r3) - (0x00000016u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000016u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e916;
L0823e9be:
    r1 = r0;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r0;
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000ECu;
    r7 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000E8u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = 0x14207799u;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 896));
    if (r3 != 0) goto L0823e9f0;
L0823e9dc:
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000F0u;
    r0 = ext_08244350(r0, r1, r2, r3);
L0823e9e2:
    r3 = r0 + 0x00000008u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    *(volatile uint8_t *)((_frame + 954)) = (uint8_t)r0;
    goto L0823e878;
L0823e9f0:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e9fc;
L0823e9f4:
    r0 = (uint32_t)(uintptr_t)(_frame + 720) + 0x000000F0u;
    r0 = ext_082443c4(r0, r1, r2, r3);
    goto L0823e9e2;
L0823e9fc:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e916;
L0823ea00:
    r0 = ext_08244388(r0, r1, r2, r3);
    *(volatile uint8_t *)((_frame + 960)) = (uint8_t)r5;
    goto L0823e916;
    return r0;
}
