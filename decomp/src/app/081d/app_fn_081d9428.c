/*
 * app_fn_081d9428 -- S865 stock function at 0x081d9428 (ledger extent 614 bytes).
 *
 * C conversion (Task DZ, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dz.py, 2026-12-15): span 614; standard seeded differential PASS (128 cases) under a declared environment model; generic directed corpora 37+32 compared, zero failures (reduced counts: generic register patterns mostly do not form valid dispatch states); bespoke corpus 40 hand-built dispatch cases, zero failures; block coverage 75/75. The function is a command-code dispatcher: each dispatch arm arms one of eight flag bytes in the struct at 0x1420A264 (+0x108..+0x10F) and polls it, calling the wait/yield callee 0x081d9250 every iteration; in the firmware the peer task clears the flag while this task waits, so under pure callee abstraction every dispatch case polls forever (the pre-DZ evidence: 1/128 standard cases completing, the a3 == 0 early exit only). Environment model, applied identically to original and candidate in every corpus and declared in the PASS text: each 0x081d9250 call clears all eight flag bytes (call_model abs_writes); the bespoke corpus also includes a delayed-clear case (1,000 yields before the clear) covering the poll loop's iteration-count reporting path. First gate modelled in the bespoke corpus: callee 0x081d6c00's return against 0x2615F selects the r6 = 1 arm set (command codes 0x2202/0x2402/0x2702).
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d6b70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d6c00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d9250(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d92f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e0cc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_081d9428(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d9428;
L081d9428:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r3;
    r4 = r0;
    r8 = r1;
    r9 = r2;
    r0 = ext_081d6c00(r0, r1, r2, r3);
    r3 = 0x0002615Fu;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d9498;
L081d943e:
    r3 = (r4 & ~0x00000100u);
    r1 = 0x2202u;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3 & 0xFFFFu;
    if (fZ) goto L081d945c;
L081d944c:
    r3 = 0x2402u;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d945c;
L081d9454:
    r3 = 0x2702u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d9498;
L081d945c:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    r0 = ext_081d6b70(r0, r1, r2, r3);
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d9466:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d95ec;
L081d946c:
    r3 = 0x0601u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x1420A264u;
    if ((fC && !fZ)) goto L081d9538;
L081d9476:
    { int64_t _d = (int64_t)(r4) - (0x00000600u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000600u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L081d9558;
L081d947c:
    { int64_t _d = (int64_t)(r4) - (0x00000028u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000028u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d95e0;
L081d9482:
    if ((fC && !fZ)) goto L081d949c;
L081d9484:
    { int64_t _d = (int64_t)(r4) - (0x00000027u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000027u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d95c6;
L081d948a:
    r3 = 0x14206D78u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint16_t)r4;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 264)) = (uint8_t)r3;
    r5 = 0x00000004u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d94be;
L081d9498:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d9466;
L081d949c:
    r3 = 0x0301u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d950e;
L081d94a4:
    { int64_t _d = (int64_t)(r4) - (0x00000300u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000300u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L081d9524;
L081d94aa:
    r3 = r4 - 0x00000200u;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d948a;
L081d94b2:
    r3 = 0x14206D78u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r4;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 267)) = (uint8_t)r3;
    r5 = 0x00000008u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d94be:
    r2 = r9;
    r1 = r8;
    r0 = r4;
    r0 = ext_081d92f8(r0, r1, r2, r3);
    if (r7 == 0) goto L081d9508;
L081d94ca:
    r7 = 0x1420A264u;
    r11 = 0x08339318u;
    r8 = 0x00000000u;
L081d94d4:
    { int64_t _d = (int64_t)(r5) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000004u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r8 & 0xFFFFu;
    if (!fZ) goto L081d95f0;
L081d94de:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 264));
L081d94e2:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d9638;
L081d94e8:
    if (r6 == 0) goto L081d94f6;
L081d94ea:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d6b70(r0, r1, r2, r3);
    r0 = ext_081d6c00(r0, r1, r2, r3);
L081d94f6:
    r3 = r8 & 0xFFFFu;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r1 = 0x0600DC8Du;
    r0 = 0x08339318u;
    r3 = r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d9508:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L081d950e:
    r3 = 0x0401u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d9532;
L081d9516:
    { int64_t _d = (int64_t)(r4) - (0x00000400u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000400u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L081d9524;
L081d951c:
    r3 = r4 - 0x00000308u;
L081d9520:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d948a;
L081d9524:
    r3 = 0x14206D78u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint16_t)r4;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 268)) = (uint8_t)r3;
    r5 = 0x00000010u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d94be;
L081d9532:
    r3 = r4 - 0x00000407u;
    goto L081d9520;
L081d9538:
    r3 = 0x0D05u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x14206D78u;
    if (fZ) goto L081d95d4;
L081d9542:
    if ((fC && !fZ)) goto L081d9578;
L081d9544:
    r3 = 0x0701u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d9564;
L081d954c:
    { int64_t _d = (int64_t)(r4) - (0x00000700u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000700u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L081d956c;
L081d9552:
    { int64_t _d = (int64_t)(r4) - (0x00000620u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000620u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d948a;
L081d9558:
    r3 = 0x14206D78u;
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint16_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 266)) = (uint8_t)r5;
    goto L081d94be;
L081d9564:
    r3 = r4 - 0x00000780u;
L081d9568:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d948a;
L081d956c:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 6)) = (uint16_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 265)) = (uint8_t)r3;
    r5 = 0x00000002u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d94be;
L081d9578:
    r3 = 0x2403u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d95a2;
L081d9580:
    r3 = 0x2401u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d9524;
L081d9588:
    r3 = 0x2203u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d959a;
L081d9590:
    r3 = 0x2201u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d94b2;
L081d9598:
    goto L081d948a;
L081d959a:
    r3 = r4 - 0x00002300u;
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L081d9520;
L081d95a2:
    r3 = 0x2703u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d95be;
L081d95aa:
    r3 = 0x2701u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d956c;
L081d95b2:
    r3 = r4 - 0x00002600u;
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081d9558;
L081d95bc:
    goto L081d948a;
L081d95be:
    r3 = r4 - 0x00002780u;
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L081d9568;
L081d95c6:
    r3 = 0x14206D78u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 10)) = (uint16_t)r4;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 269)) = (uint8_t)r3;
    r5 = 0x00000040u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d94be;
L081d95d4:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint16_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 270)) = (uint8_t)r3;
    r5 = 0x00000080u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d94be;
L081d95e0:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 271)) = (uint8_t)r3;
    r5 = 0x00000100u;
    goto L081d94be;
L081d95ec:
    r5 = r7;
    goto L081d94be;
L081d95f0:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d95fa;
L081d95f4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 265));
    goto L081d94e2;
L081d95fa:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d9604;
L081d95fe:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 266));
    goto L081d94e2;
L081d9604:
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d960e;
L081d9608:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 267));
    goto L081d94e2;
L081d960e:
    { int64_t _d = (int64_t)(r5) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000010u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d9618;
L081d9612:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 268));
    goto L081d94e2;
L081d9618:
    { int64_t _d = (int64_t)(r5) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000040u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d9622;
L081d961c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 269));
    goto L081d94e2;
L081d9622:
    { int64_t _d = (int64_t)(r5) - (0x00000080u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000080u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d962c;
L081d9626:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 270));
    goto L081d94e2;
L081d962c:
    { int64_t _d = (int64_t)(r5) - (0x00000100u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000100u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d9638;
L081d9632:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 271));
    goto L081d94e2;
L081d9638:
    r3 = 0x000003E8u;
    r9 = r3 ? (r10 / r3) : 0;
    r9 = r10 - r3 * r9;
    r9 = r9 & 0xFFFFu;
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d9684;
L081d964e:
    r3 = r8 & 0xFFFFu;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r1 = 0x0600DBDBu;
    r3 = r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r11;
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r10) - (0x000003E8u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x000003E8u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d9684;
L081d9666:
    r1 = 0x0600DC17u;
    r2 = r9;
    r0 = r11;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081e0cc4(r0, r1, r2, r3);
    if (r0 != 0) goto L081d9684;
L081d9676:
    r1 = 0x0600DC4Au;
    r2 = 0x050Eu;
    r0 = r1 + 0x00000041u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L081d9684:
    r0 = ext_081d9250(r0, r1, r2, r3);
    r8 = r8 + 0x00000001u;
    goto L081d94d4;
    return r0;
}
