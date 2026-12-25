/*
 * app_fn_0836595c -- S865 stock function at 0x0836595C.
 *
 * C conversion (Task GT, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GT run, 2026-12-25): the seeded flat-fill corpora
 * produced no comparable case for this record (the
 * original faults / never returns on flat inputs), or
 * left its coverage partial. Formed-input generation
 * (tools/ft_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (5 pointer-arg accesses, 5 arg fields, 2 global fields); 29 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 3/3 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0836595c__0836595c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08347138(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08364e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0836595c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0836595c;
L0836595c:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = 0x00000010u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08364e20(r0, r1, r2, r3);
    r1 = r0;
    if (r0 == 0) goto L083659c0;
L0836596a:
    r3 = 0x04025B98u;
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 868)) = (uint8_t)r5;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    { uint64_t _s = (uint64_t)(r0) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = 0x0009000Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + r2)) = (uint32_t)r0;
    r2 = 0x00000022u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r2;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 401));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 402));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 403));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 404));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 408));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint32_t)r2;
    r3 = 0xB0010000u;
    r4 = 0x14208D00u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 260));
    r0 = 0x14245EA8u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r0 = ext_08347138(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x060D2AB8u;
    r2 = r5;
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L083659c0:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
