/*
 * app_fn_082c3a3c -- S865 stock function at 0x082C3A3C.
 *
 * C conversion (Task GU, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task GU run, 2026-12-25): this
 * record entered Task GU in the coverage-partial successor
 * pool (a diagnosed stay of an earlier tranche).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (2 pointer-arg accesses, 2 arg fields, 6 global fields); 20 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 13/13 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082c3a3c__082c3a3c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd25e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082c3a3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082c3a3c;
L082c3a3c:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = *(volatile uint16_t *)((_frame + 1040));
    r7 = *(volatile uint32_t *)((_frame + 1024));
    r8 = *(volatile uint32_t *)((_frame + 1028));
    lr_ = *(volatile uint32_t *)((uint8_t *)((_frame + 1028)) + 4);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = (uint32_t)(uintptr_t)(_frame + 856) + 0x00000048u;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r12 = 0x00000018u;
    }
    if (!fZ) {
        r12 = 0x00000020u;
    }
    r9 = r2 + 0x00000010u;
    r6 = r3 + 0x00000010u;
    { uint64_t _s = (uint64_t)(r7) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r0 = r5;
L082c3a68:
    { int64_t _d = (int64_t)(r9) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r2)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c3ac2;
L082c3a6c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 2));
    r2 = *(volatile uint32_t *)((_frame + 1036));
    *(volatile uint8_t *)((_frame + 976)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 1));
    *(volatile uint8_t *)((_frame + 977)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    *(volatile uint8_t *)((_frame + 978)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r2) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = lr_ + 0x00000006u;
    r5 = (uint32_t)(uintptr_t)(_frame + 856) + 0x00000081u;
L082c3a90:
    { int64_t _d = (int64_t)(r3) - (lr_);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (lr_)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c3ad8;
L082c3a94:
    r3 = r12 + 0xFFFFFFFFu;
    r1 = r1 + r3;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 856) + 0x00000008u;
L082c3a9e:
    r3 = r5 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r12)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082c3aea;
L082c3aa4:
    r3 = (uint32_t)(uintptr_t)(_frame + 856) + 0x00000028u;
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r3;
    r1 = 0x0000003Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r12;
    r0 = ext_081fd25e(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = (uint32_t)(uintptr_t)(_frame + 856) + 0x00000037u;
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Fu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Fu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082c3ab8:
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c3af4;
L082c3abc:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L082c3ac2:
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r9 + -1));
    r3 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r9 = (uint32_t)_ea;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    r5 += 1;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r6 + -1));
    r3 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r6 = (uint32_t)_ea;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15)) = (uint8_t)r3;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r7 + -1));
    r3 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r7 = (uint32_t)_ea;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 31)) = (uint8_t)r3;
    goto L082c3a68;
L082c3ad8:
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r3 + -1));
    r6 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r3 = (uint32_t)_ea;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -6)) = (uint8_t)r6;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r2 + -1));
    r6 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r2 = (uint32_t)_ea;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r6;
    r5 += 1;
    goto L082c3a90;
L082c3aea:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += -1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r5)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L082c3a9e;
L082c3af4:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += -1;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r3 + 1));
    *(volatile uint8_t *)(((uint8_t *)_ea)) = (uint8_t)r1;
    r3 = (uint32_t)_ea;
    goto L082c3ab8;
    return r0;
}
