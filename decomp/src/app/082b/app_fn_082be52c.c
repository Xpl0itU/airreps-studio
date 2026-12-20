/*
 * app_fn_082be52c -- S865 stock function at 0x082BE52C.
 *
 * C conversion (Task FS, 2026-12-20) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FS run, 2026-12-20): byte ladder across GCC
 * 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0 (no byte-identical build); semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 30/30 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082be52c__082be52c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082be52c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082be52c;
L082be52c:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x142423D0u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r3 = (r3 & r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 49));
    }
    if (fZ) {
        r4 = r3;
    }
    if (!fZ) {
        r4 = (r4 & 0x00000001u);
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 21)) = (uint8_t)r4;
    r4 = (r2 & 0x00000002u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 49));
    }
    if (fZ) {
        r2 = r4;
    }
    if (!fZ) {
        r2 = (r2 >> 1) & 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 22)) = (uint8_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 23)) = (uint8_t)r2;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082be600;
L082be560:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 49));
    r2 = (r2 & 0x00000001u);
L082be568:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 24)) = (uint8_t)r2;
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082be604;
L082be56e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 49));
    r2 = (r2 >> 1) & 0x00000001u;
L082be576:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 25)) = (uint8_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 3));
    r2 = (r1 & 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 52));
    }
    if (fZ) {
        r5 = r2;
    }
    if (!fZ) {
        r5 = (r5 >> 1) & 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 26)) = (uint8_t)r5;
    if (r3 == 0) goto L082be608;
L082be58e:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 49));
    r5 = (r5 & 0x00000001u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082be5a2;
L082be598:
    if (r2 == 0) goto L082be60c;
L082be59a:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 52));
    r5 = (r5 >> 1) & 0x00000001u;
L082be5a2:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 27)) = (uint8_t)r5;
    if (r4 == 0) goto L082be610;
L082be5a6:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 49));
    r5 = (r5 & 0x00000002u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082be614;
L082be5b0:
    if (r2 == 0) goto L082be5ba;
L082be5b2:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 52));
    r2 = (r2 >> 1) & 0x00000001u;
L082be5ba:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 28)) = (uint8_t)r2;
    r2 = (r1 & 0x00000004u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 52));
    }
    if (fZ) {
        r1 = r2;
    }
    if (!fZ) {
        r1 = (r1 >> 2) & 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 29)) = (uint8_t)r1;
    if (r3 == 0) goto L082be5e4;
L082be5d0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 49));
    r3 = (r3 & 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082be5e4;
L082be5da:
    if (r2 == 0) goto L082be618;
L082be5dc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 52));
    r3 = (r3 >> 2) & 0x00000001u;
L082be5e4:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 30)) = (uint8_t)r3;
    if (r4 == 0) goto L082be61c;
L082be5e8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 49));
    r3 = (r3 & 0x00000002u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082be620;
L082be5f2:
    if (r2 == 0) goto L082be5fc;
L082be5f4:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 52));
    r2 = (r2 >> 2) & 0x00000001u;
L082be5fc:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 31)) = (uint8_t)r2;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082be600:
    r2 = r3;
    goto L082be568;
L082be604:
    r2 = r4;
    goto L082be576;
L082be608:
    r5 = r3;
    goto L082be5a2;
L082be60c:
    r5 = r2;
    goto L082be5a2;
L082be610:
    r2 = r4;
    goto L082be5ba;
L082be614:
    r2 = r5;
    goto L082be5ba;
L082be618:
    r3 = r2;
    goto L082be5e4;
L082be61c:
    r2 = r4;
    goto L082be5fc;
L082be620:
    r2 = r3;
    goto L082be5fc;
    return r0;
}
