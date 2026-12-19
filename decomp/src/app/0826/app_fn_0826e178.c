/*
 * app_fn_0826e178 -- S865 stock function at 0x0826e178.
 *
 * C conversion (Task FL, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FL run,
 * 2026-12-19): standard seeded differential PASS (128 cases)
 * under the ENV_MODEL declaration below; generic directed
 * corpora 111+64 compared, zero failures; bespoke formed
 * corpus 3 compared, zero failures; block coverage 12/12
 * (full).
 * Task FI2 left this record in the completion class: the
 * original completes on no seeded input, because
 * ext_082757a0's unmodelled return (the entry r0) makes
 * the processing loop at 0x0826e1a0 run far past the 4
 * formed array entries over unformed stack. The declared
 * environment model (verify_dz.ENV_MODEL) is the
 * enumeration's ordinary answer: ext_082757a0 returns 2
 * entries (the array stays zero-filled from the entry
 * memset) and the closing status query ext_0826dfa0
 * returns 0. The bespoke cases carry their own models:
 * count 0 + status 1 (the 0x0826e1ec arm), one entry
 * 0xFFFFFFDD (the -0x23 sentinel arm 0x0826e1d0), and
 * one entry 0x0000FF00 (r6 accumulates 0xFF23 > 0xff,
 * the overflow arm 0x0826e1ae).
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826df18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826dfa0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826e0f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082757a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_0826e178(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0826e178;
L0826e178:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r0 = ext_082757a0(r0, r1, r2, r3);
    r8 = 0x060D4F1Du;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    r4 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r6 = r5;
    r9 = r8 + 0x0000006Eu;
L0826e1a0:
    { int64_t _d = (int64_t)(r5) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r7)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826e1ba;
L0826e1a4:
    r0 = ext_0826dfa0(r0, r1, r2, r3);
    if (r0 != 0) goto L0826e1ec;
L0826e1aa:
    { int64_t _d = (int64_t)(r6) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x000000FFu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0826e1b4;
L0826e1ae:
    r0 = ext_0826df18(r0, r1, r2, r3);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826e1b4:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L0826e1ba:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    if (r0 != 0) goto L0826e1c8;
L0826e1be:
    r1 = 0x060D4F67u;
    r3 = 0x000000FEu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r8;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826e1c8:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r4 += 4;
    { uint64_t _s = (uint64_t)(r0) + (0x00000023u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000023u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (!fZ) goto L0826e1e0;
L0826e1d0:
    r1 = 0x060D4FD5u;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r0;
    r3 = 0x00000100u;
    r2 = r9;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 972));
L0826e1e0:
    r0 = ext_0826e0f8(r0, r1, r2, r3);
    r0 = r0 + r6;
    r6 = r0 & 0xFFFFu;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L0826e1a0;
L0826e1ec:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826e1b4;
    return r0;
}
