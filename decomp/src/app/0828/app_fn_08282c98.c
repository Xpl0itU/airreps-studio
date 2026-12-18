/*
 * app_fn_08282c98 -- S865 stock function at 0x08282c98 (ledger extent 18 bytes).
 *
 * C conversion (Task DR, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dr.py, 2026-12-15): unit adjudicated whole at span 28 (unit start 0x08282c98): standard 128-case seeded differential PASS, generic directed corpora 244 compared zero failures, bespoke corpus zero failures (true entry identified (the recorded enclosure 0x08281b94 was wrong; standalone accessor entry)); block coverage 3/3.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_08282c98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08282c98;
L08282c98:
    *(uint32_t *)(_frame + 1016) = r3;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = r0;
    r1 = 0x08282B41u;
    r0 = 0x142418BAu;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    if (r0 == 0) goto L08282ca8;
L08282ca6:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
L08282ca8:
    r3 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
