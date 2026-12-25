/*
 * app_fn_082dc5e8 -- S865 stock function at 0x082DC5E8.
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
 * instruction stream (31 pointer-arg accesses, 21 arg fields, 0 global fields); 45 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 15/15 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082dc5e8__082dc5e8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5ce(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309bb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082dc5e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082dc5e8;
L082dc5e8:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 44));
    r5 = r0;
    r4 = r1;
    if (r3 == 0) goto L082dc652;
L082dc5f8:
    r0 = 0x00000010u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5d8(r0, r1, r2, r3);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309bb0(r0, r1, r2, r3);
    r6 = r0;
    r2 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dc71c;
L082dc60e:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5ce(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 232)) = (uint32_t)r6;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 228)) = (uint8_t)r0;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 45));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 229)) = (uint8_t)r1;
    r1 = 0x0000001Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r2)) = (uint8_t)r1;
    { uint64_t _s = (uint64_t)(r6) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 46));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 50));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 10)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 54));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    r1 = 0x060CEA4Fu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 14)) = (uint16_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082dc64e:
    r0 = ext_081fd344(r0, r1, r2, r3);
L082dc652:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 58));
    if (r3 == 0) goto L082dc6c4;
L082dc658:
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5d8(r0, r1, r2, r3);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309bb0(r0, r1, r2, r3);
    r6 = r0;
    r2 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dc722;
L082dc66c:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5ce(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 240)) = (uint32_t)r6;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x0000001Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 236)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r3)) = (uint8_t)r1;
    { uint64_t _s = (uint64_t)(r6) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 59));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1)) = (uint8_t)r3;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2)) = (uint8_t)r1;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 61));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3)) = (uint8_t)r6;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 62));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint8_t)r7;
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 63));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5)) = (uint8_t)r12;
    lr_ = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 6)) = (uint16_t)lr_;
    r8 = lr_ & 0xFFFFu;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 988)) = r12;
    *(volatile uint32_t *)((uint8_t *)((_frame + 988)) + 4) = r8;
    *(volatile uint32_t *)((_frame + 980)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 980)) + 4) = r7;
    r1 = 0x060CEADFu;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L082dc6c4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 42));
    if (r3 == 0) goto L082dc732;
L082dc6ca:
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5d8(r0, r1, r2, r3);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309bb0(r0, r1, r2, r3);
    r6 = r0;
    r2 = r0;
    if (r0 == 0) goto L082dc72c;
L082dc6dc:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5ce(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 224)) = (uint32_t)r6;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 221)) = (uint8_t)r0;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 43));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 222)) = (uint8_t)r1;
    r1 = 0x0000001Du;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r2)) = (uint8_t)r1;
    { uint64_t _s = (uint64_t)(r6) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 38));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 39));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint8_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r1 = 0x060CEB7Fu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint16_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082dc712:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_081fd344(r0, r1, r2, r3);
L082dc71c:
    r1 = 0x060CEA91u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082dc64e;
L082dc722:
    r1 = 0x060CEB32u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    goto L082dc6c4;
L082dc72c:
    r1 = 0x060CEBC0u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082dc712;
L082dc732:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
