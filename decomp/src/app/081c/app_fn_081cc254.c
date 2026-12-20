/*
 * app_fn_081cc254 -- S865 stock function at 0x081CC254.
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
 * coverage 14/14 (full). Steering: directed cases covered the blocks the standard sweep missed; every steered case strict-compared equal.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081cc254__081cc254.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc254(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081cc254;
L081cc254:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    r3 = (r3 & 0x0000007Fu);
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081cc27a;
L081cc25e:
    if (r3 == 0) goto L081cc276;
L081cc260:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081cc276;
L081cc266:
    switch (r3) {
    case 0: goto L081cc28c;
    case 1: goto L081cc29e;
    case 2: goto L081cc276;
    case 3: goto L081cc29a;
    case 4: goto L081cc276;
    case 5: goto L081cc276;
    case 6: goto L081cc276;
    case 7: goto L081cc272;
    default: return r0; }
L081cc272:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L081cc276:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L081cc27a:
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081cc2a2;
L081cc27e:
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081cc2a6;
L081cc282:
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000000u;
    }
    if (fZ) {
        r0 = 0x00000006u;
    }
    return r0;
L081cc28c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 40));
    _res = (r3 & 0x00000010u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000003u;
    }
    if (fZ) {
        r0 = 0x00000001u;
    }
    return r0;
L081cc29a:
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L081cc29e:
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L081cc2a2:
    r0 = 0x00000007u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L081cc2a6:
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
    return r0;
}
