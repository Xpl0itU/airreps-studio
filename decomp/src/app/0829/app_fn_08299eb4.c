/*
 * app_fn_08299eb4 -- S865 stock function at 0x08299EB4.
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
 * cwork/fp-band1/sim/fn_08299eb4__08299eb4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08299eb4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08299eb4;
L08299eb4:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0xB0010000u;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2452)) = (uint16_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2454)) = (uint8_t)r1;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2456)) = (uint16_t)r4;
    r2 = r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2458)) = (uint8_t)r1;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r2 + 6));
    r5 = *(volatile uint16_t *)(((uint8_t *)_ea));
    r2 = (uint32_t)_ea;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2460)) = (uint16_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2462)) = (uint8_t)r4;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2464)) = (uint16_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2466)) = (uint8_t)r2;
    r2 = r0;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r2 + 12));
    r5 = *(volatile uint16_t *)(((uint8_t *)_ea));
    r2 = (uint32_t)_ea;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2468)) = (uint16_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2470)) = (uint8_t)r4;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2472)) = (uint16_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2474)) = (uint8_t)r2;
    r2 = r0;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r2 + 18));
    r4 = *(volatile uint16_t *)(((uint8_t *)_ea));
    r2 = (uint32_t)_ea;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2476)) = (uint16_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2478)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 18));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2480)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 19));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2481)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2482)) = (uint8_t)r2;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
