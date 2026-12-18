/*
 * app_fn_082709d4 -- S865 stock function at 0x082709d4 (ledger extent 52 bytes).
 *
 * C conversion (Task DQ, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (adjudicate_dq.py, 2026-12-15): prologue-scan unit adjudicated whole at span 84 (unit start 0x082709d4, covering fragment(s) 0x08270a10): standard 128-case seeded differential PASS, generic directed corpora 244 compared, zero failures, block coverage 6/6.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082706c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_082709d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082709d4;
L082709d4:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r1;
    r4 = r0;
    if (r0 == 0) goto L082709de;
L082709dc:
    if (r1 != 0) goto L082709ec;
L082709de:
    r2 = 0x060D5338u;
    r3 = 0x0000005Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Cu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082709ec:
    r0 = r5;
    r0 = ext_082706c4(r0, r1, r2, r3);
    r1 = r0;
    if (r0 == 0) goto L08270a04;
L082709f6:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 36));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 10)) = (uint16_t)r3;
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L08270a04:
    r0 = 0x03FFFFF1u;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
