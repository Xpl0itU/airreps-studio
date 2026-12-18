/*
 * app_fn_082934ac -- S865 stock function at 0x082934ac (ledger extent 532 bytes).
 *
 * C conversion (Task EJ, 2026-12-16) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, 2026-12-16): span 532; standard seeded differential PASS (128 cases); generic directed corpora 148+96 compared, zero failures; bespoke corpus 22 hand-built cases, zero failures; block coverage 43/43. Task EA figure was 29/43. The function dispatches on byte [r1+6] of a formed message object (r1 -> scratch) with byte [r1+0xa] as sub-code; the bespoke corpus forms the object in scratch and sweeps: the TBB dispatch at 0x082934ec over sub-codes 1..13 (13 cases), sub-code 2 / 3 under type 0x10 (blocks 0x082935b6, 0x082935c6), type 0x20 with and without the second memcpy byte (blocks 0x082935fc, 0x0829361e, 0x08293624), and types 0x11, 0x40, 0x41. Two gates are LOCAL stack slots written by the entry memcpy callee (abstracted, writes nothing): the halfword at [sp+0xa] (== 1 for block 0x0829358c under type 0x50; == 0xb for block 0x08293670 under type 0x74) and the byte at [sp+0x14] (!= 0 for block 0x0829361e); both are formed through the frame-poke harness model (Task EI), declared per case in verify_ej.py.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281b58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08293248(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08293384(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_082934ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082934ac;
L082934ac:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r1;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r5 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Au;
    r0 = ext_08281b58(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r1 = 0x06033157u;
    r0 = 0x0830F7E3u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    { int64_t _d = (int64_t)(r3) - (0x00000031u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000031u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08293554;
L082934d2:
    r3 = *(volatile uint16_t *)((_frame + 978));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    r1 = 0x060330E0u;
    r0 = 0x0830F7E3u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Cu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082935de;
L082934ec:
    switch (r2) {
    case 0: goto L082934fe;
    case 1: goto L082934fe;
    case 2: goto L082934fe;
    case 3: goto L082934fe;
    case 4: goto L08293530;
    case 5: goto L082934fe;
    case 6: goto L082934fe;
    case 7: goto L082934fe;
    case 8: goto L082934fe;
    case 9: goto L082935de;
    case 10: goto L082934fe;
    case 11: goto L082934fe;
    case 12: goto L082934fe;
    default: return r0; }
L082934fe:
    { int64_t _d = (int64_t)(r3) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08293506;
L08293502:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08293512;
L08293506:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 66));
    r3 = (r3 >> 4) & 0x0000000Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 67)) = (uint8_t)r3;
L08293512:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)((_frame + 978));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r5;
    *(volatile uint16_t *)((_frame + 990)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r1;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
L08293528:
    r0 = 0x38000012u;
L0829352a:
    r0 = ext_081fd558(r0, r1, r2, r3);
    goto L082935be;
L08293530:
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r5;
    r5 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Cu;
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)((_frame + 978));
    *(volatile uint16_t *)((_frame + 990)) = (uint16_t)r3;
    r1 = r4 + 0x0000000Bu;
    r0 = r5;
    r0 = ext_08281b58(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08293528;
L08293554:
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829356c;
L08293558:
    r1 = 0x06033084u;
    r0 = 0x0830F7E3u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r5;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = 0x38000013u;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829352a;
L0829356c:
    { int64_t _d = (int64_t)(r3) - (0x00000050u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000050u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082935a0;
L08293570:
    r3 = *(volatile uint16_t *)((_frame + 978));
    r1 = 0x0603301Au;
    r0 = 0x0830F7E3u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 978));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829358c;
L08293586:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08293588:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    goto L08293668;
L0829358c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    r0 = 0x38000011u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r5;
    r3 = (r3 & 0x0000007Fu);
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829352a;
L082935a0:
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082935e2;
L082935a4:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    r1 = 0x06032FB3u;
    r0 = 0x0830F7E3u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082935c2;
L082935b6:
    r1 = r4;
    r0 = r5;
    r0 = ext_08293384(r0, r1, r2, r3);
L082935be:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082935c2:
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082935ce;
L082935c6:
    r0 = 0x38000015u;
    r2 = r5;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829352a;
L082935ce:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r1 = 0x06032F61u;
    r0 = 0x0830F7E3u;
    r3 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
L082935de:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08293588;
L082935e2:
    { int64_t _d = (int64_t)(r3) - (0x00000011u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000011u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082935f8;
L082935e6:
    r1 = 0x06032EF9u;
    r0 = 0x0830F7E3u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = 0x38000005u;
    r2 = r5;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829352a;
L082935f8:
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829362c;
L082935fc:
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r5;
    r5 = r4;
    r1 = 0x06032E92u;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r5 + 18));
    r3 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r5 = (uint32_t)_ea;
    r0 = 0x0830F7E3u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u;
    r0 = ext_08281b58(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 988));
    if (r3 == 0) goto L08293624;
L0829361e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19));
    *(volatile uint8_t *)((_frame + 989)) = (uint8_t)r3;
L08293624:
    r0 = 0x38000014u;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829352a;
L0829362c:
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08293642;
L08293630:
    r1 = 0x06032E2Fu;
    r0 = 0x0830F7E3u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = 0x38000016u;
    r2 = r5;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829352a;
L08293642:
    { int64_t _d = (int64_t)(r3) - (0x00000041u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000041u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08293658;
L08293646:
    r1 = 0x06032DCEu;
    r0 = 0x0830F7E3u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = 0x38000017u;
    r2 = r5;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829352a;
L08293658:
    { int64_t _d = (int64_t)(r3) - (0x00000074u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000074u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08293698;
L0829365c:
    r3 = *(volatile uint16_t *)((_frame + 978));
    { int64_t _d = (int64_t)(r3) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08293670;
L08293664:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000074u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08293668:
    r0 = r5;
    r0 = ext_08293248(r0, r1, r2, r3);
    goto L082935be;
L08293670:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x0000000Bu;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000018u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r5;
    r0 = ext_08281b58(r0, r1, r2, r3);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x00000013u;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000020u;
    r0 = ext_08281b58(r0, r1, r2, r3);
    r0 = 0x38000018u;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829352a;
L08293698:
    { int64_t _d = (int64_t)(r3) - (0x00000060u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000060u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082936b2;
L0829369c:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x0000000Au;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r5;
    r0 = ext_08281b58(r0, r1, r2, r3);
    r0 = 0x38000019u;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829352a;
L082936b2:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x06032D84u;
    r0 = 0x0830F7E3u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08293588;
    return r0;
}
