/*
 * app_fn_08291764 -- S865 stock function at 0x08291764 (ledger extent 42 bytes).
 *
 * C conversion (Task DQ, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (adjudicate_dq.py, 2026-12-15): prologue-scan unit adjudicated whole at span 62 (unit start 0x08291764, covering fragment(s) 0x0829179c): standard 128-case seeded differential PASS, generic directed corpora 244 compared, zero failures, block coverage 1/1.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_08291764(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08291764;
L08291764:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1));
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r3;
    r4 = r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x06033D2Bu;
    r0 = 0x0830F7E3u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x142087A0u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r2 = (r2 & ~0x00000001u) | ((r1 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r2;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
