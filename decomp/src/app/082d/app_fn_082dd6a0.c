/*
 * app_fn_082dd6a0 -- S865 stock function at 0x082DD6A0.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 28 global fields); 72 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 15/15 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082dd6a0__082dd6a0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082dd6a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082dd6a0;
L082dd6a0:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r8 = 0x060CF9DFu;
    r4 = 0x14245928u;
    r5 = 0x04028204u;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r8 - 0x000000B7u;
    r10 = r8 - 0x00000114u;
L082dd6b8:
    { int64_t _d = (int64_t)(r7) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000003u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082dd6c2;
L082dd6bc:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082dd6c2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    _res = (r3 & 0x00000009u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dd7b6;
L082dd6ca:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    if (r3 == 0) goto L082dd70c;
L082dd6d2:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r1 = 0x060CF846u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 10));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 50));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r2;
    { int64_t _d = (int64_t)(r6) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000005u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r2;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 & 0xFFu;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000028u;
    r0 = ext_082665c0(r0, r1, r2, r3);
L082dd70c:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 26));
    if (r1 == 0) goto L082dd74e;
L082dd710:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    if (r2 == 0) goto L082dd74e;
L082dd714:
    r11 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 136));
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082dd74e;
L082dd71e:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 30));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    *(volatile uint32_t *)((_frame + 952)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r0;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 34));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r2;
    { int64_t _d = (int64_t)(r6) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000005u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r10;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 & 0xFFu;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r11;
    r0 = r4 + 0x0000001Au;
    r0 = ext_082665c0(r0, r1, r2, r3);
L082dd74e:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 78));
    if (r2 == 0) goto L082dd79a;
L082dd754:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 72));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 70));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 68));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 96));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 92));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 88));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 84));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 80));
    { int64_t _d = (int64_t)(r6) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000005u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 944)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r1;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r3 = r3 & 0xFFu;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000044u;
    r0 = ext_082665c0(r0, r1, r2, r3);
L082dd79a:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 21));
    if (r2 == 0) goto L082dd7b6;
L082dd79e:
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r2;
    { int64_t _d = (int64_t)(r6) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000005u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r2;
    r3 = r3 & 0xFFu;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 21)) = (uint8_t)r3;
L082dd7b6:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000064u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000064u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r5 = r5 + 0x00000170u;
    goto L082dd6b8;
    return r0;
}
