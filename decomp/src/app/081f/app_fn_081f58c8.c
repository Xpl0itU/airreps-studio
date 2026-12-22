/*
 * app_fn_081f58c8 -- S865 stock function at 0x081F58C8.
 *
 * C conversion (Task GC, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GC run, 2026-12-22): the seeded flat-fill corpora
 * produced no comparable case for this record (the
 * original faults / never returns on flat inputs).
 * Formed-input generation (tools/ft_formed.py, with the
 * Task FW build fixes, the Task FY compare fixes and
 * Task FZ joint steering enabled): the input structure
 * was derived from the function's own instruction stream
 * (7 pointer-arg accesses, 4 arg fields, 0 global fields); 50 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 12/12 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081f58c8__081f58c8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f6dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f6e08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f6e94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f58c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081f58c8;
L081f58c8:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 1007)) = (uint8_t)r3;
    r4 = r0;
    if (r0 == 0) goto L081f593e;
L081f58d6:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 5));
    if (r0 == 0) goto L081f593e;
L081f58dc:
    r0 = ext_081f6dd4(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L081f5942;
L081f58e4:
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r4 + 10)));
    if (r3 != 0) goto L081f5914;
L081f58ea:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 11));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f5904;
L081f58f6:
    r1 = 0x06024EA8u;
    r2 = 0x00000378u;
    r0 = r1 + 0x00000049u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L081f5904:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 11));
    r1 = r4 + 0x0000000Du;
    r0 = r5 + 0x0000000Du;
    r0 = ext_08309de0(r0, r1, r2, r3);
L081f5914:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r2;
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Fu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r0 = ext_081f6e08(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L081f5938;
L081f5930:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r0 = ext_081f6e94(r0, r1, r2, r3);
L081f5938:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081f593e:
    r5 = 0x00000003u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f5938;
L081f5942:
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f5938;
    return r0;
}
