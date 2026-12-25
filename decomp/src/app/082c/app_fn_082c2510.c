/*
 * app_fn_082c2510 -- S865 stock function at 0x082C2510.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GJ run, 2026-12-23): the seeded flat-fill corpora
 * produced no comparable case for this record (the
 * original faults / never returns on flat inputs), or
 * left its coverage partial. Formed-input generation
 * (tools/ft_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (12 pointer-arg accesses, 3 arg fields, 2 global fields); 38 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 16/16 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082c2510__082c2510.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd370(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5ce(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd62(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c2220(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c22b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf614(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2854(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d287c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d487c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d48d6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082c2510(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082c2510;
L082c2510:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x14242DCCu;
    r8 = 0x060C82D0u;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r4 = r0;
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c2520:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r1 = r4;
    r0 = ext_082d2d38(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c2620;
L082c252c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082c2592;
L082c253e:
    switch (r3) {
    case 0: goto L082c2546;
    case 1: goto L082c2552;
    case 2: goto L082c2582;
    case 3: goto L082c25c8;
    default: return r0; }
L082c2546:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r7;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    goto L082c2520;
L082c2552:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf614(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r1;
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 996));
    r2 = r0;
    r0 = r5;
    r0 = ext_082c22b2(r0, r1, r2, r3);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5d8(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
L082c257e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    goto L082c2592;
L082c2582:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r2 = 0x0000002Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d2854(r0, r1, r2, r3);
    if (r0 != 0) goto L082c259a;
L082c2592:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c2594:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082c259a:
    r0 = ext_08309150(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5ce(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = 0x00000024u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r2)) = (uint8_t)r1;
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d11a0(r0, r1, r2, r3);
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd62(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    goto L082c257e;
L082c25c8:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000024u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c2592;
L082c25da:
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r4;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r1 = 0x00000016u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0;
    r0 = r5;
    r0 = ext_082c2220(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d487c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082c261c;
L082c2600:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000009u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r1;
    r0 = r2;
    r1 = 0x0605C245u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint8_t)r2;
    r0 = ext_081fd370(r0, r1, r2, r3);
    r1 = r4;
    r0 = 0x00000015u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d48d6(r0, r1, r2, r3);
L082c261c:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c2594;
L082c2620:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c2594;
    return r0;
}
