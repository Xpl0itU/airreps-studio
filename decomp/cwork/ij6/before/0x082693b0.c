/*
 * app_fn_082693b0 -- S865 stock function at 0x082693B0.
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
 * instruction stream (15 pointer-arg accesses, 15 arg fields, 0 global fields); 128 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 11/11 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082693b0__082693b0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e4fc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826774c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082693b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082693b0;
L082693b0:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0xFF00A5A5u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r1;
    if (!fZ) goto L0826942e;
L082693bc:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 516));
    r3 = r3 - 0xA4A4A4A4u;
    r3 = r3 - 0x00020002u;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826942e;
L082693cc:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826942e;
L082693d2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 20));
    r2 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r1 + 20)) + 4);
    r3 = (r3 ^ r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 500));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 32));
    r3 = (r3 ^ r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 504));
    r3 = (r3 ^ r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 36));
    r3 = (r3 ^ r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 44));
    r3 = (r3 ^ r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 52));
    r3 = (r3 ^ r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 16));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 40));
    r3 = (r3 ^ r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 ^ r0);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 ^ r1);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r1 = (r1 ^ r3);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 508));
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826942e;
L08269408:
    r0 = ext_081e4fc4(r0, r1, r2, r3);
    r3 = r4 + 0x00000034u;
    r4 = r4 + 0x000001F0u;
L08269414:
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826942a;
L08269418:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r0 += 4;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r3 + 4));
    r1 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r3 = (uint32_t)_ea;
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08269414;
L08269424:
    r0 = 0x0832AA78u;
    r0 = ext_0826774c(r0, r1, r2, r3);
L0826942a:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826942c:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L0826942e:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826942c;
    return r0;
}
