/*
 * app_fn_082dfa20 -- S865 stock function at 0x082DFA20.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GJ run, 2026-12-23): the seeded flat-fill corpora
 * produced no comparable case for this record (the
 * original faults / never returns on flat inputs), or
 * left its coverage partial. Formed-input generation
 * (tools/ft_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 12 global fields); 152 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 25/25 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082dfa20__082dfa20.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e52f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083092c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309790(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309d30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a0a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082dfa20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082dfa20;
L082dfa20:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x04025B98u;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 340));
    r5 = (r5 & 0x00000010u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082dfa54;
L082dfa30:
    r8 = 0x04026BA6u;
    r6 = r4;
    r7 = 0x00000003u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082dfa38:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r7 = (r7 & 0x000000FFu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082dface;
L082dfa40:
    r5 = 0x04025E80u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    if (r0 == 0) goto L082dfa4c;
L082dfa46:
    r0 = ext_08309790(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint32_t)r7;
L082dfa4c:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 782)) = (uint8_t)r3;
    goto L082dfac4;
L082dfa54:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 772));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082dfa6a;
L082dfa5e:
    r1 = 0x08331515u;
    r0 = 0x0832E881u;
    r2 = 0x0D45u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082dfa6a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 772));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 764));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082dfaa0;
L082dfa76:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 781)) = (uint8_t)r3;
    if (r5 == 0) goto L082dfa8e;
L082dfa7e:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 764)) = (uint32_t)r3;
L082dfa8a:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082dfa8e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dfa8a;
L082dfa96:
    r0 = ext_08309150(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684)) = (uint32_t)r5;
    goto L082dfa8a;
L082dfaa0:
    if (r5 == 0) goto L082dfaae;
L082dfaa2:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 764)) = (uint32_t)r3;
L082dfaae:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 556));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309d30(r0, r1, r2, r3);
    if (r0 == 0) goto L082dfac2;
L082dfabe:
    r0 = ext_082e52f0(r0, r1, r2, r3);
L082dfac2:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082dfac4:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 785)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 772)) = (uint8_t)r3;
    goto L082dfa8a;
L082dface:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 748));
    if (r3 == 0) goto L082dfafc;
L082dfad4:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 152));
    if (r0 == 0) goto L082dfaf0;
L082dfada:
    r0 = ext_083092c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 748));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 152)) = (uint32_t)r5;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8)) = (uint8_t)r3;
L082dfaf0:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 748));
    r0 = ext_0830a0a0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 748)) = (uint32_t)r5;
L082dfafc:
    { uint64_t _s = (uint64_t)(r6) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L082dfa38;
    return r0;
}
