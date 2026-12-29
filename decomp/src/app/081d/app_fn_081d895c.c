/*
 * app_fn_081d895c -- S865 stock function at 0x081D895C.
 *
 * C conversion (Task NC1-A, 2026-12-29) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task NC1-A run, 2026-12-29):
 * 113 formed cases completed on the original and
 * compared identical on the candidate, zero failures. Block
 * coverage 29/29 (full).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes).
 * Joint steering drew 10 case(s); steering drew 0 case(s).
 * Candidate: cwork/fp-band1/sim/fn_081d895c__081d895c.c (gen_band sim backend),
 * build gcc13@-Os; source of record
 * for the proof is cwork/cwork/fp-band1/sim/fn_081d895c__081d895c.c.
 */
/*
 * fn_081d895c — S865 CM4 image, flash 0x081D895C, 228 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x081d895c  push {r0, r1, r2, r3, r4, r5, r6, lr}
 *   0x081d895e  mov r4, r0
 *   0x081d8960  mov r0, r1
 *   0x081d8962  str r1, [sp, #0xc]
 *   0x081d8964  bl #0x81d8924
 *   0x081d8968  ldr r3, [sp, #0xc]
 *   0x081d896a  mov r2, r0
 *   0x081d896c  cmp r4, #0
 *   0x081d896e  beq #0x81d89e0
 *   0x081d8970  cmp r0, #1
 *   0x081d8972  beq #0x81d897e
 *   0x081d8974  cmp r0, #2
 *   0x081d8976  beq #0x81d89b8
 *   0x081d8978  mvn r0, #1
 *   0x081d897c  b #0x81d89aa
 *   0x081d897e  ldr r1, [pc, #0xc0]
 *   0x081d8980  ldrh r2, [r1]
 *   0x081d8982  adds r2, #1
 *   0x081d8984  sxth r2, r2
 *   0x081d8986  cmp r2, #1
 *   0x081d8988  strh r2, [r1]
 *   0x081d898a  str r2, [sp]
 *   0x081d898c  mov.w r2, #2
 *   0x081d8990  bne #0x81d89ae
 *   0x081d8992  ldr r1, [pc, #0xb0]
 *   0x081d8994  ldr r0, [pc, #0xb0]
 *   0x081d8996  bl #0x8309260
 *   0x081d899a  movs r1, #2
 *   0x081d899c  movs r0, #0xc
 *   0x081d899e  bl #0x8309710
 *   0x081d89a2  movs r0, #0x4b
 *   0x081d89a4  bl #0x83095a0
 *   0x081d89a8  movs r0, #0
 *   0x081d89aa  add sp, #0x10
 *   0x081d89ac  pop {r4, r5, r6, pc}
 *   0x081d89ae  ldr r1, [pc, #0x9c]
 *   0x081d89b0  ldr r0, [pc, #0x94]
 *   0x081d89b2  bl #0x8309260
 *   0x081d89b6  b #0x81d89a8
 *   0x081d89b8  ldr r0, [pc, #0x94]
 *   0x081d89ba  ldrh r1, [r0]
 *   0x081d89bc  adds r1, #1
 *   0x081d89be  sxth r1, r1
 *   0x081d89c0  cmp r1, #1
 *   0x081d89c2  strh r1, [r0]
 *   0x081d89c4  str r1, [sp]
 *   0x081d89c6  bne #0x81d89dc
 *   0x081d89c8  ldr r1, [pc, #0x88]
 *   0x081d89ca  ldr r0, [pc, #0x7c]
 *   0x081d89cc  bl #0x8309260
 *   0x081d89d0  movs r1, #3
 *   0x081d89d2  movs r0, #0xb
 *   0x081d89d4  bl #0x8309710
 *   0x081d89d8  movs r0, #0x4a
 *   0x081d89da  b #0x81d89a4
 *   0x081d89dc  ldr r1, [pc, #0x78]
 *   0x081d89de  b #0x81d89b0
 *   0x081d89e0  cmp r0, #1
 *   0x081d89e2  beq #0x81d89fa
 *   0x081d89e4  cmp r0, #2
 *   0x081d89e6  bne #0x81d8978
 *   0x081d89e8  ldr r6, [pc, #0x64]
 *   0x081d89ea  ldrh r0, [r6]
 *   0x081d89ec  subs r0, #1
 *   0x081d89ee  sxth r5, r0
 *   0x081d89f0  cmp r5, #0
 *   0x081d89f2  strh r5, [r6]
 *   0x081d89f4  bne #0x81d8a32
 *   0x081d89f6  movs r0, #0x4a
 *   0x081d89f8  b #0x81d8a0a
 *   0x081d89fa  ldr r6, [pc, #0x44]
 *   0x081d89fc  ldrh r0, [r6]
 *   0x081d89fe  subs r0, #1
 *   0x081d8a00  sxth r5, r0
 *   0x081d8a02  cmp r5, #0
 *   0x081d8a04  strh r5, [r6]
 *   0x081d8a06  bne #0x81d8a10
 *   0x081d8a08  movs r0, #0x4b
 *   0x081d8a0a  bl #0x83098a0
 *   0x081d8a0e  b #0x81d89a8
 *   0x081d8a10  bge #0x81d8a22
 *   0x081d8a12  ldr r1, [pc, #0x48]
 *   0x081d8a14  ldr r0, [pc, #0x30]
 *   0x081d8a16  bl #0x8309260
 *   0x081d8a1a  strh r4, [r6]
 *   0x081d8a1c  mov.w r0, #-1
 *   0x081d8a20  b #0x81d89aa
 *   0x081d8a22  ldr r1, [pc, #0x3c]
 *   0x081d8a24  str r5, [sp]
 *   0x081d8a26  movs r2, #2
 *   0x081d8a28  ldr r0, [pc, #0x1c]
 *   0x081d8a2a  bl #0x8309260
 *   0x081d8a2e  mov r0, r4
 *   0x081d8a30  b #0x81d89aa
 *   0x081d8a32  bge #0x81d8a3a
 *   0x081d8a34  ldr r1, [pc, #0x2c]
 *   0x081d8a36  movs r2, #1
 *   0x081d8a38  b #0x81d8a14
 *   0x081d8a3a  ldr r1, [pc, #0x2c]
 *   0x081d8a3c  str r5, [sp]
 *   0x081d8a3e  b #0x81d8a28
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d8924(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083095a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309710(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083098a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d895c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d895c;
L081d895c:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = r1;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r1;
    r0 = ext_081d8924(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1004));
    r2 = r0;
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d89e0;
L081d8970:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d897e;
L081d8974:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d89b8;
L081d8978:
    r0 = ~0x00000001u;
    goto L081d89aa;
L081d897e:
    r1 = 0x14209F76u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = (uint32_t)((int32_t)(r2 << 16) >> 16);
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1)) = (uint16_t)r2;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r2 = 0x00000002u;
    if (!fZ) goto L081d89ae;
L081d8992:
    r1 = 0x0600CFB8u;
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309710(r0, r1, r2, r3);
    r0 = 0x0000004Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d89a4:
    r0 = ext_083095a0(r0, r1, r2, r3);
L081d89a8:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d89aa:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L081d89ae:
    r1 = 0x0600CFF7u;
L081d89b0:
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081d89a8;
L081d89b8:
    r0 = 0x14209F78u;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = (uint32_t)((int32_t)(r1 << 16) >> 16);
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0)) = (uint16_t)r1;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r1;
    if (!fZ) goto L081d89dc;
L081d89c8:
    r1 = 0x0600D03Cu;
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309710(r0, r1, r2, r3);
    r0 = 0x0000004Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d89a4;
L081d89dc:
    r1 = 0x0600D07Bu;
    goto L081d89b0;
L081d89e0:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d89fa;
L081d89e4:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d8978;
L081d89e8:
    r6 = 0x14209F78u;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r5 = (uint32_t)((int32_t)(r0 << 16) >> 16);
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6)) = (uint16_t)r5;
    if (!fZ) goto L081d8a32;
L081d89f6:
    r0 = 0x0000004Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d8a0a;
L081d89fa:
    r6 = 0x14209F76u;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r5 = (uint32_t)((int32_t)(r0 << 16) >> 16);
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6)) = (uint16_t)r5;
    if (!fZ) goto L081d8a10;
L081d8a08:
    r0 = 0x0000004Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d8a0a:
    r0 = ext_083098a0(r0, r1, r2, r3);
    goto L081d89a8;
L081d8a10:
    if ((fN == fV)) goto L081d8a22;
L081d8a12:
    r1 = 0x0600D0C0u;
L081d8a14:
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6)) = (uint16_t)r4;
    r0 = 0xFFFFFFFFu;
    goto L081d89aa;
L081d8a22:
    r1 = 0x0600D10Eu;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d8a28:
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4;
    goto L081d89aa;
L081d8a32:
    if ((fN == fV)) goto L081d8a3a;
L081d8a34:
    r1 = 0x0600D154u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d8a14;
L081d8a3a:
    r1 = 0x0600D1A2u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r5;
    goto L081d8a28;
    return r0;
}
