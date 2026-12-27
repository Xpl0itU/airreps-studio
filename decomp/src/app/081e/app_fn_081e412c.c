/*
 * app_fn_081E412C -- S865 stock function at 0x081E412C.
 *
 * C conversion (Task HM, 2026-12-27) -- promoted to
 * C-semantic under the no-assembly rule. Acceptance is
 * behavioural equivalence on the emulator differential
 * runner, NOT byte identity.
 * Proof (ae2_probe VMA runner via the wired ae2run
 * daemon, formed-input cases, fresh Task HM run,
 * 2026-12-27): 81 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 8/8 (full).
 * Mechanism: Task HM item 4: under the fuller block-map callees declaration the record's previously undeclared callees are declared to both runners and the formed cases close.
 * Candidate generated locally by tools/gen_band.py
 * (sim backend); source of record for the proof is
 * cwork/fp-band1/sim/fn_081e412c__081e412c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e3044(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e412c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e412c;
L081e412c:
    { int64_t _d = (int64_t)(r1) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000006u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r0 = r2;
    { int64_t _d = (int64_t)(r1) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000009u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081e4180;
L081e413a:
    switch (r1) {
    case 0: goto L081e4184;
    case 1: goto L081e4180;
    case 2: goto L081e4158;
    case 3: goto L081e4180;
    case 4: goto L081e4180;
    case 5: goto L081e4180;
    case 6: goto L081e4180;
    case 7: goto L081e4180;
    case 8: goto L081e4148;
    case 9: goto L081e4152;
    default: return r0; }
L081e4148:
    r3 = 0x14230098u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0)) = (uint16_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r3;
L081e4152:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081e4154:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L081e4158:
    r8 = 0x142300A0u;
    r6 = 0x0000006Cu;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r6 * r5 + r8;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 100));
    if (r3 == 0) goto L081e4180;
L081e4166:
    r1 = 0x06019A01u;
    r0 = 0x08338E64u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 100));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 21)) = (uint8_t)r4;
    { uint64_t _s = (uint64_t)(r0) + (0x00000018u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000018u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_081e3044(r0, r1, r2, r3);
L081e4180:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081e4154;
L081e4184:
    r3 = 0x0000006Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x142300A0u;
    r2 = r3 * r5;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + r2));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e4180;
L081e4192:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e4180;
L081e4196:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)((int32_t)(int16_t)(r3 & 0xFFFFu) * (int32_t)(int16_t)(r5 & 0xFFFFu) + (int32_t)r2);
    r1 = r1 + r3;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    goto L081e4152;
    return r0;
}
