/*
 * app_fn_082049b4 -- S865 stock function at 0x082049B4.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 8/8 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082049b4__082049b4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820474c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082047ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082049b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082049b4;
L082049b4:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x14232518u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r4 != 0) goto L082049ce;
L082049be:
    r0 = 0x08338C6Cu;
    r1 = 0x060647C4u;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
L082049ca:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L082049ce:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = 0x06064802u;
    r0 = 0x08338C6Cu;
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000094u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 856) + 0x0000000Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = (uint32_t)(uintptr_t)(_frame + 856) + 0x00000067u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x00000015u;
    r0 = (uint32_t)(uintptr_t)(_frame + 856) + 0x0000002Du;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x00000025u;
    r0 = (uint32_t)(uintptr_t)(_frame + 856) + 0x00000077u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    *(volatile uint8_t *)((_frame + 1011)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08204a3e;
L08204a1c:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08204a46;
L08204a20:
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x06064851u;
    r0 = 0x08338C6Cu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = r4;
    r0 = 0x14232518u;
    r0 = ext_0820c1c4(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08309e90(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082049ca;
L08204a3e:
    r0 = (uint32_t)(uintptr_t)(_frame + 856) + 0x0000000Cu;
    r0 = ext_0820474c(r0, r1, r2, r3);
    goto L08204a20;
L08204a46:
    r0 = (uint32_t)(uintptr_t)(_frame + 856) + 0x0000000Cu;
    r0 = ext_082047ec(r0, r1, r2, r3);
    goto L08204a20;
    return r0;
}
