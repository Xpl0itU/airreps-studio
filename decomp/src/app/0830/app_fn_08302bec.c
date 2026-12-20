/*
 * app_fn_08302bec -- S865 stock function at 0x08302BEC.
 *
 * C conversion (Task FR, 2026-12-20) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FR run, 2026-12-20): byte ladder across GCC
 * 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0 (no byte-identical build); semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 7/7 (full). Extent adjudication (Task FR): the census extent (112 B) overlaps the next census entry 0x08302bf2; the reachable-set evidence (gen_band recursive descent) shows one function closing over 112 B, with 0x08302bf2 an alternate entry inside the body — the proof ran over the adjudicated 112 B span. Pool-relocation class: the literal-pool word lies outside the census span; the faithful VMA runner's verdict decides (Task FQ conviction, ae2_probe pool retry).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08302bec__08302bec.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08302bec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08302bec;
L08302bec:
    r3 = 0x14247960u;
    r0 = 0x08338244u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = r2;
    r4 = r3;
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08302bfa:
    { int64_t _d = (int64_t)(r2) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Cu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 + 0x00000018u;
    if (!fZ) goto L08302c24;
L08302c02:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x14247840u;
    r0 = 0x14247960u;
    r2 = r1;
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08302c0c:
    { int64_t _d = (int64_t)(r1) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000000Cu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 + 0x00000018u;
    r0 = r0 + 0x00000018u;
    if (!fZ) goto L08302c40;
L08302c18:
    r3 = 0x14247A80u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r2;
    r3 = 0x00006400u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 60)) = (uint32_t)r3;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08302c24:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r0 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -12)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -20)) = r1;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + -20)) + 4) = r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -24)) = (uint8_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -8)) = (uint32_t)r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -4)) = (uint32_t)r6;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L08302bfa;
L08302c40:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + -4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -12)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -20)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + -20)) + 4) = r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -24)) = (uint8_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -8)) = (uint32_t)r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -4)) = (uint32_t)r6;
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L08302c0c;
    return r0;
}
