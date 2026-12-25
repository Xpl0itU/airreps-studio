/*
 * app_fn_08277574 -- S865 stock function at 0x08277574.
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
 * coverage 3/3 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08277574__08277574.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08277574(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08277574;
L08277574:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 983)) = (uint8_t)r3;
    r3 = 0x1803u;
    *(volatile uint16_t *)((_frame + 984)) = (uint16_t)r3;
    r3 = 0x1001u;
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r3;
    r3 = 0x0C1Au;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 1000)) = (uint16_t)r3;
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000007u;
    *(volatile uint32_t *)((_frame + 1003)) = (uint32_t)r3;
    *(volatile uint8_t *)((_frame + 986)) = (uint8_t)r4;
    *(volatile uint8_t *)((_frame + 987)) = (uint8_t)r4;
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r4;
    *(volatile uint8_t *)((_frame + 989)) = (uint8_t)r4;
    *(volatile uint8_t *)((_frame + 990)) = (uint8_t)r4;
    *(volatile uint8_t *)((_frame + 994)) = (uint8_t)r4;
    *(volatile uint8_t *)((_frame + 995)) = (uint8_t)r4;
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r4;
    *(volatile uint8_t *)((_frame + 997)) = (uint8_t)r4;
    *(volatile uint8_t *)((_frame + 998)) = (uint8_t)r4;
    *(volatile uint8_t *)((_frame + 1002)) = (uint8_t)r5;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r2 = r4;
    r1 = 0x060474AEu;
    r0 = 0x0830F803u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = r4;
    r1 = r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000010u;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r2 = r4;
    r1 = r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000018u;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r1 = r4;
    r2 = 0x08276C1Du;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08277602;
L082775fe:
    r3 = 0x14241438u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r5;
L08277602:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
