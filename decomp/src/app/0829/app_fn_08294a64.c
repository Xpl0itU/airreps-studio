/*
 * app_fn_08294a64 -- S865 stock function at 0x08294A64.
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
 * cwork/fp-band1/sim/fn_08294a64__08294a64.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285ea8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082943e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08294a64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08294a64;
L08294a64:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0 - 0x0000001Cu;
    r4 = r0;
    r1 = 0x0602A368u;
    r0 = 0x0830F7C8u;
    r3 = r6;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r6 != 0) goto L08294a8e;
L08294a7e:
    r2 = 0x060E2AE5u;
    r3 = 0x02DAu;
    r1 = r2 + 0x0000004Eu;
    r0 = r6;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08294a8e:
    r0 = r6;
    r0 = ext_08285ea8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _res = (r3 & 0x00000002u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 984)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r5;
    *(volatile uint32_t *)((_frame + 992)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r5;
    r8 = r0;
    r7 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    if (fZ) goto L08294af6;
L08294aaa:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r7;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = 0x02E1u;
    r2 = 0x0832E1EFu;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r0 = r5;
    r0 = ext_082824b0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r5;
    r3 = (r3 & ~0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13)) = (uint8_t)r3;
L08294ace:
    r2 = (uint32_t)(uintptr_t)(_frame + 976);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    *(volatile uint32_t *)((_frame + 976)) = r8;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r7;
    r0 = ext_082943e8(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L08294ae2;
L08294ae0:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r0;
L08294ae2:
    r1 = 0x0602A331u;
    r0 = 0x0830F7C8u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08294af6:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_08283798(r0, r1, r2, r3);
    goto L08294ace;
    return r0;
}
