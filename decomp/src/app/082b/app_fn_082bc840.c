/*
 * app_fn_082bc840 -- S865 stock function at 0x082BC840.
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
 * instruction stream (3 pointer-arg accesses, 1 arg fields, 2 global fields); 88 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 11/11 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082bc840__082bc840.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bba60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2ac4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d31c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082bc840(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082bc840;
L082bc840:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x14242DCCu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x060C7983u;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r4 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r6 = r5;
    if (r3 == 0) goto L082bc86c;
L082bc85a:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082bc8ac;
L082bc85e:
    r1 = 0x0832FE9Fu;
    r0 = 0x0832E881u;
    r2 = 0x04DFu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082bc8a8;
L082bc86c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x041Du;
    r0 = r0 + 0x00000334u;
    r0 = ext_082d2ac4(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L082bc88a;
L082bc87e:
    r1 = 0x0832FE9Fu;
    r0 = 0x0832E881u;
    r2 = 0x04C3u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082bc88a:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r7 + 0x000002E8u;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
L082bc8a8:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bc8e2;
L082bc8ac:
    r1 = 0x0000000Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd14(r0, r1, r2, r3);
    r3 = r0;
    if (r0 == 0) goto L082bc8e6;
L082bc8b8:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r2;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r4;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 680));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint16_t)r2;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 41));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 42));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 44));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint16_t)r2;
    r0 = ext_082bba60(r0, r1, r2, r3);
    r0 = r4;
L082bc8e2:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082bc8e6:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bc8e2;
    return r0;
}
