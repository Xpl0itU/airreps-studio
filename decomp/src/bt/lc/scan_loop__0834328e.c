/*
 * scan_loop__0834328e -- S865 stock function at 0x0834328e (ledger extent 16 bytes).
 *
 * C conversion (Task DZ, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dz.py, 2026-12-15): span 16; standard seeded differential PASS (128 cases) under a declared environment model; generic directed corpora 148+96 compared, zero failures; bespoke corpus 5 cases, zero failures; block coverage 4/4. The function is a delay loop: it snapshots the word at [r0+0x18] and spins until that word has advanced past r1. The word is a free-running counter owned by the environment (a timer); with static memory the elapsed count is identically zero and the loop never returns for any r1, which was this record's pre-DZ justified stay. Environment model, applied identically to original and candidate and declared in the PASS text: the word at [r0+0x18] advances by 1<<22 on every read (env_advance). The bespoke corpus includes step-1 cases (advance of exactly 1 per read for r1 in {0, 1, 5, 1000}), which pin the final counter value as an exact read-count check on the loop's trip count.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__0834328e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0834328e;
L0834328e:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08343292:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08343298;
L08343296:
    return r0;
L08343298:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L08343292;
    return r0;
}
