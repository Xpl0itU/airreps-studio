/*
 * app_fn_0826f93c -- S865 stock function at 0x0826F93C.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GJ run, 2026-12-23): the seeded flat-fill corpora
 * produced no comparable case for this record (the
 * original faults / never returns on flat inputs), or
 * left its coverage partial. Formed-input generation
 * (tools/ft_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (5 pointer-arg accesses, 4 arg fields, 1 global fields); 21 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 6/6 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0826f93c__0826f93c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826e720(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0826f93c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0826f93c;
L0826f93c:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x14241518u;
    r5 = r1;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 300));
    *(volatile uint16_t *)((_frame + 1006)) = (uint16_t)r3;
    r4 = r0;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    *(volatile uint16_t *)((_frame + 1004)) = (uint16_t)r0;
    *(volatile uint8_t *)((_frame + 1000)) = (uint8_t)r1;
    *(volatile uint16_t *)((_frame + 1001)) = (uint16_t)r3;
    if (fZ) goto L0826f972;
L0826f964:
    r2 = 0x060D51E3u;
    r3 = 0x000001C2u;
    r1 = r2 + 0x00000049u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826f972:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 63));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826f9c4;
L0826f97a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r1 = *(volatile uint16_t *)((_frame + 1001));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint16_t *)((_frame + 1004)) = (uint16_t)r0;
    r2 = r3 & 0xFFFFu;
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        *(volatile uint16_t *)((_frame + 1001)) = (uint16_t)r3;
    }
    r3 = *(volatile uint16_t *)((_frame + 1001));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 61)) = (uint16_t)r3;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 1006)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r5;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 57));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000008u;
    r0 = ext_0826e720(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    r4 = r0;
    r1 = r5;
    r0 = 0x20000100u;
    r0 = ext_081fd558(r0, r1, r2, r3);
L0826f9be:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0826f9c4:
    r4 = 0x1C000006u;
    goto L0826f9be;
    return r0;
}
