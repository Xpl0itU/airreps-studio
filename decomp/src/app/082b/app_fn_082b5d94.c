/*
 * app_fn_082b5d94 -- S865 stock function at 0x082B5D94.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 8/8 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082b5d94__082b5d94.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abf16(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082af3ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082b5d94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082b5d94;
L082b5d94:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 88));
    r6 = r1;
    if (r0 != 0) goto L082b5daa;
L082b5d9e:
    r1 = 0x0832FD93u;
    r0 = 0x0832E881u;
    r2 = 0x019Bu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082b5daa:
    r1 = 0x00000019u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000001Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abf16(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b5e3e;
L082b5db6:
    r3 = r0;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r3 += 2;
    r3 = r3 + r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r6;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint16_t)r2;
    if (r6 == 0) goto L082b5dcc;
L082b5dc8:
    { int64_t _d = (int64_t)(r6) - (0x0000003Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000003Eu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b5e32;
L082b5dcc:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 80));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 82));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint8_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 7)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 66));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 64));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 10)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 66));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint8_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 68));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 13)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 70));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 15)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 26));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 27));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 17)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 18)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 19)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 29));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 47));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 21)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 22)) = (uint8_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 38));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 23)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 25)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 27)) = (uint16_t)r2;
L082b5e32:
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint8_t)r5;
    r0 = ext_082af3ec(r0, r1, r2, r3);
    r0 = r5;
L082b5e3e:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
