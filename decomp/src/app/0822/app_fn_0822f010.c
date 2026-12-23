/*
 * app_fn_0822f010 -- S865 stock function at 0x0822F010.
 *
 * C conversion (Task GE, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GE run, 2026-12-22): the seeded flat-fill corpora
 * produced no comparable case for this record (the
 * original faults / never returns on flat inputs).
 * Formed-input generation (tools/ft_formed.py, with the
 * Task FW build fixes, the Task FY compare fixes and
 * Task FZ joint steering enabled): the input structure
 * was derived from the function's own instruction stream
 * (5 pointer-arg accesses, 4 arg fields, 0 global fields); 53 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 6/6 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0822f010__0822f010.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08238cfc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08238d40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0822f010(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0822f010;
L0822f010:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r4 = r2;
    if (r1 == 0) goto L0822f01c;
L0822f01a:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
L0822f01c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 988)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 988)) + 4) = r1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r1 = 0x06091E56u;
    r0 = 0x08339190u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000006u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0822f066;
L0822f034:
    switch (r5) {
    case 0: goto L0822f06a;
    case 1: goto L0822f066;
    case 2: goto L0822f072;
    case 3: goto L0822f040;
    case 4: goto L0822f066;
    case 5: goto L0822f066;
    case 6: goto L0822f06a;
    default: return r0; }
L0822f040:
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000014u;
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000010u;
    r0 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r4)));
    r0 = ext_08238cfc(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1004));
    r1 = 0x06091ECDu;
    r0 = 0x08339190u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 1000));
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 1004));
    r0 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r4)));
    r0 = ext_08238d40(r0, r1, r2, r3);
L0822f066:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0822f06a:
    r3 = 0x14235508u;
L0822f06c:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    goto L0822f066;
L0822f072:
    r3 = 0x14235509u;
    goto L0822f06c;
    return r0;
}
