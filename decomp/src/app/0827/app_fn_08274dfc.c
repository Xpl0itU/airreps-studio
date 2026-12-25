/*
 * app_fn_08274dfc -- S865 stock function at 0x08274DFC.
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
 * instruction stream (2 pointer-arg accesses, 2 arg fields, 2 global fields); 89 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 11/11 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08274dfc__08274dfc.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08274dfc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08274dfc;
L08274dfc:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r1 = 0x06044E92u;
    r0 = 0x0830F803u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r4 != 0) goto L08274e22;
L08274e12:
    r2 = 0x060D74EEu;
    r3 = 0x00000680u;
    r1 = r2 + 0x0000004Du;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08274e22:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    if (r5 != 0) goto L08274e5a;
L08274e26:
    r3 = 0x14241518u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r1 = 0x08273871u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 312));
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08274e44;
L08274e38:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    { uint64_t _s = (uint64_t)(r0) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0828380c(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11)) = (uint8_t)r5;
L08274e44:
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x14241538u;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08274e54:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08274e5a:
    r3 = 0xFC8Bu;
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r3;
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x08273C69u;
    *(volatile uint8_t *)((_frame + 994)) = (uint8_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + r3;
    *(volatile uint32_t *)((_frame + 995)) = (uint32_t)r4;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L08274eac;
L08274e7c:
    r6 = 0x14241518u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r1 = 0x08273871u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 312));
    r0 = ext_08281ef2(r0, r1, r2, r3);
    if (r0 == 0) goto L08274eac;
L08274e8c:
    r7 = 0x00000004u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 11)) = (uint8_t)r7;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r1;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 988));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 32)) = (uint8_t)r7;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6 + 0x00000021u;
    r0 = ext_08283798(r0, r1, r2, r3);
L08274eac:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08274e54;
    return r0;
}
