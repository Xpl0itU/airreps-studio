/*
 * app_fn_082652f0 -- S865 stock function at 0x082652f0 (ledger extent 10 bytes).
 *
 * C conversion (Task DP, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (adjudicate_dp.py, 2026-12-15): standalone 'other' fragment per the Task DO census -- a complete mini-function at its ledger extent (10 bytes, 1 block). Standard 128-case seeded differential PASS; block coverage 1/1.
 * Callees are external symbols (ext_*), resolved by the link map.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082651f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_082652f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082652f0;
L082652f0:
    *(uint32_t *)(_frame + 1016) = r3;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_082651f4(r0, r1, r2, r3);
    r0 = 0x14208508u;
    r3 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
