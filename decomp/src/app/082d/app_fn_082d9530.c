/*
 * app_fn_082d9530 -- S865 stock function at 0x082D9530.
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
 * coverage 1/1 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082d9530__082d9530.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d9530(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d9530;
L082d9530:
    r3 = 0xB0010000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516));
    r2 &= ~0x00000001u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516));
    r2 &= ~0x00000002u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516));
    r2 &= ~0x00000004u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516));
    r2 = (r2 | 0x00000008u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516));
    r2 &= ~0x00000010u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516));
    r2 &= ~0x00000060u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516));
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 & ~0x00000700u) | ((r1 << 8) & 0x00000700u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516)) = (uint32_t)r2;
    r2 = 0x000000FFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 520)) = (uint8_t)r2;
    r2 = 0x0000008Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 521)) = (uint8_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 522));
    r2 &= ~0x0000003Fu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 522)) = (uint16_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 524));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 & ~0x00001F00u) | ((r1 << 8) & 0x00001F00u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 524)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 524));
    r2 = (r2 & ~0x00030000u) | ((r1 << 16) & 0x00030000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 524)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 524));
    r1 = 0x00000007u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 & ~0x0F000000u) | ((r1 << 24) & 0x0F000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 524)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 524));
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 & ~0xF0000000u) | ((r1 << 28) & 0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 524)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516));
    r2 = (r2 | 0x00000080u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516)) = (uint32_t)r2;
    r2 = 0x04298488u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 536)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 524));
    r1 = 0x00000028u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 & ~0x0000003Fu) | ((r1 << 0) & 0x0000003Fu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 524)) = (uint32_t)r2;
    r2 = 0x042900B4u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 552)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 556)) = (uint32_t)r2;
    return r0;
    return r0;
}
