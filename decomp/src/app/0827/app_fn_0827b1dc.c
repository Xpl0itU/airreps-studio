/*
 * app_fn_0827b1dc -- S865 stock function at 0x0827B1DC. Not a census row: a Ghidra-only entry in the CM4 app segment, adjudicated as an out-of-census candidate.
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
 * (1 pointer-arg accesses, 1 arg fields, 0 global fields); 81 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 10/10 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0827b1dc__0827b1dc.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827aa78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082822e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0827b1dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827b1dc;
L0827b1dc:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r8 = r1;
    r5 = r2;
    r6 = r3;
    r7 = r0;
    if (r0 != 0) goto L0827b1f8;
L0827b1ea:
    r2 = 0x060DA9E2u;
    r3 = 0x0000038Cu;
    r1 = r2 + 0x0000004Au;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827b1f8:
    if (r5 != 0) goto L0827b20a;
L0827b1fa:
    r2 = 0x060DAA40u;
    r3 = 0x038Du;
    r1 = r2 + 0x0000004Au;
    r0 = r5;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827b20a:
    if (r6 != 0) goto L0827b21c;
L0827b20c:
    r2 = 0x060DAAA0u;
    r3 = 0x038Eu;
    r1 = r2 + 0x0000004Au;
    r0 = r6;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827b21c:
    r9 = r6 + 0x00000004u;
    r2 = 0x0832C8F6u;
    r3 = 0x0391u;
    r1 = r9;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082822e4(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0827b276;
L0827b232:
    r1 = r5;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r2 = r6;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = 0x0000000Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 984);
    r0 = r7;
    *(volatile uint8_t *)((_frame + 984)) = (uint8_t)r3;
    *(volatile uint8_t *)((_frame + 985)) = (uint8_t)r8;
    *(volatile uint16_t *)((_frame + 986)) = (uint16_t)r9;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r4;
    r0 = ext_0827aa78(r0, r1, r2, r3);
    r2 = 0x0832C8F6u;
    r5 = r0;
    r3 = 0x03A1u;
    r1 = r4;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
L0827b26e:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827b276:
    r5 = 0x03FFFFF2u;
    goto L0827b26e;
    return r0;
}
