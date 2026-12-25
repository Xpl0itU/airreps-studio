/*
 * app_fn_08278aa0 -- S865 stock function at 0x08278AA0.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 5 global fields); 147 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 23/23 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08278aa0__08278aa0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082716fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082752bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082752f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296180(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08278aa0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08278aa0;
L08278aa0:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r3;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_082716fc(r0, r1, r2, r3);
    r3 = 0x1424144Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) + 4) = r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint16_t)r2;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 1013)) = (uint8_t)r3;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 1014)) = (uint8_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x0000000Du;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 1015)) = (uint8_t)r3;
    r0 = ext_082752f0(r0, r1, r2, r3);
    if (r0 == 0) goto L08278ad4;
L08278ace:
    r0 = 0x03FFFFFAu;
L08278ad0:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08278ad4:
    r0 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x0000000Eu;
    r0 = ext_082752f0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08278ace;
L08278ae0:
    r0 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x0000000Fu;
    r0 = ext_082752f0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08278ace;
L08278aec:
    r0 = r4;
    r0 = ext_082752bc(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08278b52;
L08278af6:
    r0 = ext_08296180(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    if (r3 == 0) goto L08278b02;
L08278b00:
    if (r0 != 0) goto L08278b56;
L08278b02:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    _res = (r3 & 0x00000083u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08278b0c;
L08278b0a:
    if (r0 != 0) goto L08278b5a;
L08278b0c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    if (r2 != 0) goto L08278b18;
L08278b12:
    if (r3 != 0) goto L08278b18;
L08278b14:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    if (r1 == 0) goto L08278b2a;
L08278b18:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    *(volatile uint32_t *)((_frame + 1000)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r1;
    r1 = 0x06046AB9u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08278b22:
    r0 = 0x0830F803u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    goto L08278ace;
L08278b2a:
    r2 = 0x14241518u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 396));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 436));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 444));
    if (r3 != 0) goto L08278b3e;
L08278b3a:
    if (r1 != 0) goto L08278b3e;
L08278b3c:
    if (r4 == 0) goto L08278b48;
L08278b3e:
    *(volatile uint32_t *)((_frame + 1000)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r4;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x06046A07u;
    goto L08278b22;
L08278b48:
    r0 = 0x1000FFFFu;
    r0 = ext_08282b50(r0, r1, r2, r3);
    r0 = r4;
    goto L08278ad0;
L08278b52:
    r0 = 0x10000004u;
    goto L08278ad0;
L08278b56:
    r0 = 0x10000005u;
    goto L08278ad0;
L08278b5a:
    r0 = 0x10000006u;
    goto L08278ad0;
    return r0;
}
