/*
 * app_fn_082c3988 -- S865 stock function at 0x082C3988. Not a census row: a Ghidra-only entry in the CM4 app segment, adjudicated as an out-of-census candidate.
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
 * (3 pointer-arg accesses, 1 arg fields, 2 global fields); 79 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 16/16 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082c3988__082c3988.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd25e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082c3988(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082c3988;
L082c3988:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r1;
    r1 = *(volatile uint16_t *)((_frame + 1032));
    r9 = *(volatile uint32_t *)((_frame + 1024));
    r8 = *(volatile uint32_t *)((uint8_t *)((_frame + 1024)) + 4);
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000048u;
    r4 = r0;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r6 = 0x00000018u;
    }
    if (!fZ) {
        r6 = 0x00000020u;
    }
    r0 = r2 + 0x00000010u;
    { uint64_t _s = (uint64_t)(r3) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r7 = r1;
L082c39ac:
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c39fe;
L082c39b0:
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0832FFBAu;
    r0 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000068u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = r9 + 0x00000006u;
    r2 = (uint32_t)(uintptr_t)(_frame + 872) + 0x0000006Cu;
L082c39c0:
    { int64_t _d = (int64_t)(r3) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r9)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c3a10;
L082c39c4:
    r3 = r8 + 0x00000006u;
    r2 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000072u;
L082c39cc:
    { int64_t _d = (int64_t)(r3) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r8)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c3a1a;
L082c39d0:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = r1 + r5;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000008u;
L082c39d8:
    r3 = r0 & 0xFFu;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L082c3a24;
L082c39de:
    r3 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000028u;
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r3;
    r1 = 0x00000030u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r6;
    r0 = r7;
    r0 = ext_081fd25e(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000037u;
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Fu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Fu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082c39f4:
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c3a2e;
L082c39f8:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L082c39fe:
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r0 + -1));
    r12 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r0 = (uint32_t)_ea;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r12;
    r1 += 1;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r3 + -1));
    r12 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r3 = (uint32_t)_ea;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 15)) = (uint8_t)r12;
    goto L082c39ac;
L082c3a10:
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r3 + -1));
    r1 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r3 = (uint32_t)_ea;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r1;
    r2 += 1;
    goto L082c39c0;
L082c3a1a:
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r3 + -1));
    r1 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r3 = (uint32_t)_ea;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r1;
    r2 += 1;
    goto L082c39cc;
L082c3a24:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += -1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r0)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L082c39d8;
L082c3a2e:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += -1;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r3 + 1));
    *(volatile uint8_t *)(((uint8_t *)_ea)) = (uint8_t)r1;
    r3 = (uint32_t)_ea;
    goto L082c39f4;
    return r0;
}
