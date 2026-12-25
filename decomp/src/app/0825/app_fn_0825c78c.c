/*
 * app_fn_0825c78c -- S865 stock function at 0x0825C78C.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 1 global fields); 116 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 8/8 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0825c78c__0825c78c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e6474(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825b044(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825b144(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c6e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309090(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083096b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0825c78c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0825c78c;
L0825c78c:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r3;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x060B83E8u;
    r0 = 0x08339008u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x1423B2E8u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r1 == 0) goto L0825c7a6;
L0825c79e:
    r2 = 0x0000000Eu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0825c6e8(r0, r1, r2, r3);
L0825c7a6:
    r0 = 0xF203u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x0000000Cu;
    *(volatile uint16_t *)((_frame + 1010)) = (uint16_t)r0;
    *(volatile uint32_t *)((_frame + 1012)) = (uint32_t)r3;
    r0 = ext_081e6474(r0, r1, r2, r3);
    if (r0 != 0) goto L0825c802;
L0825c7ba:
    r0 = *(volatile uint32_t *)((_frame + 1012));
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_083096b0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0825c802;
L0825c7c6:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x0000000Au;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r0 = *(volatile uint16_t *)((_frame + 1010));
    r2 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x0000000Cu;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    if (r0 != 0) goto L0825c7fc;
L0825c7de:
    r3 = *(volatile uint32_t *)((_frame + 1012));
    r1 = 0x060B8424u;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)((_frame + 1010));
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 1012));
    r1 = r4;
    { uint64_t _s = (uint64_t)(r2) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = 0x00000007u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0825c6e8(r0, r1, r2, r3);
L0825c7fc:
    r0 = r4;
    r0 = ext_08309090(r0, r1, r2, r3);
L0825c802:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0825b044(r0, r1, r2, r3);
    r0 = ext_0825b144(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
