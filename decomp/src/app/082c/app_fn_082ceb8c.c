/*
 * app_fn_082ceb8c -- S865 stock function at 0x082CEB8C.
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
 * instruction stream (4 pointer-arg accesses, 1 arg fields, 5 global fields); 97 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 14/14 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082ceb8c__082ceb8c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ce220(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ce2a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d29cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d31c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082ceb8c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082ceb8c;
L082ceb8c:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r7 = 0x14242DCCu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x060CA4A3u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r5 + 0x000002E8u;
    if (fZ) goto L082cec36;
L082cebac:
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082cec54;
L082cebb0:
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082cec62;
L082cebb4:
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0xFC5Bu;
    r0 = r5 + 0x00000334u;
    r0 = ext_082d29cc(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L082cebd2;
L082cebc6:
    r1 = 0x08330604u;
    r0 = 0x0832E881u;
    r2 = 0x0495u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082cebd2:
    r10 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7));
    r10 = r10 + r7;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 6));
    r0 = ext_082ce2a8(r0, r1, r2, r3);
    r3 = 0x142423D0u;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    r3 = (r0 | 0x00000001u);
    r9 = (r8 >> 1) & 0x00000001u;
    r3 = (r3 & ~0x00000002u) | ((r9 << 1) & 0x00000002u);
    r8 = (r8 >> 2) & 0x00000001u;
    r3 = (r3 & ~0x00000004u) | ((r8 << 2) & 0x00000004u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 646)) = (uint8_t)r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 7));
    r0 = ext_082ce2a8(r0, r1, r2, r3);
    r3 = (r0 | 0x00000001u);
    r3 = (r3 & ~0x00000002u) | ((r9 << 1) & 0x00000002u);
    r3 = (r3 & ~0x00000004u) | ((r8 << 2) & 0x00000004u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 647)) = (uint8_t)r3;
    r0 = r7;
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r0 = r6;
    r3 = 0x0000005Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r0;
L082cec30:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L082cec36:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r1;
    if (r1 != 0) goto L082cec50;
L082cec3c:
    r3 = 0x0000005Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r1;
L082cec40:
    r1 = r4;
    r0 = r6;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
L082cec4c:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082cec30;
L082cec50:
    r3 = 0x0000005Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082cec40;
L082cec54:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 251));
    r0 = ext_082ce220(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082cec30;
L082cec62:
    r1 = 0x08330604u;
    r0 = 0x0832E881u;
    r2 = 0x04E7u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082cec4c;
    return r0;
}
