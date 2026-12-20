/*
 * app_fn_081de37c -- S865 stock function at 0x081DE37C.
 *
 * C conversion (Task FR, 2026-12-20) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FR run, 2026-12-20): byte ladder across GCC
 * 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0 (no byte-identical build); semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 7/7 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081de37c__081de37c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081de37c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081de37c;
L081de37c:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    if (r0 == 0) goto L081de3b8;
L081de380:
    r3 = 0xA2080000u;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 48));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 44));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 40));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36));
    r6 = (r6 & 0x0000007Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 6)) = (uint8_t)r6;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint16_t)r6;
    r6 = (r5 & 0x00000007u);
    r5 = (r5 >> 8) & 0x0000000Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint8_t)r5;
    r5 = (r4 & 0x0000001Fu);
    r4 = (r4 >> 8) & 0x0000001Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 3)) = (uint8_t)r4;
    r4 = (r3 >> 8) & 0x0000003Fu;
    r3 = (r3 & 0x0000003Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 5)) = (uint8_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
L081de3b8:
    if (r1 == 0) goto L081de3c8;
L081de3ba:
    r3 = 0xA2080000u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r3 = (r3 & 0x00000100u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r3;
L081de3c8:
    if (r2 == 0) goto L081de3d4;
L081de3ca:
    r3 = 0xA2080000u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r3 = (r3 & 0x0000007Fu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
L081de3d4:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
