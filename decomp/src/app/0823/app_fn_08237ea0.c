/*
 * app_fn_08237ea0 -- S865 stock function at 0x08237EA0.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 5 global fields); 126 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 12/12 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08237ea0__08237ea0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083091b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083091e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08237ea0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08237ea0;
L08237ea0:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r2;
    r7 = r0;
    if ((fC && !fZ)) goto L08237eca;
L08237eae:
    r0 = ext_083091e0(r0, r1, r2, r3);
    r3 = 0x14235738u;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r8 = r3;
    if (r4 == 0) goto L08237ed2;
L08237eba:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 108));
    if (r2 == 0) goto L08237ed0;
L08237ec0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 216));
    if (r3 == 0) goto L08237efa;
L08237ec6:
    r0 = ext_083091b0(r0, r1, r2, r3);
L08237eca:
    r5 = 0xFFFFFFFFu;
    goto L08237ef2;
L08237ed0:
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08237ed2:
    r2 = 0x083155F4u;
    r3 = *(volatile uint32_t *)((_frame + 976));
    r9 = 0x00000018u;
    r9 = r9 * r7 + r2;
    r10 = r3 + 0x00000004u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 8));
    r0 = r10;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r2)(r0, r1, r2, r3);
    r5 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    if (r5 == 0) goto L08237efe;
L08237eee:
    r0 = ext_083091b0(r0, r1, r2, r3);
L08237ef2:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08237efa:
    r4 = 0x00000002u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08237ed2;
L08237efe:
    r2 = 0x0000006Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r2 * r4;
    r11 = r8 + r6;
    r1 = r5;
    r0 = r11;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r6)) = (uint8_t)r2;
    r1 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 1)) = (uint8_t)r7;
    r2 = 0x00000048u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r11 + 0x00000004u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = r6 + 0x00000068u;
    r1 = r6 + 0x00000064u;
    r2 = r2 + r8;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 4));
    r1 = r1 + r8;
    r0 = r10;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r6)(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r4;
    goto L08237eee;
    return r0;
}
