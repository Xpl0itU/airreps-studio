/*
 * app_fn_08236f38 -- S865 stock function at 0x08236F38.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 3 global fields); 123 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 11/11 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08236f38__08236f38.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08226cd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08236e94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08236f04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08236f38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08236f38;
L08236f38:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x1423557Au;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r2;
    r7 = r1;
    r6 = r0;
    r0 = ext_08236e94(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = *(volatile uint32_t *)((_frame + 996));
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08236f68;
L08236f4e:
    r1 = 0x06099D1Au;
    r0 = 0x0833944Cu;
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    r0 = ext_08236f04(r0, r1, r2, r3);
    r4 = 0xFFFFFFFFu;
L08236f62:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08236f68:
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08226cd8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((fN == fV)) goto L08236f84;
L08236f72:
    r1 = 0x06099D6Fu;
    r0 = 0x0833944Cu;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
L08236f7e:
    r0 = ext_08236f04(r0, r1, r2, r3);
    goto L08236f62;
L08236f84:
    r1 = 0x06099DC8u;
    r0 = 0x0833944Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x14235584u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
L08236f94:
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08236f7e;
L08236f98:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 32));
    { uint64_t _s = (uint64_t)(r2) + (0x00000024u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000024u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if (r0 != 0) goto L08236fc6;
L08236fa0:
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r2)) = (uint8_t)r4;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000100u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = r1;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) + 4) = r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24)) = r6;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 24)) + 4) = r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 32)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = r3 + r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    goto L08236f7e;
L08236fc6:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L08236f94;
    return r0;
}
