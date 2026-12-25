/*
 * app_fn_0835d4b8 -- S865 stock function at 0x0835D4B8.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 14 global fields); 35 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 6/6 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0835d4b8__0835d4b8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083476a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834baf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835caa8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835d598(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e14c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e52c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e598(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0835d4b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0835d4b8;
L0835d4b8:
    *(uint32_t *)(_frame + 992) = r3;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x04025B98u;
    r4 = 0xB0010000u;
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556));
    r0 = 0x00000016u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 12));
    r0 = ext_0834baf4(r0, r1, r2, r3);
    r0 = ext_0835e14c(r0, r1, r2, r3);
    r3 = 0x0429770Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 388)) = (uint32_t)r3;
    r0 = r7 + 0x00000048u;
    r0 = ext_0835e598(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 412));
    if (r3 == 0) goto L0835d4f2;
L0835d4e6:
    r0 = 0x0153u;
    r0 = ext_083476a0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 864)) = (uint32_t)r0;
L0835d4f2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 340));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 436));
    r4 = 0x0402445Cu;
    r9 = (r3 & 0x00000010u);
    _res = r9;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = (r6 >> 16) & 0x00000FFFu;
    r1 = r7 + 0x00000006u;
    if (fZ) goto L0835d546;
L0835d50a:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x0000002Cu;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = r4 + 0x00000032u;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint8_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56)) = r6;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 56)) + 4) = r6;
    r0 = ext_0835d598(r0, r1, r2, r3);
    r3 = 0x0401AD71u;
L0835d530:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint32_t)r3;
    r0 = ext_0835e52c(r0, r1, r2, r3);
    r2 = 0x14245CF6u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 408)) = (uint32_t)r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 6));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 6)) = (uint16_t)r3;
    r3 = *(uint32_t *)(_frame + 992);
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L0835d546:
    r2 = 0x14245C59u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 12));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 36)) = (uint8_t)r2;
    r0 = r4 + 0x00000026u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = r4 + 0x0000002Cu;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint8_t)r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52)) = (uint32_t)r6;
    r0 = ext_0835caa8(r0, r1, r2, r3);
    r3 = 0x0401A281u;
    goto L0835d530;
    return r0;
}
