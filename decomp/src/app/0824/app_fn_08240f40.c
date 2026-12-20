/*
 * app_fn_08240f40 -- S865 stock function at 0x08240F40.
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
 * cwork/fp-band1/sim/fn_08240f40__08240f40.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08240f40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08240f40;
L08240f40:
    r2 = 0x1423A4A2u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r2 = 0x1423A4ACu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r2 = 0x1423A4BCu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r2 = 0x1423A4AEu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r2 = 0x1423A494u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r2 = 0x1423A4B7u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r2 = 0x1423A4ADu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r2 = 0x1423A498u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r2 = 0x1423A4B8u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r2 = 0x1423A43Eu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r2 = 0x1423A4A0u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r2 = 0x1423A4A1u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r2 = 0x1423A4AAu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r2 = 0x1423A4B2u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
    r2 = 0x1423A43Cu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
    r2 = 0x1423A49Au;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
    r2 = 0x1423A49Cu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
    r2 = 0x1423A4A8u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
    r2 = 0x1423A496u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
    r2 = 0x1423A4A4u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
    r2 = 0x1423A4A6u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
    r2 = 0x1423A4C0u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
    r2 = 0x1423A4BAu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
    r2 = 0x1423A4ABu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    return r0;
    return r0;
}
