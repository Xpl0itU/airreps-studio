/*
 * app_fn_08287bc0 -- S865 stock function at 0x08287BC0.
 *
 * C conversion (Task FQ, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FQ run, 2026-12-19): byte ladder across GCC
 * 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0 (no byte-identical build); semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 6/6 (full). Pool-relocation class: the literal-pool word lies outside the census span; the faithful VMA runner's verdict decides (Task FQ conviction, ae2_probe pool retry).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08287bc0__08287bc0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08287bc0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08287bc0;
L08287bc0:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x142418C9u;
    r3 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
L08287bc8:
    if (r0 != 0) goto L08287bcc;
L08287bca:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08287bcc:
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    { int64_t _d = (int64_t)(r4) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r1)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08287bda;
L08287bd4:
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08287bca;
L08287bda:
    r0 = r2;
    goto L08287bc8;
    return r0;
}
