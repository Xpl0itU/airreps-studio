/*
 * gap_le_event_post__08272404 - S865 CM4 image, flash 0x08272404.
 *
 * Converted from assembly to C under the no-assembly rule
 * (maintainer, 2026-12-14): accepted on behavioural equivalence
 * on the differential runner, not byte identity.
 *
 * Proof (Task DN, 2026-12-15; runner
 * decomp/cwork/tools/verify_dn.py, results
 * decomp/cwork/adjudication-dn.json):
 * 128-case VMA differential PASS; directed corpus 8/8 PASS over the literal-keyed dispatcher (both stored keys, the +0x1c07 and +0x3b key offsets, the gated global slot zero/nonzero, callee-return variants); block coverage 19/19.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827117c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281a7a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283290(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t gap_le_event_post__08272404(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08272404;
L08272404:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    r4 = r1;
    r5 = r3;
    r0 = 0x0830F803u;
    r3 = r1;
    r1 = 0x0604A69Bu;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r6 == 0) goto L0827244e;
L0827241a:
    r1 = 0x0604A656u;
    r0 = 0x0830F803u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r0 = ext_08283290(r0, r1, r2, r3);
    r2 = 0x060D62B6u;
    r3 = 0x000003D0u;
    r1 = r2 + 0x00000049u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x03FFFFF1u;
    r0 = 0x24000003u;
    *(volatile uint8_t *)((_frame + 1004)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
L08272446:
    r0 = ext_08272104(r0, r1, r2, r3);
L0827244a:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827244e:
    r0 = r5;
    r0 = ext_08281a7a(r0, r1, r2, r3);
    r3 = 0x0C00200Eu;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if (fZ) goto L082724c2;
L0827245c:
    if ((fC && !fZ)) goto L08272482;
L0827245e:
    r3 = 0x0C000406u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082724ca;
L08272464:
    r3 = r3 + 0x00001C00u;
    { uint64_t _s = (uint64_t)(r3) + (0x00000007u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000007u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08272496;
L0827246e:
    r2 = 0x060D631Fu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x03F2u;
    r1 = r2 + 0x00000049u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
    goto L0827244a;
L08272482:
    r3 = 0x0C002043u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08272496;
L08272488:
    { uint64_t _s = (uint64_t)(r3) + (0x0000003Bu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x0000003Bu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827246e;
L0827248e:
    r1 = r0;
    r2 = r6;
    r0 = 0x1000003Bu;
    goto L08272446;
L08272496:
    if (r5 == 0) goto L082724ba;
L08272498:
    r4 = 0x14241518u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 304));
    if (r1 == 0) goto L082724b2;
L082724a0:
    r3 = 0x03DFu;
    r2 = 0x0832C389u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 304)) = (uint32_t)r3;
L082724b2:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0827117c(r0, r1, r2, r3);
L082724ba:
    r0 = 0x10000009u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    goto L08272446;
L082724c2:
    r1 = r0;
    r2 = r6;
    r0 = 0x1000000Bu;
    goto L08272446;
L082724ca:
    r1 = r0;
    r2 = r6;
    r0 = 0x1000000Cu;
    goto L08272446;
    return r0;
}
