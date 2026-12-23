/*
 * app_fn_0833dc80 -- S865 stock function at 0x0833DC80.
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
 * (0 pointer-arg accesses, 0 arg fields, 0 global fields); 35 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 10/10 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0833dc80__0833dc80.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833db58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833edd2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833fc50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083401c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0833dc80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0833dc80;
L0833dc80:
    *(uint32_t *)(_frame + 992) = r3;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r8 = lr_;
    r5 = r1;
    r7 = r2;
    r6 = r0;
    if (r0 == 0) goto L0833dcd6;
L0833dc8e:
    { uint64_t _p = (uint64_t)r0 * (uint64_t)r1; r3 = (uint32_t)_p; r9 = (uint32_t)(_p >> 32); }
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0833dcd6;
L0833dc98:
    r0 = r1 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (0x00000051u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000051u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0833dcd6;
L0833dca0:
    { uint64_t _s = (uint64_t)(r0) + (0x00000050u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000050u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0833fc50(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0833dccc;
L0833dcaa:
    r1 = r8;
    r0 = ext_0833edd2(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 70)) = (uint8_t)r9;
    if (r5 == 0) goto L0833dcd2;
L0833dcb6:
    r3 = r4 + 0x00000050u;
L0833dcba:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 60)) = r6;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 60)) + 4) = r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0833db58(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 76)) = (uint8_t)r7;
L0833dccc:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 992);
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L0833dcd2:
    r3 = r4;
    goto L0833dcba;
L0833dcd6:
    r1 = 0x060155E1u;
    r2 = 0x01B3u;
    r0 = r1 + 0x0000003Au;
    r0 = ext_083401c0(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0833dccc;
    return r0;
}
