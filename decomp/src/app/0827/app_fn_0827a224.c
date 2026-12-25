/*
 * app_fn_0827a224 -- S865 stock function at 0x0827A224.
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
 * instruction stream (3 pointer-arg accesses, 3 arg fields, 0 global fields); 97 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 14/14 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0827a224__0827a224.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a170(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827c2b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827d62c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0827a224(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827a224;
L0827a224:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r1;
    r6 = r2;
    r4 = r0;
    if (r0 != 0) goto L0827a23c;
L0827a230:
    r2 = 0x060D9DB6u;
    r3 = 0x000000F6u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Au;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827a23c:
    if (r5 != 0) goto L0827a24c;
L0827a23e:
    r2 = 0x060D9E1Au;
    r3 = 0x000000F7u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Au;
    r0 = r5;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827a24c:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 26));
    r7 = (r0 & 0x00004000u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827a280;
L0827a256:
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0827a26a;
L0827a25a:
    r2 = 0x060D9E7Cu;
    r3 = 0x0101u;
    r1 = r2 + 0x0000004Au;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827a26a:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 988)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 988)) + 4) = r6;
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r3;
    r0 = ext_0827d62c(r0, r1, r2, r3);
L0827a27c:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827a280:
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0827a29a;
L0827a284:
    r0 = r4;
    r0 = ext_0827a170(r0, r1, r2, r3);
    r2 = 0x060D9EC8u;
    r3 = 0x00000110u;
    r1 = r2 + 0x0000004Au;
    r0 = r7;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827a29a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 30));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 988)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 988)) + 4) = r6;
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r0;
    if (fZ) goto L0827a2bc;
L0827a2aa:
    r2 = 0x0832C8CBu;
    r3 = 0x011Bu;
    r1 = r5 - 0x0000001Cu;
    r0 = ext_082824b0(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
    goto L0827a27c;
L0827a2bc:
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r1 = 0x00000036u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0827c2b0(r0, r1, r2, r3);
    goto L0827a27c;
    return r0;
}
