/*
 * lc_fn_08306904 -- S865 stock function at 0x08306904.
 *
 * C conversion (Task EZ, 2026-12-18) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, full chain, 2026-12-18): standard seeded differential PASS (128 cases); generic directed corpora 148+96 compared, zero failures; bespoke 5 compared, zero failures (2 prior synth cases + 3 hand cases); block coverage 39/39.
 * The record sat at 30/39 through Task EY: the residuals sat behind sscanf (ext_08306388) out-parameter formation -- the stubbed callee never writes its outs. Closed by hand formation in verify_ej.py (HAND 0x08306904): the consumed-length and validation halfwords are this function's own frame slots, formed through the frame-poke model; the %n out of the fifth sscanf call is formed through the call-model writes mechanism (at that call r6 holds the [sp+0x28] slot pointer on both sides), letting the post-cascade scan reach the '/' arm at 0x08306afc; block 0x08306bae is reached on the 0x08306a6a arm (r9 zeroed there) with the ext_08306788 out slot [sp+0x2c] frame-poked equal to the scan pointer. The faulting synth case shape removed by EY was not re-added.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb170(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306388(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083063fe(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306788(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830679c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083079c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083079d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309010(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309090(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t lc_fn_08306904(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08306904;
L08306904:
    r3 = 0x14208D8Cu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    goto L08306910;
L08306910:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r0;
    r0 = ext_083079d8(r0, r1, r2, r3);
    r1 = 0x083386F6u;
    r6 = 0x14247C28u;
    r5 = r0;
    r0 = r7;
    r0 = ext_083079c8(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0830694a;
L0830692c:
    r3 = 0x14247C30u;
    r2 = 0x083386F9u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    r3 = 0x14247C2Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    r3 = 0x14208DF0u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3)) + 4) = r2;
    r0 = ext_08309090(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r4;
L08306944:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0830694a:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306a10;
L08306950:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_08309090(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r7;
    r0 = ext_08309010(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306a1a;
L0830696a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = 0x14247C1Bu;
    r1 = 0x083386FDu;
    { int64_t _d = (int64_t)(r3) - (0x0000003Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = r4 + 0x00000001u;
    }
    r6 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000028u;
    r3 = r6;
    r0 = r4;
    r0 = ext_08306388(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L08306944;
L08306984:
    r3 = *(volatile uint32_t *)((_frame + 976));
    { uint64_t _s = (uint64_t)(r4) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    { int64_t _d = (int64_t)(r3) - (0x0000002Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000002Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306a22;
L0830698e:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r4 = 0xFFFFFFFFu;
L08306994:
    r10 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000020u;
    r11 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Eu;
    r8 = 0x00000000u;
    *(volatile uint32_t *)((_frame + 940)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 940)) + 4) = r10;
    r1 = 0x08338720u;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r6;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r11;
    r3 = r6;
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    r0 = r7;
    *(volatile uint16_t *)((_frame + 966)) = (uint16_t)r8;
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r8;
    r0 = ext_08306388(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r8)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L08306944;
L083069c2:
    r3 = *(volatile uint16_t *)((_frame + 966));
    r2 = *(volatile uint16_t *)((_frame + 968));
    r9 = 0x14247C10u;
    r1 = 0x0000003Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r1 * r3 + r2;
    r3 = *(volatile uint16_t *)((_frame + 964));
    r1 = 0x00000E10u;
    r3 = r1 * r3 + r2;
    r4 = r3 * r4;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 40)) = (uint32_t)r4;
    r4 = 0x14208DF0u;
    r3 = 0x14247C1Bu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 976));
    r1 = 0x083386FDu;
    r7 = r7 + r3;
    r2 = r9;
    r3 = r6;
    r0 = r7;
    r0 = ext_08306388(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r8)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L08306a2c;
L083069fe:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r3;
    r3 = 0x14247C30u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 40));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 = 0x14247C2Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r8;
    goto L08306944;
L08306a10:
    r0 = ext_081cb170(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306950;
L08306a18:
    goto L08306944;
L08306a1a:
    r1 = r4;
    r0 = ext_083063fe(r0, r1, r2, r3);
    goto L0830696a;
L08306a22:
    { int64_t _d = (int64_t)(r3) - (0x0000002Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000002Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r7 = r7 + 0x00000001u;
    }
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08306994;
L08306a2c:
    r3 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r9;
    { uint64_t _s = (uint64_t)(r7) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r3));
    { int64_t _d = (int64_t)(r3) - (0x0000002Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000002Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306b52;
L08306a3c:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r7 = 0xFFFFFFFFu;
L08306a42:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 964)) = (uint16_t)r3;
    *(volatile uint16_t *)((_frame + 966)) = (uint16_t)r3;
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 944)) = r10;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r6;
    *(volatile uint32_t *)((_frame + 936)) = r11;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r6;
    r1 = 0x08338720u;
    r3 = r6;
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    r0 = r4;
    r0 = ext_08306388(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L08306b5c;
L08306a6a:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 40));
    r7 = r7 - 0x00000E10u;
L08306a70:
    r3 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 80)) = (uint32_t)r7;
    r4 = r4 + r3;
    r7 = r5;
    r9 = 0x00000000u;
L08306a7c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x0000002Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000002Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = r4 + 0x00000001u;
    }
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r8) - (0x0000004Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x0000004Du)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306b80;
L08306a8e:
    r3 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000026u;
    *(volatile uint32_t *)((_frame + 940)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 940)) + 4) = r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000024u;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r1 = 0x0833870Cu;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r6;
    r3 = r6;
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000022u;
    r0 = r4;
    r0 = ext_08306388(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306944;
L08306ab0:
    r1 = *(volatile uint16_t *)((_frame + 970));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08306944;
L08306abc:
    r2 = *(volatile uint16_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08306944;
L08306ac8:
    r3 = *(volatile uint16_t *)((_frame + 974));
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08306944;
L08306ad2:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 12)) = r1;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r7 + 12)) + 4) = r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8)) = (uint8_t)r8;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 20)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 976));
    r8 = r4 + r3;
L08306ae2:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 964)) = (uint16_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 966)) = (uint16_t)r3;
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    { int64_t _d = (int64_t)(r3) - (0x0000002Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000002Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306b10;
L08306afc:
    *(volatile uint32_t *)((_frame + 944)) = r10;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r6;
    *(volatile uint32_t *)((_frame + 936)) = r11;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r6;
    r1 = 0x0833871Fu;
    r3 = r6;
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    r0 = r8;
    r0 = ext_08306388(r0, r1, r2, r3);
L08306b10:
    r3 = *(volatile uint16_t *)((_frame + 966));
    r2 = *(volatile uint16_t *)((_frame + 968));
    r1 = 0x0000003Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r1 * r3 + r2;
    r3 = *(volatile uint16_t *)((_frame + 964));
    r1 = 0x00000E10u;
    r3 = r1 * r3 + r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 24)) = (uint32_t)r3;
    r4 = *(volatile uint32_t *)((_frame + 976));
    { uint64_t _s = (uint64_t)(r7) + (0x00000028u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000028u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r4 = r4 + r8;
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08306b7a;
L08306b38:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_0830679c(r0, r1, r2, r3);
    r3 = 0x14247C30u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 40));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 80));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = 0x14247C2Cu;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000001u;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    goto L08306944;
L08306b52:
    { int64_t _d = (int64_t)(r3) - (0x0000002Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000002Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = r4 + 0x00000001u;
    }
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08306a42;
L08306b5c:
    r3 = *(volatile uint16_t *)((_frame + 966));
    r2 = *(volatile uint16_t *)((_frame + 968));
    r1 = 0x0000003Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r1 * r3 + r2;
    r3 = *(volatile uint16_t *)((_frame + 964));
    r1 = 0x00000E10u;
    r3 = r1 * r3 + r2;
    r7 = r3 * r7;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08306a70;
L08306b7a:
    r9 = 0x00000001u;
    goto L08306a7c;
L08306b80:
    { int64_t _d = (int64_t)(r8) - (0x0000004Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x0000004Au)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = r4 + 0x00000001u;
    }
    if (fZ) {
        r3 = r8;
    }
    if (!fZ) {
        r3 = 0x00000044u;
    }
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000002Cu;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r0 = ext_08306788(r0, r1, r2, r3);
    r8 = *(volatile uint32_t *)((_frame + 980));
    r3 = *(volatile uint32_t *)((_frame + 956));
    *(volatile uint16_t *)((_frame + 974)) = (uint16_t)r0;
    { int64_t _d = (int64_t)(r8) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r4)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306bd0;
L08306ba6:
    r3 = 0x0000004Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306bbe;
L08306bae:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint8_t)r3;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = r1;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12)) + 4) = r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint32_t)r9;
    goto L08306ae2;
L08306bbe:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 48)) = (uint8_t)r3;
    r2 = 0x0000000Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5 + 52)) + 4) = r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 60)) = (uint32_t)r3;
    goto L08306ae2;
L08306bd0:
    r0 = r0 & 0xFFFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8)) = (uint8_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 20)) = (uint32_t)r0;
    goto L08306ae2;
    return r0;
}
