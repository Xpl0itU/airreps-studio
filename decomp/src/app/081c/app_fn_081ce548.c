/*
 * app_fn_081ce548 -- S865 stock function at 0x081CE548.
 *
 * C conversion (Task GT, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GT run, 2026-12-25): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 1/1 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081ce548__081ce548.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ce4a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ce50c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082623a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309b20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081ce548(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ce548;
L081ce548:
    *(uint32_t *)(_frame + 1016) = r3;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_082623a8(r0, r1, r2, r3);
    r0 = ext_081ce4a0(r0, r1, r2, r3);
    r0 = ext_081ce50c(r0, r1, r2, r3);
    r3 = 0xA00D0000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    r1 = 0x00000007u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 & ~0x0000000Fu) | ((r1 << 0) & 0x0000000Fu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 52));
    r1 = 0x1FCAu;
    r2 = (r2 & ~0x00003FFFu) | ((r1 << 0) & 0x00003FFFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 52)) = (uint32_t)r2;
    r3 = 0xA2060000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = (r2 | 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 & ~0x000001FFu) | ((r1 << 0) & 0x000001FFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r2 = (r2 & ~0xFF000000u) | ((r1 << 24) & 0xFF000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r1 = 0x0000005Au;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 & ~0x00FF0000u) | ((r1 << 16) & 0x00FF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 & ~0x0000FF00u) | ((r1 << 8) & 0x0000FF00u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r1 = 0x0000000Au;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 & ~0x00FF0000u) | ((r1 << 16) & 0x00FF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 32));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 32));
    r2 = r2 & 0xFFFFu;
    r2 = (r2 | 0x00000002u);
    r1 = (r1 & ~0x0000FFFFu) | ((r2 << 0) & 0x0000FFFFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 32)) = (uint32_t)r1;
    r3 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r1 = 0x00000064u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* OZ P1-L4 fix (ASM-AUDIT-P1K3 §2): stock exits by a
     * tail call to the log veneer 0x08309B20 after
     * pop {r3, lr}, with r0 = 0xFF, r1 = 0x64, r2 = the
     * last merged register value and r3 = the restored
     * entry a3. The twin set the arguments and plain-
     * returned; restore the tail call. */
    return ext_08309b20(r0, r1, r2, r3);
}
