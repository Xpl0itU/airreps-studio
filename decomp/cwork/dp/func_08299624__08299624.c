/*
 * func_08299624 — S865 CM4 image, flash 0x08299624, 536 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08299624  push {r4, lr}
 *   0x08299626  movs r1, #1
 *   0x08299628  movs r0, #0x64
 *   0x0829962a  bl #0x8309c10
 *   0x0829962e  movs r1, #0x2e
 *   0x08299630  movs r0, #0xd
 *   0x08299632  bl #0x8309c10
 *   0x08299636  movs r1, #0xf6
 *   0x08299638  movs r0, #0xe
 *   0x0829963a  bl #0x8309c10
 *   0x0829963e  movs r1, #0x27
 *   0x08299640  movs r0, #0xf
 *   0x08299642  bl #0x8309c10
 *   0x08299646  movs r1, #0x64
 *   0x08299648  movs r0, #0x10
 *   0x0829964a  bl #0x8309c10
 *   0x0829964e  movs r1, #0x26
 *   0x08299650  movs r0, #0x11
 *   0x08299652  bl #0x8309c10
 *   0x08299656  movs r1, #0x28
 *   0x08299658  movs r0, #0x12
 *   0x0829965a  bl #0x8309c10
 *   0x0829965e  movs r1, #2
 *   0x08299660  movs r0, #0x13
 *   0x08299662  bl #0x8309c10
 *   0x08299666  movs r1, #0x70
 *   0x08299668  movs r0, #0x14
 *   0x0829966a  bl #0x8309c10
 *   0x0829966e  movs r1, #9
 *   0x08299670  movs r0, #0
 *   0x08299672  bl #0x8309c10
 *   0x08299676  movs r2, #5
 *   0x08299678  mov r1, r2
 *   0x0829967a  movs r0, #0x90
 *   0x0829967c  bl #0x830a1a0
 *   0x08299680  cmp r0, #0
 *   0x08299682  beq #0x8299676
 *   0x08299684  movs r1, #0xb0
 *   0x08299686  mov.w r0, #0x1ac
 *   0x0829968a  bl #0x8309c10
 *   0x0829968e  movs r1, #3
 *   0x08299690  movs r0, #4
 *   0x08299692  bl #0x8309c10
 *   0x08299696  movs r1, #0x3d
 *   0x08299698  movs r0, #6
 *   0x0829969a  bl #0x8309c10
 *   0x0829969e  movs r1, #0x60
 *   0x082996a0  mov.w r0, #0x16e
 *   0x082996a4  bl #0x8309c10
 *   0x082996a8  movs r1, #0x3d
 *   0x082996aa  movs r0, #0
 *   0x082996ac  bl #0x8309c10
 *   0x082996b0  movs r0, #0x32
 *   0x082996b2  bl #0x81fd1ae
 *   0x082996b6  movs r1, #0x3f
 *   0x082996b8  movs r0, #0
 *   0x082996ba  bl #0x8309c10
 *   0x082996be  movs r0, #0xa
 *   0x082996c0  bl #0x81fd1ae
 *   0x082996c4  ldr r3, [pc, #0x174]
 *   0x082996c6  ldr r2, [r3]
 *   0x082996c8  orr r2, r2, #0x10
 *   0x082996cc  str r2, [r3]
 *   0x082996ce  ldr r2, [r3]
 *   0x082996d0  orr r2, r2, #8
 *   0x082996d4  str r2, [r3]
 *   0x082996d6  mov.w r2, #-0x4f000000
 *   0x082996da  ldr r1, [r2]
 *   0x082996dc  bic r1, r1, #0x30
 *   0x082996e0  str r1, [r2]
 *   0x082996e2  ldr r1, [r2]
 *   0x082996e4  bic r1, r1, #0x10000000
 *   0x082996e8  str r1, [r2]
 *   0x082996ea  ldr r2, [r3]
 *   0x082996ec  bic r2, r2, #0x100
 *   0x082996f0  str r2, [r3]
 *   0x082996f2  ldr r2, [r3]
 *   0x082996f4  bic r2, r2, #0x80
 *   0x082996f8  str r2, [r3]
 *   0x082996fa  ldr.w r2, [r3, #0x5d4]
 *   0x082996fe  orr r2, r2, #0x80000000
 *   0x08299702  str.w r2, [r3, #0x5d4]
 *   0x08299706  ldr.w r2, [r3, #0x5d4]
 *   0x0829970a  bic r2, r2, #0x40000000
 *   0x0829970e  str.w r2, [r3, #0x5d4]
 *   0x08299712  ldr.w r2, [r3, #0x5d4]
 *   0x08299716  orr r2, r2, #0x20000000
 *   0x0829971a  str.w r2, [r3, #0x5d4]
 *   0x0829971e  ldr.w r2, [r3, #0x5c0]
 *   0x08299722  orr r2, r2, #1
 *   0x08299726  add.w r3, r3, #0x5c0
 *   0x0829972a  str r2, [r3]
 *   0x0829972c  ldr r2, [r3]
 *   0x0829972e  cmp r2, #0
 *   0x08299730  bge #0x829972c
 *   0x08299732  ldr r0, [pc, #0x10c]
 *   0x08299734  ldr r4, [pc, #0x10c]
 *   0x08299736  ldr r3, [r4]
 *   0x08299738  ldr r2, [r0]
 *   0x0829973a  ubfx r1, r3, #0x18, #6
 *   0x0829973e  bic r2, r2, #0x3f000000
 *   0x08299742  and r3, r3, #0x3f000000
 *   0x08299746  orrs r3, r2
 *   0x08299748  str r3, [r0]
 *   0x0829974a  subs r3, r1, #1
 *   0x0829974c  cmp r3, #0x3f
 *   0x0829974e  ldr r2, [pc, #0xf8]
 *   0x08299750  it hs
 *   0x08299752  movs r1, #0x20
 *   0x08299754  str r1, [r2]
 *   0x08299756  ldr r3, [r4]
 *   0x08299758  ldr r4, [r0]
 *   0x0829975a  ubfx r1, r3, #0x10, #6
 *   0x0829975e  bic r4, r4, #0x3f0000
 *   0x08299762  and r3, r3, #0x3f0000
 *   0x08299766  orrs r3, r4
 *   0x08299768  str r3, [r0]
 *   0x0829976a  subs r3, r1, #1
 *   0x0829976c  cmp r3, #0x3f
 *   0x0829976e  it hs
 *   0x08299770  movs r1, #0x20
 *   0x08299772  ldr r3, [pc, #0xd8]
 *   0x08299774  str r1, [r2, #4]
 *   0x08299776  ldr r1, [r3]
 *   0x08299778  bic r1, r1, #1
 *   0x0829977c  str r1, [r3]
 *   0x0829977e  ldr r1, [pc, #0xd0]
 *   0x08299780  ldr r0, [r1]
 *   0x08299782  bic r0, r0, #0x80000000
 *   0x08299786  str r0, [r1]
 *   0x08299788  ldr r0, [r1]
 *   0x0829978a  orr r0, r0, #0x40000000
 *   0x0829978e  str r0, [r1]
 *   0x08299790  ldr r1, [r3]
 *   0x08299792  orr r1, r1, #1
 *   0x08299796  str r1, [r3]
 *   0x08299798  ldr r1, [r3]
 *   0x0829979a  cmp r1, #0
 *   0x0829979c  bge #0x8299798
 *   0x0829979e  ldr r0, [pc, #0xa0]
 *   0x082997a0  ldr r4, [pc, #0xa0]
 *   0x082997a2  ldr r3, [r4]
 *   0x082997a4  ldr r1, [r0]
 *   0x082997a6  and r3, r3, #0x1f
 *   0x082997aa  bic r1, r1, #0x1f
 *   0x082997ae  orrs r1, r3
 *   0x082997b0  str r1, [r0]
 *   0x082997b2  subs r1, r3, #1
 *   0x082997b4  cmp r1, #0x1e
 *   0x082997b6  it hs
 *   0x082997b8  movs r3, #0xf
 *   0x082997ba  str r3, [r2, #8]
 *   0x082997bc  ldr r3, [r4]
 *   0x082997be  ldr r4, [r0]
 *   0x082997c0  ubfx r1, r3, #8, #5
 *   0x082997c4  bic r4, r4, #0x1f00
 *   0x082997c8  and r3, r3, #0x1f00
 *   0x082997cc  orrs r3, r4
 *   0x082997ce  str r3, [r0]
 *   0x082997d0  subs r3, r1, #1
 *   0x082997d2  cmp r3, #0x1e
 *   0x082997d4  it hs
 *   0x082997d6  movs r1, #0xf
 *   0x082997d8  str r1, [r2, #0xc]
 *   0x082997da  ldr r2, [pc, #0x70]
 *   0x082997dc  ldr r3, [r2]
 *   0x082997de  bic r3, r3, #1
 *   0x082997e2  str r3, [r2]
 *   0x082997e4  ldr r3, [pc, #0x54]
 *   0x082997e6  ldr r2, [r3]
 *   0x082997e8  orr r2, r2, #0x100
 *   0x082997ec  str r2, [r3]
 *   0x082997ee  ldr r2, [r3]
 *   0x082997f0  orr r2, r2, #0x80
 *   0x082997f4  str r2, [r3]
 *   0x082997f6  ldr r2, [r3]
 *   0x082997f8  orr r2, r2, #0x10
 *   0x082997fc  str r2, [r3]
 *   0x082997fe  ldr r2, [r3]
 *   0x08299800  orr r2, r2, #8
 *   0x08299804  str r2, [r3]
 *   0x08299806  movs r1, #0xaa
 *   0x08299808  movs r0, #0xc4
 *   0x0829980a  bl #0x8309c10
 *   0x0829980e  movs r1, #0x20
 *   0x08299810  movs r0, #0
 *   0x08299812  bl #0x8309c10
 *   0x08299816  movs r1, #0
 *   0x08299818  mov r0, r1
 *   0x0829981a  bl #0x8309c10
 *   0x0829981e  movs r1, #0x3f
 *   0x08299820  movs r0, #4
 *   0x08299822  bl #0x8309c10
 *   0x08299826  movs r1, #0x3b
 *   0x08299828  movs r0, #6
 *   0x0829982a  bl #0x8309c10
 *   0x0829982e  pop.w {r4, lr}
 *   0x08299832  movs r1, #0
 *   0x08299834  mov.w r0, #0x16e
 *   0x08299838  b.w #0x8309c10
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd1ae(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309c10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a1a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08299624(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08299624;
L08299624:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000064u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309c10(r0, r1, r2, r3);
    r1 = 0x0000002Eu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309c10(r0, r1, r2, r3);
    r1 = 0x000000F6u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309c10(r0, r1, r2, r3);
    r1 = 0x00000027u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309c10(r0, r1, r2, r3);
    r1 = 0x00000064u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000010u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309c10(r0, r1, r2, r3);
    r1 = 0x00000026u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000011u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309c10(r0, r1, r2, r3);
    r1 = 0x00000028u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000012u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309c10(r0, r1, r2, r3);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000013u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309c10(r0, r1, r2, r3);
    r1 = 0x00000070u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309c10(r0, r1, r2, r3);
    r1 = 0x00000009u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309c10(r0, r1, r2, r3);
L08299676:
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    r0 = 0x00000090u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a1a0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08299676;
L08299684:
    r1 = 0x000000B0u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x000001ACu;
    r0 = ext_08309c10(r0, r1, r2, r3);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309c10(r0, r1, r2, r3);
    r1 = 0x0000003Du;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309c10(r0, r1, r2, r3);
    r1 = 0x00000060u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000016Eu;
    r0 = ext_08309c10(r0, r1, r2, r3);
    r1 = 0x0000003Du;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309c10(r0, r1, r2, r3);
    r0 = 0x00000032u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd1ae(r0, r1, r2, r3);
    r1 = 0x0000003Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309c10(r0, r1, r2, r3);
    r0 = 0x0000000Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd1ae(r0, r1, r2, r3);
    r3 = 0xB1000080u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = (r2 | 0x00000010u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = (r2 | 0x00000008u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = 0xB1000000u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r1 = (r1 & ~0x00000030u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r1 = (r1 & ~0x10000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = (r2 & ~0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = (r2 & ~0x00000080u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1492));
    r2 = (r2 | 0x80000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1492)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1492));
    r2 = (r2 & ~0x40000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1492)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1492));
    r2 = (r2 | 0x20000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1492)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1472));
    r2 = (r2 | 0x00000001u);
    r3 = r3 + 0x000005C0u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
L0829972c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L0829972c;
L08299732:
    r0 = 0xB100064Cu;
    r4 = 0xB1000648u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = (r3 >> 24) & 0x0000003Fu;
    r2 = (r2 & ~0x3F000000u);
    r3 = (r3 & 0x3F000000u);
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x0000003Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x14241B1Cu;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r1 = 0x00000020u;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r1;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = (r3 >> 16) & 0x0000003Fu;
    r4 = (r4 & ~0x003F0000u);
    r3 = (r3 & 0x003F0000u);
    r3 = (r3 | r4);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x0000003Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r1 = 0x00000020u;
    }
    r3 = 0xB1000640u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = (r1 & ~0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r1;
    r1 = 0xB1000654u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r0 = (r0 & ~0x80000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r0 = (r0 | 0x40000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r0;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = (r1 | 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r1;
L08299798:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L08299798;
L0829979e:
    r0 = 0xB100064Cu;
    r4 = 0xB1000648u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = (r3 & 0x0000001Fu);
    r1 = (r1 & ~0x0000001Fu);
    r1 = (r1 | r3);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r1;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r1) - (0x0000001Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000001Eu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r3 = 0x0000000Fu;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = (r3 >> 8) & 0x0000001Fu;
    r4 = (r4 & ~0x00001F00u);
    r3 = (r3 & 0x00001F00u);
    r3 = (r3 | r4);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x0000001Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Eu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r1 = 0x0000000Fu;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 12)) = (uint32_t)r1;
    r2 = 0xB1000640u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = (r3 & ~0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r3 = 0xB1000080u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = (r2 | 0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = (r2 | 0x00000080u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = (r2 | 0x00000010u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = (r2 | 0x00000008u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r1 = 0x000000AAu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x000000C4u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309c10(r0, r1, r2, r3);
    r1 = 0x00000020u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309c10(r0, r1, r2, r3);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    r0 = ext_08309c10(r0, r1, r2, r3);
    r1 = 0x0000003Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309c10(r0, r1, r2, r3);
    r1 = 0x0000003Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309c10(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000016Eu;
    return ext_08309c10(r0, r1, r2, r3);
    return r0;
}
