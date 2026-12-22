/*
 * app_fn_082e3db8 -- S865 stock function at 0x082E3DB8.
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
 * (10 pointer-arg accesses, 5 arg fields, 1 global fields); 28 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 1/1 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082e3db8__082e3db8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309230(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309860(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309880(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309cf0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309f10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082e3db8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082e3db8;
L082e3db8:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x142451B4u;
    r4 = r4 + r0;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 20));
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    { uint64_t _s = (uint64_t)(r5) + (0x0000000Eu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x0000000Eu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = r5 & 0xFFu;
    r6 = r0;
    r2 = r5;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309f10(r0, r1, r2, r3);
    r3 = 0xFFFFFFFFu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 980)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 980)) + 4) = r2;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r7 = r4 + 0x0000000Cu;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 = r5;
    r1 = r7;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000010u;
    r0 = ext_08309230(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08309cf0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 = r7;
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000010u;
    r0 = r5;
    r0 = ext_08309860(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r8;
    r3 = *(volatile uint32_t *)((_frame + 996));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 992));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r3;
    r0 = r6;
    r0 = ext_08309880(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
