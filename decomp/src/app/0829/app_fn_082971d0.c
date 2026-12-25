/*
 * app_fn_082971d0 -- S865 stock function at 0x082971D0.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 0 global fields); 107 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 10/10 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082971d0__082971d0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829679c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08297070(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082971d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082971d0;
L082971d0:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x000C0301u;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 968);
    r0 = ext_08297070(r0, r1, r2, r3);
    if (r0 != 0) goto L08297248;
L082971e2:
    r2 = 0x0832E6A2u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r3 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000004u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4) = r1;
    r3 += 8;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r2;
    r0 = ext_0829679c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08297204;
L082971f8:
    r2 = 0x060E3EE6u;
    r3 = 0x000000EEu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000054u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08297204:
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000004u;
    r0 = r4;
    r0 = ext_08283808(r0, r1, r2, r3);
    if (r0 == 0) goto L08297258;
L08297210:
    r3 = 0x0832E69Eu;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r7 = r3 + 0x00000008u;
    r6 = r2;
L0829721a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r5 = r2;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 4) = r1;
    r5 += 8;
    { uint64_t _s = (uint64_t)(r3) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r5;
    if (!fZ) goto L0829721a;
L0829722a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r0;
    r1 = r4;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint16_t)r3;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = 0x0000000Eu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_08297070(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0829724c;
L08297248:
    r0 = 0x03FFFFF1u;
    goto L08297258;
L0829724c:
    r2 = r0;
    r1 = 0x0604F241u;
    r0 = 0x0830F84Du;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = r4;
L08297258:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
