/*
 * app_fn_0820a9b4 -- S865 stock function at 0x0820a9b4.
 *
 * C conversion (Task FB, 2026-12-18) -- promoted to C-semantic
 * under the no-assembly rule, under the maintainer's 2026-12-18
 * dead-arm gate. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, full chain, fresh Task FB run,
 * 2026-12-18): standard seeded differential PASS (128 cases); generic directed corpora 148+96 compared, zero failures; bespoke 16 compared, zero failures (CQ corpus 8 + Task EZ2 hand clones 6 + Task FB indirect-call cases 2); block coverage 53/54 reachable blocks, the 1 uncovered block proven dead (below). Blocks 0x0820ab48 / 0x0820ab96, the Task EZ2 named ceiling behind the indirect blx r7 callback at 0x0820ab32, are covered by the Task FB indirect-call model (verify_dz.INDIRECT_CALL; the cases declare the "indirect_call" key and the runner mechanism-checks each arrival).
 * Gate (maintainer decision, 2026-12-18): all REACHABLE blocks covered + zero failures on the full chain + each uncovered block proven unreachable by its recorded entry-state invariant + the C source reproduces those arms as unreachable code (e.g. guarded by a condition the invariant proves false, with the invariant cited in a comment). Behavioural equivalence argument: the arms never execute in the original; the candidate's reachable behaviour is fully differential-proven; the unreachable C exists for source completeness, not as a behavioural claim.
 * Dead arm (Task EZ2 invariant, adjudication-ez2.json): 0x0820ac84, annotated in place.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa5c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082093ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082094a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082095e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c178(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c17c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c180(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c18c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1a6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082219d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08274c3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08274c68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08274ccc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08274dfc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_0820a9b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0820a9b4;
L0820a9b4:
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
    r3 = 0x142329D0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r9 = r1;
    r6 = r2;
    if (!fC) goto L0820a9cc;
L0820a9ca:
    if (r0 != 0) goto L0820a9e0;
L0820a9cc:
    r1 = 0x0606DC9Eu;
    r0 = 0x08338CA4u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r6 = 0x00000004u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0820a9d8:
    r0 = r6;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0820a9e0:
    r3 = *(volatile uint32_t *)((_frame + 1024));
    if (r3 != 0) goto L0820a9f2;
L0820a9e4:
    r1 = 0x0606DD03u;
    r0 = 0x08338CA4u;
    r2 = r3;
    r0 = ext_08309260(r0, r1, r2, r3);
L0820a9ee:
    r6 = 0x00000005u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820a9d8;
L0820a9f2:
    r0 = ext_0820c178(r0, r1, r2, r3);
    r3 = 0x142329CCu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r0 = ext_081fa5c8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820aa16;
L0820aa04:
    r0 = ext_0820c17c(r0, r1, r2, r3);
    r1 = 0x0606DD46u;
    r0 = 0x08338CA4u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L0820aa12:
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820a9d8;
L0820aa16:
    r3 = 0x14232996u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820aa2e;
L0820aa1e:
    r1 = 0x0606DD9Du;
    r0 = 0x08338CA4u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L0820aa28:
    r0 = ext_0820c17c(r0, r1, r2, r3);
    goto L0820aa12;
L0820aa2e:
    r3 = ~0x00000033u;
    r2 = 0x00000034u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = (uint32_t)((int32_t)(int16_t)(r2 & 0xFFFFu) * (int32_t)(int16_t)(r5 & 0xFFFFu) + (int32_t)r3);
    r3 = *(volatile uint32_t *)((_frame + 924));
    r4 = r3 + r10;
    r3 = 0x142329ECu;
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 36));
    r8 = (r8 & 0x00000006u);
    _res = r8;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820aa72;
L0820aa4a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    _res = (r3 & 0x000000FDu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820aa5e;
L0820aa52:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = (r3 | 0x00000008u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 1024));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
L0820aa5e:
    r0 = ext_0820c17c(r0, r1, r2, r3);
    r1 = 0x0606DDF5u;
    r0 = 0x08338CA4u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r6 = 0x00000007u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820a9d8;
L0820aa72:
    r0 = ext_082093ec(r0, r1, r2, r3);
    if (r0 == 0) goto L0820aa9e;
L0820aa78:
    r1 = 0x0606DE53u;
    r0 = 0x08338CA4u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1024));
    r2 = r9;
    *(volatile uint32_t *)((_frame + 912)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 912)) + 4) = r3;
    r1 = r5;
    r3 = r6;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082095e8(r0, r1, r2, r3);
    r6 = r8;
    r0 = ext_0820c17c(r0, r1, r2, r3);
    goto L0820a9d8;
L0820aa9e:
    r3 = *(volatile uint32_t *)((_frame + 924));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r10));
    if (r3 == 0) goto L0820aac4;
L0820aaa6:
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820aaae;
L0820aaaa:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    if (r3 == 0) goto L0820aac4;
L0820aaae:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820ad24;
L0820aab6:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820ac5c;
L0820aabc:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820ac5c;
L0820aac4:
    r0 = ext_08274c3c(r0, r1, r2, r3);
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r0;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000018u;
    r0 = ext_0820c180(r0, r1, r2, r3);
    if (r7 != 0) goto L0820aae6;
L0820aad6:
    r1 = 0x0606DEB6u;
    r0 = 0x08338CA4u;
    r2 = r7;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0820c17c(r0, r1, r2, r3);
    goto L0820a9ee;
L0820aae6:
    r0 = r8;
    r0 = ext_0820c18c(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r0;
    r0 = r8;
    r0 = ext_0820c18c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 964));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r0;
    if (r3 == 0) goto L0820aafc;
L0820aafa:
    if (r0 != 0) goto L0820ab0e;
L0820aafc:
    r1 = 0x0606DF09u;
    r0 = 0x08338CA4u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r6 = 0x00000009u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820c17c(r0, r1, r2, r3);
    goto L0820a9d8;
L0820ab0e:
    r2 = r8 & 0xFFFFu;
    r0 = r3;
    *(volatile uint16_t *)((_frame + 960)) = (uint16_t)r2;
    *(volatile uint16_t *)((_frame + 972)) = (uint16_t)r2;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r8;
    r0 = ext_0820c180(r0, r1, r2, r3);
    r2 = r8;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)((_frame + 976));
    r0 = ext_0820c180(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000018u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r7)(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r0;
    r3 = r0;
    r1 = 0x0606DF5Au;
    r0 = 0x08338CA4u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = (r8 & 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820ab5e;
L0820ab48:
    r1 = 0x0606DF9Cu;
    r0 = 0x08338CA4u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 964));
    r0 = ext_0820c1a6(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 976));
    r0 = ext_0820c1a6(r0, r1, r2, r3);
    goto L0820aa28;
L0820ab5e:
    r3 = (r8 & 0x00000002u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)((_frame + 945));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000030u;
    }
    r0 = (r8 & 0x00000004u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x0000003Cu;
    }
    r11 = 0x00000000u;
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000018u;
    r1 = r9;
    r0 = r5;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        *(volatile uint8_t *)((_frame + 945)) = (uint8_t)r11;
    }
    if (fZ) {
        r11 = 0x00000001u;
    }
    r0 = ext_08274ccc(r0, r1, r2, r3);
    r8 = r0;
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820abc8;
L0820ab96:
    r1 = 0x0606DFFEu;
    r0 = 0x08338CA4u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 928)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 928)) + 4) = r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 928)) = (uint8_t)r3;
    *(volatile uint8_t *)((_frame + 929)) = (uint8_t)r5;
    r0 = ext_082219d8(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000012u;
    r0 = ext_0820c184(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000010u;
    r0 = ext_08274dfc(r0, r1, r2, r3);
L0820abc8:
    r1 = 0x0606E04Fu;
    r0 = 0x08338CA4u;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r8;
    r3 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820ac48;
L0820abde:
    r2 = 0x00000034u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = r4;
    r0 = ext_0820c180(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 924));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r10)) = (uint8_t)r5;
    r3 = *(volatile uint32_t *)((_frame + 1024));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r7;
    r0 = r4 + 0x00000010u;
    r0 = ext_0820c184(r0, r1, r2, r3);
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + r2;
    r0 = r4 + 0x00000016u;
    r0 = ext_0820c184(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 46)) = (uint8_t)r3;
    if (r6 == 0) goto L0820ac26;
L0820ac1a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 47)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 49)) = (uint8_t)r3;
L0820ac26:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = (r3 | 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r3;
L0820ac2e:
    r0 = *(volatile uint32_t *)((_frame + 964));
    r0 = ext_0820c1a6(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 976));
    r0 = ext_0820c1a6(r0, r1, r2, r3);
    r0 = r8;
L0820ac3c:
    r0 = ext_082094a0(r0, r1, r2, r3);
    r6 = r0;
    r0 = ext_0820c17c(r0, r1, r2, r3);
    goto L0820a9d8;
L0820ac48:
    r3 = *(volatile uint32_t *)((_frame + 924));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r10));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820ac2e;
L0820ac52:
    r2 = 0x00000034u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0820c180(r0, r1, r2, r3);
    goto L0820ac2e;
L0820ac5c:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820ad24;
L0820ac60:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820ac82;
L0820ac66:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r6 = 0x00000007u;
    }
    if (fZ) {
        r6 = 0x00000002u;
    }
L0820ac6e:
    r0 = ext_0820c17c(r0, r1, r2, r3);
    r1 = 0x0606E1E2u;
    r0 = 0x08338CA4u;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r6;
    r3 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0820a9d8;
L0820ac82:
    if (r7 == 0) goto L0820ace0;
/* UNREACHABLE ARM -- block 0x0820ac84
 * Invariant (Task EZ2, adjudication-ez2.json):
 * this arm needs r7 != 0 at 0x0820ac82, but
 * 0x0820ac82 requires [r4+3] == 2, while the
 * only r7 != 0 entry to 0x0820ac5c (via
 * 0x0820aac0) requires [r4+3] != 2 on the same
 * unmodified byte; the other entry (0x0820aab8)
 * requires r7 == 0 and takes the 0x0820ace0 arm
 * instead. The guard here (fall-through with
 * r7 != 0 under [r4+3] == 2) is a condition
 * the invariant proves false.
 Reproduced for source completeness under the maintainer's 2026-12-18 dead-arm decision; this arm never executes. */
L0820ac84:
    r1 = 0x0606E0A9u;
    r0 = 0x08338CA4u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r6 = 0x00000007u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820ac6e;
L0820ace0:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 936)) = (uint8_t)r3;
    if (r6 == 0) goto L0820acf4;
L0820ace8:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint16_t *)((_frame + 937)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    *(volatile uint8_t *)((_frame + 939)) = (uint8_t)r3;
L0820acf4:
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000018u;
    r0 = r5;
    r0 = ext_08274c68(r0, r1, r2, r3);
    r6 = r0;
    if (r0 == 0) goto L0820ad12;
L0820ad00:
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r0;
    r1 = 0x0606E10Bu;
    r0 = 0x08338CA4u;
    r3 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r6;
    goto L0820ac3c;
L0820ad12:
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000018u;
    r0 = r4 + 0x0000002Eu;
    r0 = ext_0820c184(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r3;
    goto L0820ac6e;
L0820ad24:
    r1 = 0x0606E170u;
    r0 = 0x08338CA4u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r6 = 0x0000000Au;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820ac6e;
    return r0;
}
