/*
 * app_fn_0820c984 -- S865 stock function at 0x0820C984.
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
 * instruction stream (1 pointer-arg accesses, 1 arg fields, 0 global fields); 29 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 4/4 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0820c984__0820c984.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c232(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c256(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e0c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0820c984(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0820c984;
L0820c984:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    if (r5 == 0) goto L0820c9f0;
L0820c98e:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 989)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r0;
    r3 = (r3 >> 1) & 0x0000007Fu;
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r0 = ext_0820c232(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 996));
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r0;
    r1 = r4 + 0x0000000Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 976);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint16_t *)((_frame + 984)) = (uint16_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    r0 = ext_0820e0c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 976));
    r2 = 0x000003E8u;
    r3 = (uint32_t)(r2 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r2 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r2);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
L0820c9d2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Cu;
    r3 = (r3 >> 0) & 0x00000001u;
    *(volatile uint8_t *)((_frame + 1000)) = (uint8_t)r3;
    r0 = ext_0820c808(r0, r1, r2, r3);
    r4 = r0;
    r0 = *(volatile uint32_t *)((_frame + 1004));
    r0 = ext_0820c256(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0820c9f0:
    *(volatile uint8_t *)((_frame + 989)) = (uint8_t)r5;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r0;
    r3 = (r3 >> 1) & 0x0000007Fu;
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r0 = ext_0820c232(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 996));
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r0;
    r1 = r4 + 0x0000000Au;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r5;
    goto L0820c9d2;
    return r0;
}
