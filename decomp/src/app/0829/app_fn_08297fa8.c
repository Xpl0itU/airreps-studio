/*
 * app_fn_08297fa8 -- S865 stock function at 0x08297FA8.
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
 * instruction stream (1 pointer-arg accesses, 1 arg fields, 0 global fields); 80 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 6/6 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08297fa8__08297fa8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828dcce(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e6582(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08297fa8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08297fa8;
L08297fa8:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r1;
    r5 = r2;
    r4 = r0;
    if (r0 != 0) goto L08297fc2;
L08297fb4:
    r2 = 0x060E4401u;
    r3 = 0x000001EEu;
    r1 = r2 + 0x0000004Cu;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08297fc2:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08298026;
L08297fc6:
    r0 = r4 + 0x00000023u;
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r0 = ext_0828dcce(r0, r1, r2, r3);
    r4 = r0;
L08297fd2:
    r2 = r5;
    r1 = r4;
    r0 = r6;
    r0 = ext_082e6582(r0, r1, r2, r3);
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = 0xFDC1u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 1000)) = (uint16_t)r3;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    *(volatile uint8_t *)((_frame + 1002)) = (uint8_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000010u;
    r3 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    *(volatile uint32_t *)((_frame + 1003)) = (uint32_t)r3;
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r5;
    *(volatile uint16_t *)((_frame + 994)) = (uint16_t)r4;
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r6;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r5 = r0;
    r0 = ext_082832ec(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 984)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r5;
    r1 = 0x0605140Fu;
    r0 = 0x0830F7DDu;
    r3 = r6;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08298026:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 22));
    goto L08297fd2;
    return r0;
}
