/*
 * app_fn_08258c98 -- S865 stock function at 0x08258C98.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 1 global fields); 108 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 12/12 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08258c98__08258c98.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fe100(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e03c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e158(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08258bc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08258c10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08258c98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08258c98;
L08258c98:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000010u;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r7;
    r0 = ext_081fe100(r0, r1, r2, r3);
    r1 = r0;
    if (r0 == 0) goto L08258cea;
L08258cae:
    r2 = 0x000927C0u;
    r1 = r7;
    r0 = r6;
    r0 = ext_0820e03c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08258cce;
L08258cbc:
    r1 = 0x060B4AE9u;
    r0 = 0x08339008u;
    r2 = r7;
    r0 = ext_08309e10(r0, r1, r2, r3);
    r4 = 0x00000002u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08258cc8:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08258cce:
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 0);
    r2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 4);
    r0 = r5;
    r0 = ext_08258bc0(r0, r1, r2, r3);
    r2 = r0;
    if (r0 == 0) goto L08258d1c;
L08258cdc:
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Cu;
    r0 = r6;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r4;
    r0 = ext_0820e158(r0, r1, r2, r3);
    if (r0 != 0) goto L08258cfa;
L08258ce8:
    r1 = *(volatile uint32_t *)((_frame + 988));
L08258cea:
    r0 = r5;
    r0 = ext_08258c10(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = 0x00000002u;
    }
    if (!fZ) {
        r4 = 0x00000000u;
    }
    goto L08258d06;
L08258cfa:
    r1 = 0x060B4B2Du;
    r2 = r4;
L08258cfe:
    r0 = 0x08339008u;
    r0 = ext_08309e10(r0, r1, r2, r3);
    r4 = 0x00000002u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08258d06:
    r3 = 0x1423B204u;
    r1 = 0x060B4BBAu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 976)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08258cc8;
L08258d1c:
    r1 = 0x060B4B74u;
    goto L08258cfe;
    return r0;
}
