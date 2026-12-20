/*
 * app_fn_081cc090 -- S865 stock function at 0x081CC090.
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
 * coverage 12/12 (full). Steering: directed cases covered the blocks the standard sweep missed; every steered case strict-compared equal.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081cc090__081cc090.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc090(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081cc090;
L081cc090:
    { int64_t _d = (int64_t)(r0) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000005u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081cc0a6;
L081cc094:
    switch (r0) {
    case 0: goto L081cc0b6;
    case 1: goto L081cc09e;
    case 2: goto L081cc0ba;
    case 3: goto L081cc0a8;
    case 4: goto L081cc0c2;
    case 5: goto L081cc0ae;
    default: return r0; }
L081cc09e:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081cc0a4:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1)) = (uint8_t)r3;
L081cc0a6:
    return r0;
L081cc0a8:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081cc0aa:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r3;
    goto L081cc0a4;
L081cc0ae:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081cc0b0:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081cc0a4;
L081cc0b6:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081cc0aa;
L081cc0ba:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081cc0a4;
L081cc0c2:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081cc0b0;
    return r0;
}
