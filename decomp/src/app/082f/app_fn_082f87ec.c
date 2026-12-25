/*
 * app_fn_082f87ec -- S865 stock function at 0x082F87EC.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 1 global fields); 104 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 6/6 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082f87ec__082f87ec.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9428(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d96b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e4e00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082263f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08226420(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f85f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082f87ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082f87ec;
L082f87ec:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = r1;
    r1 = r0;
    r4 = r0;
    r0 = 0x083373DCu;
    r0 = ext_081e4e00(r0, r1, r2, r3);
    r0 = 0x00000068u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f8884;
L082f8804:
    r0 = ext_08226420(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L082f8878;
L082f880c:
    r1 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000068u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082263f0(r0, r1, r2, r3);
    r6 = 0x0000000Cu;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x000001F8u;
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 448) + 0x00000030u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r7 = 0x00000004u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r6;
    r1 = 0x000001F8u;
    r0 = (uint32_t)(uintptr_t)(_frame + 448) + 0x00000030u;
    *(volatile uint32_t *)((_frame + 496)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 496)) + 4) = r7;
    r0 = ext_081d96b0(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0;
    r1 = r5;
    r0 = 0x00000E00u;
    r0 = ext_081d9428(r0, r1, r2, r3);
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 448);
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = 0x0425BC40u;
    *(volatile uint32_t *)((_frame + 456)) = (uint32_t)r1;
    r3 = r5;
    r2 = r5;
    r0 = 0x00000011u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 448)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 448)) + 4) = r7;
    r0 = ext_082f85f8(r0, r1, r2, r3);
    r2 = r6;
    r1 = 0x00000030u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 448);
    r0 = ext_081d96b0(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0;
    r1 = r5;
    r0 = 0x2E02u;
    r0 = ext_081d9428(r0, r1, r2, r3);
L082f8878:
    r3 = 0x142466C0u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082f8884:
    r0 = ext_08226420(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f8878;
L082f888c:
    r2 = r4;
    r1 = r4;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x2E03u;
    r0 = ext_081d9428(r0, r1, r2, r3);
    r2 = r4;
    r1 = r4;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0E01u;
    r0 = ext_081d9428(r0, r1, r2, r3);
    r2 = r4;
    r1 = r4;
    r0 = 0x00000068u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082263f0(r0, r1, r2, r3);
    goto L082f8878;
    return r0;
}
