/*
 * app_fn_082d0d90 -- S865 stock function at 0x082D0D90.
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
 * instruction stream (8 pointer-arg accesses, 5 arg fields, 1 global fields); 87 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 15/15 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082d0d90__082d0d90.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cc082(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083090a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082d0d90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d0d90;
L082d0d90:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r1;
    r4 = r2;
    r5 = r0;
    if (r0 != 0) goto L082d0da0;
L082d0d9a:
    r0 = r2;
    r0 = ext_08309150(r0, r1, r2, r3);
L082d0da0:
    r3 = 0x14242FCCu;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r1;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = r3 + r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -7)) = (uint8_t)r6;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + -6)) = (uint16_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    if (r3 != 0) goto L082d0dda;
L082d0db8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    if (r3 != 0) goto L082d0dc6;
L082d0dbc:
    r1 = r5 + 0x00000324u;
    r0 = r4;
    r0 = ext_082cc082(r0, r1, r2, r3);
L082d0dc6:
    r1 = r4;
    r0 = r5 + 0x00000334u;
L082d0dcc:
    r0 = ext_083090a0(r0, r1, r2, r3);
L082d0dd0:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L082d0dda:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d0e0c;
L082d0dde:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = r3 + r4;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -8));
    { int64_t _d = (int64_t)(r2) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000006u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d0e04;
L082d0dea:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -2));
    if (r3 == 0) goto L082d0dfc;
L082d0df0:
    r1 = 0x083306B4u;
    r0 = 0x0832E881u;
    r2 = 0x0779u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082d0dfc:
    r1 = r4;
    r0 = r5 + 0x0000019Cu;
    goto L082d0dcc;
L082d0e04:
    r1 = r4;
    r0 = r5 + 0x00000190u;
    goto L082d0dcc;
L082d0e0c:
    r1 = 0x083306B4u;
    r0 = 0x0832E881u;
    r2 = 0x0781u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082d0dd0;
    return r0;
}
