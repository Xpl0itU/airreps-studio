/*
 * app_fn_082d4d18 -- S865 stock function at 0x082D4D18.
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
 * coverage 1/1 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082d4d18__082d4d18.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d4d18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d4d18;
L082d4d18:
    r3 = 0x04297350u;
    r2 = r3 + 0x0000013Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 316)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 316)) + 4) = r2;
    r2 = r3;
    r1 = r3 + 0x00000134u;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r2 + 228));
    *(volatile uint32_t *)(((uint8_t *)_ea)) = (uint32_t)r1;
    r2 = (uint32_t)_ea;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 268)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 268)) + 4) = r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 312)) = (uint32_t)r2;
    r2 = r3 + 0x0000010Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 232)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 308)) = (uint32_t)r2;
    return r0;
    return r0;
}
