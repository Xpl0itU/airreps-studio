/*
 * app_fn_0833dae8 -- S865 stock function at 0x0833DAE8.
 *
 * C conversion (Task GE, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GE run, 2026-12-22): the seeded flat-fill corpora
 * produced no comparable case for this record (the
 * original faults / never returns on flat inputs).
 * Formed-input generation (tools/ft_formed.py, with the
 * Task FW build fixes, the Task FY compare fixes and
 * Task FZ joint steering enabled): the input structure
 * was derived from the function's own instruction stream
 * (6 pointer-arg accesses, 4 arg fields, 0 global fields); 28 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 13/13 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0833dae8__0833dae8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833ccb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833cef8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833f2ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833f324(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0833dae8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0833dae8;
L0833dae8:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_0833f2ac(r0, r1, r2, r3);
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 69));
    r6 = r4 + 0x00000024u;
    r5 = (uint32_t)((int32_t)(r5 << 24) >> 24);
L0833dafa:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L0833db28;
L0833dafe:
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 69)) = (uint8_t)r3;
    r0 = ext_0833f324(r0, r1, r2, r3);
    r0 = ext_0833f2ac(r0, r1, r2, r3);
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 68));
    r6 = r4 + 0x00000010u;
    r5 = (uint32_t)((int32_t)(r5 << 24) >> 24);
L0833db16:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L0833db40;
L0833db1a:
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 68)) = (uint8_t)r3;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_0833f324(r0, r1, r2, r3);
L0833db28:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0833dafe;
L0833db2e:
    r0 = r6;
    r0 = ext_0833ccb4(r0, r1, r2, r3);
    if (r0 == 0) goto L0833db3a;
L0833db36:
    r0 = ext_0833cef8(r0, r1, r2, r3);
L0833db3a:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = (uint32_t)((int32_t)(r5 << 24) >> 24);
    goto L0833dafa;
L0833db40:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0833db1a;
L0833db46:
    r0 = r6;
    r0 = ext_0833ccb4(r0, r1, r2, r3);
    if (r0 == 0) goto L0833db52;
L0833db4e:
    r0 = ext_0833cef8(r0, r1, r2, r3);
L0833db52:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = (uint32_t)((int32_t)(r5 << 24) >> 24);
    goto L0833db16;
    return r0;
}
