/*
 * app_fn_0828f5bc -- S865 stock function at 0x0828F5BC.
 *
 * C conversion (Task NC1-A, 2026-12-29) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task NC1-A run, 2026-12-29):
 * 95 formed cases completed on the original and
 * compared identical on the candidate, zero failures. Block
 * coverage 12/12 (full).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes).
 * Joint steering drew 2 case(s); steering drew 14 case(s).
 * Candidate: cwork/fp-band1/sim/fn_0828f5bc__0828f5bc.c (gen_band sim backend),
 * build gcc13@-Os; source of record
 * for the proof is cwork/cwork/fp-band1/sim/fn_0828f5bc__0828f5bc.c.
 */
/*
 * fn_0828f5bc — S865 CM4 image, flash 0x0828F5BC, 116 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0828f5bc  push {r0, r1, r2, r4, r5, r6, r7, lr}
 *   0x0828f5be  mov r7, r0
 *   0x0828f5c0  mov r5, r1
 *   0x0828f5c2  mov r4, r2
 *   0x0828f5c4  bl #0x828d860
 *   0x0828f5c8  mov r6, r0
 *   0x0828f5ca  cbnz r7, #0x828f5d2
 *   0x0828f5cc  movs r0, #0
 *   0x0828f5ce  add sp, #0xc
 *   0x0828f5d0  pop {r4, r5, r6, r7, pc}
 *   0x0828f5d2  ldrb.w r3, [r4, #0x29]
 *   0x0828f5d6  ldr r1, [pc, #0x58]
 *   0x0828f5d8  ldr r0, [pc, #0x58]
 *   0x0828f5da  strd r4, r3, [sp]
 *   0x0828f5de  movs r2, #3
 *   0x0828f5e0  mov r3, r5
 *   0x0828f5e2  bl #0x81fc310
 *   0x0828f5e6  ldrb.w r3, [r4, #0x29]
 *   0x0828f5ea  cmp r3, #1
 *   0x0828f5ec  bne #0x828f5cc
 *   0x0828f5ee  subs r5, #0x60
 *   0x0828f5f0  eors r5, r4
 *   0x0828f5f2  uxth r5, r5
 *   0x0828f5f4  cbz r5, #0x828f606
 *   0x0828f5f6  ldr r2, [pc, #0x40]
 *   0x0828f5f8  movw r3, #0x579
 *   0x0828f5fc  add.w r1, r2, #0x57
 *   0x0828f600  movs r0, #0
 *   0x0828f602  bl #0x81fc7fc
 *   0x0828f606  ldrh.w r5, [r4, #0x8c]
 *   0x0828f60a  cbnz r5, #0x828f62c
 *   0x0828f60c  mov.w r3, #0x102
 *   0x0828f610  strh.w r3, [r4, #0x8c]
 *   0x0828f614  mov r1, r6
 *   0x0828f616  mov r0, r4
 *   0x0828f618  bl #0x828f5a4
 *   0x0828f61c  cmp r0, #0
 *   0x0828f61e  bne #0x828f5ce
 *   0x0828f620  cmp r5, #0
 *   0x0828f622  bne #0x828f5ce
 *   0x0828f624  movs r3, #1
 *   0x0828f626  strb.w r3, [r4, #0x8e]
 *   0x0828f62a  b #0x828f5ce
 *   0x0828f62c  movs r5, #1
 *   0x0828f62e  b #0x828f614
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828d860(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828f5a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0828f5bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828f5bc;
L0828f5bc:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r0;
    r5 = r1;
    r4 = r2;
    r0 = ext_0828d860(r0, r1, r2, r3);
    r6 = r0;
    if (r7 != 0) goto L0828f5d2;
L0828f5cc:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828f5ce:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828f5d2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41));
    r1 = 0x06035368u;
    r0 = 0x0830F7D5u;
    *(volatile uint32_t *)((_frame + 992)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828f5cc;
L0828f5ee:
    { int64_t _d = (int64_t)(r5) - (0x00000060u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000060u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = (r5 ^ r4);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 & 0xFFFFu;
    if (r5 == 0) goto L0828f606;
L0828f5f6:
    r2 = 0x060E2768u;
    r3 = 0x0579u;
    r1 = r2 + 0x00000057u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0828f606:
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 140));
    if (r5 != 0) goto L0828f62c;
L0828f60c:
    r3 = 0x00000102u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 140)) = (uint16_t)r3;
L0828f614:
    r1 = r6;
    r0 = r4;
    r0 = ext_0828f5a4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828f5ce;
L0828f620:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828f5ce;
L0828f624:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 142)) = (uint8_t)r3;
    goto L0828f5ce;
L0828f62c:
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828f614;
    return r0;
}
