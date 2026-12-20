/*
 * app_fn_0835e978 -- S865 stock function at 0x0835E978.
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
 * coverage 5/5 (full). Pool-relocation class: the literal-pool word lies outside the census span; the faithful VMA runner's verdict decides (Task FQ conviction, ae2_probe pool retry).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0835e978__0835e978.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835e978(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0835e978;
L0835e978:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0xB0010000u;
L0835e97c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 268));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 272));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 268));
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 & 0xFFFFu;
    if (!fZ) goto L0835e97c;
L0835e98e:
    r0 = r0 + r3;
    r0 = r0 & 0xFFFFu;
    r3 = 0x09C3u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r0 = r0 - 0x000009C4u;
    }
    if ((fC && !fZ)) {
        r0 = r0 & 0xFFFFu;
    }
    if ((fC && !fZ)) {
        r2 = r2 + 0x00000004u;
    }
    if (r1 == 0) goto L0835e9a8;
L0835e9a4:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 4)) = (uint16_t)r0;
L0835e9a8:
    r3 = 0xB0010000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 804)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 808)) = (uint32_t)r0;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
