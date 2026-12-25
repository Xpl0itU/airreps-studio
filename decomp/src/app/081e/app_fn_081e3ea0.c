/*
 * app_fn_081e3ea0 -- S865 stock function at 0x081E3EA0.
 *
 * C conversion (Task GW, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task GW run, 2026-12-25): this
 * record entered Task GW in the M1 re-run pool (a
 * coverage-partial stay of Task GU whose recorded draws
 * and diagnosis implicated per-target call_model
 * ambiguity).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering, the
 * Task GI steering-vocabulary extensions and Task GW's
 * M1 per-callsite call_model enabled): the input
 * structure was derived from the function's own
 * instruction stream (9 pointer-arg accesses, 1 arg fields, 2 global fields); 83 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 20/20 (full).
 * Joint steering drew 9 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance: per-callsite callee-return steering (M1); per-callsite callret-object return buffers (M1).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081e3ea0__081e3ea0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e3034(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e3038(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e3968(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e39c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e3a20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e3a30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e3ce8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081eac98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e3ea0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e3ea0;
L081e3ea0:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    r4 = r1;
    if (fZ) goto L081e3f58;
L081e3eac:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e3f88;
L081e3eb0:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e3f54;
L081e3eb4:
    r2 = r1;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 6));
    r0 = ext_081e3ce8(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e39c4(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e3f54;
L081e3ecc:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r1 = 0x06019726u;
    r0 = 0x08338E64u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e3968(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e3f54;
L081e3ee4:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 13)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r3;
    r0 += 6;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    if (r3 == 0) goto L081e3f54;
L081e3efa:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000002Au;
    *(volatile uint32_t *)((_frame + 992)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r6;
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r6;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 999));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 998));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 997));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 996));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 995));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 994));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r1 = 0x06019772u;
    r0 = 0x08338E64u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    { uint64_t _s = (uint64_t)(r0) + (0x0000000Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000000Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000024u;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081e3f50:
    r0 = r0 & 0xFFu;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L081e3f54:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L081e3f58:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 6));
    r0 = ext_081e39c4(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e3f54;
L081e3f64:
    r0 = ext_081e3a20(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e3f54;
L081e3f6e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r1 = 0x060197DFu;
    r0 = 0x08338E64u;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r2 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    { uint64_t _s = (uint64_t)(r0) + (0x0000000Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000000Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000024u;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081e3f50;
L081e3f88:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 6));
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e39c4(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e3f54;
L081e3f96:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e3f54;
L081e3f9c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 32));
    r0 = ext_081e3034(r0, r1, r2, r3);
    r7 = r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    if (r7 != 0) goto L081e3fb8;
L081e3fa8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r1 = 0x06019824u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r0;
    r2 = r6;
    r0 = 0x08338E64u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081e3f54;
L081e3fb8:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    r1 = r7;
    r0 = ext_081eac98(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L081e3fdc;
L081e3fc4:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r1 = 0x0601987Au;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r0 = 0x08338E64u;
    r2 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
L081e3fd4:
    r0 = r7;
    r0 = ext_081e3038(r0, r1, r2, r3);
    goto L081e3f54;
L081e3fdc:
    r1 = r7;
    r0 = r5;
    r0 = ext_081e3a30(r0, r1, r2, r3);
    goto L081e3fd4;
    return r0;
}
