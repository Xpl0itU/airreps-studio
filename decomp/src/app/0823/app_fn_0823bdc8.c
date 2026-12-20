/*
 * app_fn_0823bdc8 -- S865 stock function at 0x0823BDC8.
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
 * coverage 4/4 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0823bdc8__0823bdc8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0823bdc8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0823bdc8;
L0823bdc8:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0)) + 4) = r3;
    if (r1 != 0) goto L0823be02;
L0823bdd0:
    r2 = 0x6A09E667u;
    r3 = 0xBB67AE85u;
    r12 = 0x3C6EF372u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) + 4) = r3;
    r3 = 0xA54FF53Au;
    r2 = 0x510E527Fu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16)) = r12;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0 + 16)) + 4) = r3;
    r3 = 0x9B05688Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0 + 24)) + 4) = r3;
    r3 = 0x1F83D9ABu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 32)) = (uint32_t)r3;
    r3 = r3 + 0x3D000000u;
    r3 = r3 - 0x00A30000u;
    r3 = r3 - 0x00000C92u;
L0823bdfa:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 36)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 104)) = (uint32_t)r1;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L0823be02:
    r3 = 0x367CD507u;
    r2 = 0xC1059ED8u;
    r12 = 0xF70E5939u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) + 4) = r3;
    r3 = r3 + 0xF9000000u;
    r3 = r3 + 0x00F40000u;
    r3 = r3 + 0x00000810u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16)) = (uint32_t)r3;
    r3 = 0xFFC00B31u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = r12;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0 + 20)) + 4) = r3;
    r3 = r3 + 0x68800000u;
    r3 = r3 + 0x00180000u;
    r3 = r3 + 0x000009E0u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 28)) = (uint32_t)r3;
    r3 = 0x64F98FA7u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 32)) = (uint32_t)r3;
    r3 = 0xBEFA4FA4u;
    goto L0823bdfa;
    return r0;
}
