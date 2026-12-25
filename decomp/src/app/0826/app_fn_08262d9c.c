/*
 * app_fn_08262d9c -- S865 stock function at 0x08262D9C.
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
 * instruction stream (16 pointer-arg accesses, 16 arg fields, 0 global fields); 80 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 6/6 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08262d9c__08262d9c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e640c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08262d9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08262d9c;
L08262d9c:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    { int64_t _d = (int64_t)(r1) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000010u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r2 = r1;
    if (!fZ) goto L08262df2;
L08262da8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 15));
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 14));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 13));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 11));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 10));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 9));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 7));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 6));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 5));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 3));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint32_t *)((_frame + 1012)) = (uint32_t)r1;
    r0 = 0x08338C18u;
    r1 = 0x060BF700u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 1012));
L08262df2:
    r1 = r4;
    r0 = 0xF32Cu;
    r0 = ext_081e640c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08262e12;
L08262e00:
    r3 = r0;
    r1 = 0x060BF752u;
    r0 = 0x08338C18u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
L08262e0e:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08262e12:
    r2 = r0;
    r1 = 0x060BF791u;
    r0 = 0x08338C18u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4;
    goto L08262e0e;
    return r0;
}
