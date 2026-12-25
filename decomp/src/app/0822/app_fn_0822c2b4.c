/*
 * app_fn_0822c2b4 -- S865 stock function at 0x0822C2B4.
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
 * instruction stream (4 pointer-arg accesses, 2 arg fields, 0 global fields); 63 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 14/14 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0822c2b4__0822c2b4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081dd92c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dda32(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822bf08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822bf58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822bf90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822c060(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822c200(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822c268(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305484(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0822c2b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0822c2b4;
L0822c2b4:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r1;
    r4 = r2;
    r0 = ext_08305484(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 988));
    { int64_t _d = (int64_t)(r0) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000007u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0822c36e;
L0822c2ca:
    switch (r0) {
    case 0: goto L0822c2d6;
    case 1: goto L0822c2e2;
    case 2: goto L0822c2ec;
    case 3: goto L0822c2f6;
    case 4: goto L0822c338;
    case 5: goto L0822c342;
    case 6: goto L0822c35a;
    case 7: goto L0822c364;
    default: return r0; }
L0822c2d6:
    r2 = r4;
    r0 = r5;
    r0 = ext_0822bf08(r0, r1, r2, r3);
L0822c2de:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0822c2e2:
    r2 = r4;
    r0 = r5;
    r0 = ext_0822c200(r0, r1, r2, r3);
    goto L0822c2de;
L0822c2ec:
    r2 = r4;
    r0 = r5;
    r0 = ext_0822bf58(r0, r1, r2, r3);
    goto L0822c2de;
L0822c2f6:
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000024u;
    r0 = ext_081dda32(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 996));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 997));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 998));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 999));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 1000));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r2 = 0x08311CA2u;
    r3 = *(volatile uint8_t *)((_frame + 1002));
    r1 = 0x00000400u;
    r0 = r4;
    r0 = ext_083062e0(r0, r1, r2, r3);
L0822c32a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028));
    r3 = (r3 | 0x00000040u);
L0822c332:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    goto L0822c2de;
L0822c338:
    r2 = r4;
    r0 = r5;
    r0 = ext_0822bf90(r0, r1, r2, r3);
    goto L0822c2de;
L0822c342:
    r0 = ext_081dd92c(r0, r1, r2, r3);
    r3 = 0x08311DC8u;
    r2 = 0x08311CC7u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r0 << 2)));
    r1 = 0x00000400u;
    r0 = r4;
    r0 = ext_083062e0(r0, r1, r2, r3);
    goto L0822c32a;
L0822c35a:
    r2 = r4;
    r0 = r5;
    r0 = ext_0822c060(r0, r1, r2, r3);
    goto L0822c2de;
L0822c364:
    r2 = r4;
    r0 = r5;
    r0 = ext_0822c268(r0, r1, r2, r3);
    goto L0822c2de;
L0822c36e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028));
    r3 = (r3 | 0x00000080u);
    goto L0822c332;
    return r0;
}
