/*
 * app_fn_081ec670 -- S865 CM4, span 666.
 *
 * Task FA2: full-chain PASS, converted under the
 * maintainer's 2026-12-18 dead-arm gate: all reachable
 * blocks covered (60/61) + zero failures across std
 * PASS (97 seeded cases, 97 completed), gen 148,
 * gen2 96 and bespoke 21 compared (HAND 21 in
 * verify_ej.py), and the 1 uncovered block proven
 * unreachable by a recorded invariant:
 *   0x081ec8ec -- the r1 != 2 exit of the field-chain
 *   at 0x081ec8be. Invariant: r1 at 0x081ec8be is
 *   always 2. r1 there is the [sp+0xc] byte reloaded
 *   at 0x081ec86a; the only entries to that chain pass
 *   the gate at 0x081ec852 ((byte - 1) <= 1, so the
 *   byte is 1 or 2) or the 0x081ec8a0/0x081ec8b4 route
 *   (byte == 4). At 0x081ec86a the values 1 and 4 both
 *   branch to 0x081ec876, leaving only 2 to reach
 *   0x081ec8be. The byte itself cannot change between
 *   0x081ec852 and 0x081ec86a: the function's own
 *   stores in that span never touch [sp+0xc], and the
 *   only calls are to ext_081ec5bc with buffers at
 *   sp+0xe / sp+0xd -- that callee's sole store is a
 *   forward byte copy from its buffer argument
 *   (strb [r0], #1 at 0x081ec600), so it never writes
 *   below its buffer. Hence the cmp at 0x081ec8be
 *   always matches and 0x081ec8ec can never execute.
 *   The arm is reproduced below as unreachable C,
 *   per the gate.
 * The context pointer and second out-pointer are
 * caller stack arguments, formed through the
 * frame-poke model (record in FP_RECORDS);
 * ext_081ebdcc / ext_081ec5bc are modelled with
 * per-occurrence register-relative writes forming
 * the frame structs their callers read back; the
 * three register-indirect calls ([ctx+0x14], node
 * +0x10, node +0x14) go through the FB indirect-call
 * model (formed pointers hold target|1). Class:
 * coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e2b94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ebdcc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ec5bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ec620(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f42d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_081ec670(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ec670;
L081ec670:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = *(volatile uint32_t *)((_frame + 1024));
    r4 = *(volatile uint32_t *)((uint8_t *)((_frame + 1024)) + 4);
    r7 = r0;
    r8 = r1;
    r9 = r2;
    r5 = r3;
    if (r4 != 0) goto L081ec692;
L081ec684:
    r1 = 0x06020F9Cu;
    r2 = 0x02A5u;
    r0 = r1 + 0x0000003Au;
    r0 = ext_08267e20(r0, r1, r2, r3);
L081ec692:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r2 = (r3 & 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ec6fe;
L081ec69a:
    r3 = (r3 | 0x00000002u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r3;
    *(volatile uint8_t *)((_frame + 952)) = (uint8_t)r2;
    r1 = r8;
    r2 = r9;
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r0 = ext_081ebdcc(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000010u;
    r0 = ext_081ec5bc(r0, r1, r2, r3);
    r2 = r9;
    r1 = r8;
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r10 = *(volatile uint8_t *)((_frame + 952));
    r0 = ext_081ebdcc(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 968));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x06021019u;
    r0 = 0x083393DCu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ec704;
L081ec6e6:
    *(volatile uint32_t *)((_frame + 936)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r4;
    r3 = r5;
    r2 = r9;
    r1 = r8;
    r0 = r7;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r11)(r0, r1, r2, r3);
    if (r0 != 0) goto L081ec704;
L081ec6f6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r3 = (r3 & ~0x00000002u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r3;
L081ec6fe:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ec704:
    r3 = (r10 & 0x000000EFu);
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)((_frame + 968));
    if (!fZ) goto L081ec812;
L081ec710:
    { int64_t _d = (int64_t)(r2) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000005u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081ec732;
L081ec714:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x0000001Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Eu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint32_t)r3;
    if ((!fC || fZ)) goto L081ec6f6;
L081ec724:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x06021065u;
    r0 = 0x083393DCu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L081ec6f6;
L081ec732:
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000010u;
    r0 = ext_081ec620(r0, r1, r2, r3);
    if (r0 != 0) goto L081ec74c;
L081ec73c:
    r1 = 0x060210ACu;
    r2 = 0x0276u;
    r0 = r1 + 0x0000003Au;
    r0 = ext_08267e20(r0, r1, r2, r3);
    goto L081ec6f6;
L081ec74c:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ec7f4;
L081ec754:
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ec7f4;
L081ec75e:
    r9 = r3;
L081ec760:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ec7c4;
L081ec766:
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ec7f4;
L081ec76c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ec7f4;
L081ec774:
    r3 = *(volatile uint16_t *)((_frame + 954));
    r10 = r3 + 0x00000004u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 20));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ec7f0;
L081ec784:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000010u;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L081ec78c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 968));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    }
    if ((fC && !fZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r0;
    }
    { int64_t _d = (int64_t)(r10) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r0)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r3 = r10 - r0;
    }
    if (!fC) {
        r3 = 0x00000000u;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r1 = 0x06021127u;
    r3 = r3 + r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)((_frame + 936)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 8));
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081ec7bc:
    r0 = 0x083393DCu;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081ec6f6;
L081ec7c4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 16));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000010u;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    if (r0 == 0) goto L081ec7e6;
L081ec7d2:
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ec7ec;
L081ec7d8:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 13));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 13));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r9 = r8;
    }
L081ec7e6:
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    goto L081ec760;
L081ec7ec:
    r9 = r8;
    goto L081ec7e6;
L081ec7f0:
    r0 = r8;
    goto L081ec78c;
L081ec7f4:
    r3 = *(volatile uint32_t *)((_frame + 960));
    r2 = *(volatile uint32_t *)((_frame + 968));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r2;
    { int64_t _d = (int64_t)(r1) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000000Au)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r1 = 0x0000000Au;
    }
    r2 = 0x0830EEB9u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = r1 & 0xFFFFu;
L081ec80c:
    r0 = ext_081f42d0(r0, r1, r2, r3);
    goto L081ec6f6;
L081ec812:
    r3 = r10 + 0xFFFFFFFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    if ((!fC || fZ)) goto L081ec824;
L081ec81e:
    { int64_t _d = (int64_t)(r10) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000004u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ec8f2;
L081ec824:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r3;
    r1 = 0x0830EECCu;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint8_t *)((_frame + 948)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000010u;
    *(volatile uint8_t *)((_frame + 949)) = (uint8_t)r3;
    *(volatile uint16_t *)((_frame + 950)) = (uint16_t)r3;
    r0 = ext_081e2b94(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ec8e2;
L081ec842:
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000000Cu;
    r0 = ext_081ec5bc(r0, r1, r2, r3);
    r2 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ec8e8;
L081ec852:
    r3 = *(volatile uint8_t *)((_frame + 948));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081ec8a0;
L081ec85c:
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000000Eu;
L081ec864:
    r0 = ext_081ec5bc(r0, r1, r2, r3);
    if (r0 == 0) goto L081ec8a4;
L081ec86a:
    r1 = *(volatile uint8_t *)((_frame + 948));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ec876;
L081ec872:
    { int64_t _d = (int64_t)(r1) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000004u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ec8be;
L081ec876:
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000000Du;
    r0 = ext_081ec5bc(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)((_frame + 949));
L081ec886:
    if (r0 == 0) goto L081ec8ee;
L081ec888:
    r3 = *(volatile uint8_t *)((_frame + 948));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ec8d2;
L081ec890:
    { uint64_t _s = (uint64_t)(r2) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
L081ec892:
    r2 = r2 & 0xFFFFu;
L081ec894:
    r3 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r2;
    goto L081ec8a8;
L081ec8a0:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ec8b4;
L081ec8a4:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081ec8a8:
    *(volatile uint32_t *)((_frame + 936)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r3;
    r1 = 0x0602119Eu;
    r3 = *(volatile uint32_t *)((_frame + 952));
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ec7bc;
L081ec8b4:
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000000Du;
    goto L081ec864;
L081ec8be:
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ec8ec;
L081ec8c2:
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000000Eu;
    r0 = ext_081ec5bc(r0, r1, r2, r3);
    r2 = *(volatile uint16_t *)((_frame + 950));
    goto L081ec886;
L081ec8d2:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ec8da;
L081ec8d6:
    { uint64_t _s = (uint64_t)(r2) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L081ec892;
L081ec8da:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ec894;
L081ec8de:
    { uint64_t _s = (uint64_t)(r2) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L081ec892;
L081ec8e2:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ec8a8;
L081ec8e8:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ec8a8;
    /* UNREACHABLE ARM -- block 0x081ec8ec: r1 at 0x081ec8be is always 2 (the 0x081ec852 gate admits only bytes 1/2, the 0x081ec8b4 route admits 4, and 1/4 branch away at 0x081ec86a), so the r1 != 2 exit can never fire (see header invariant). */
L081ec8ec:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081ec8ee:
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ec8a8;
L081ec8f2:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r3;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 4));
    r2 = 0x0830EED4u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    { int64_t _d = (int64_t)(r1) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000000Au)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r1 = 0x0000000Au;
    }
    r1 = r1 & 0xFFFFu;
    goto L081ec80c;
    return r0;
}
