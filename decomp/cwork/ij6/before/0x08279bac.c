/*
 * app_fn_08279bac -- S865 stock function at 0x08279BAC.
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
 * instruction stream (3 pointer-arg accesses, 2 arg fields, 0 global fields); 31 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 15/15 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08279bac__08279bac.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827e674(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08287d4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08279bac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08279bac;
L08279bac:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r1;
    r4 = r2;
    r5 = r0;
    if (r0 != 0) goto L08279bc2;
L08279bb6:
    r2 = 0x060D937Cu;
    r3 = 0x000000C1u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Du;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08279bc2:
    if (r6 != 0) goto L08279bd2;
L08279bc4:
    r2 = 0x060D93E3u;
    r3 = 0x000000C2u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Du;
    r0 = r6;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08279bd2:
    if (r4 != 0) goto L08279be2;
L08279bd4:
    r2 = 0x060D9448u;
    r3 = 0x000000C3u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Du;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08279be2:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 + 0x00000004u;
    r2 = r4 - 0x00000004u;
    if (fZ) goto L08279c10;
L08279bf0:
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08279c04;
L08279bf4:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08279c1c;
L08279bf8:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L08279c04:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L08279c10:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L08279c1c:
    r0 = r5;
    *(volatile uint32_t *)((_frame + 1000)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r2;
    r0 = ext_08287d4c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 1000));
    r2 = *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4);
    if (r0 == 0) goto L08279c3c;
L08279c2c:
    r2 = r2 & 0xFFFFu;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r3 = r1;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0827e674(r0, r1, r2, r3);
L08279c3c:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
