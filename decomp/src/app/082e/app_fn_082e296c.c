/*
 * app_fn_082e296c -- S865 stock function at 0x082E296C.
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
 * (4 pointer-arg accesses, 2 arg fields, 1 global fields); 28 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 4/4 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082e296c__082e296c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082d7bd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e28c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309cf0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082e296c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082e296c;
L082e296c:
    *(uint32_t *)(_frame + 992) = r3;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r5 = 0x04026C30u;
    r7 = r7 + r0;
    r6 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r4 = 0x00000134u;
    r4 = r0 * r4;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r5 + r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 712));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e29c8;
L082e298c:
    r4 = r4 + 0x000002C8u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000049u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000049u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r4 = r4 + r5;
    r0 = r0 & 0xFFu;
    r8 = 0x00000000u;
    r0 = ext_08309cf0(r0, r1, r2, r3);
    r0 = r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 712)) = (uint8_t)r8;
    r0 = ext_082d7bd4(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082e28c4(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 2)) = (uint8_t)r8;
L082e29b2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 75));
    r3 &= ~0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 75)) = (uint8_t)r3;
    r0 = r6;
    r3 = *(uint32_t *)(_frame + 992);
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L082e29c8:
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 2)) = (uint8_t)r3;
    goto L082e29b2;
    return r0;
}
