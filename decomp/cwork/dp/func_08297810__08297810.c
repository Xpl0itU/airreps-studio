/*
 * func_08297810 — S865 CM4 image, flash 0x08297810, 678 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08297810  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08297814  ldr r1, [pc, #0x2a0]
 *   0x08297816  ldr r0, [pc, #0x2a4]
 *   0x08297818  ldr r4, [pc, #0x2a4]
 *   0x0829781a  ldr r6, [pc, #0x2a8]
 *   0x0829781c  sub sp, #0x14
 *   0x0829781e  movs r2, #0
 *   0x08297820  bl #0x81fc2e4
 *   0x08297824  ldr r3, [pc, #0x2a0]
 *   0x08297826  ldr r2, [r4]
 *   0x08297828  ldr r3, [r3]
 *   0x0829782a  ldr r0, [r6]
 *   0x0829782c  mov.w r1, #0x800
 *   0x08297830  blx r3
 *   0x08297832  ldr r3, [r4]
 *   0x08297834  add r3, r0
 *   0x08297836  mov r5, r0
 *   0x08297838  str r3, [r4]
 *   0x0829783a  cbz r0, #0x8297872
 *   0x0829783c  ldr r1, [pc, #0x28c]
 *   0x0829783e  ldr r0, [pc, #0x290]
 *   0x08297840  ldr.w r8, [pc, #0x2e0]
 *   0x08297844  ldr.w sb, [pc, #0x288]
 *   0x08297848  ldr.w sl, [pc, #0x2dc]
 *   0x0829784c  bl #0x81fc270
 *   0x08297850  ldr r1, [pc, #0x280]
 *   0x08297852  ldr r0, [pc, #0x268]
 *   0x08297854  movs r2, #0
 *   0x08297856  bl #0x81fc310
 *   0x0829785a  movs r7, #0
 *   0x0829785c  cmp r7, r5
 *   0x0829785e  bne #0x829789e
 *   0x08297860  ldr r1, [pc, #0x274]
 *   0x08297862  ldr r0, [pc, #0x26c]
 *   0x08297864  bl #0x81fc270
 *   0x08297868  ldr r1, [pc, #0x270]
 *   0x0829786a  ldr r0, [pc, #0x250]
 *   0x0829786c  movs r2, #0
 *   0x0829786e  bl #0x81fc310
 *   0x08297872  mov r2, r5
 *   0x08297874  ldr r1, [pc, #0x268]
 *   0x08297876  ldr r0, [pc, #0x258]
 *   0x08297878  bl #0x81fc270
 *   0x0829787c  ldr r1, [pc, #0x264]
 *   0x0829787e  ldr r0, [pc, #0x250]
 *   0x08297880  bl #0x81fc270
 *   0x08297884  ldr r2, [r4]
 *   0x08297886  cmp r2, #2
 *   0x08297888  bne #0x8297956
 *   0x0829788a  ldr.w sb, [pc, #0x29c]
 *   0x0829788e  ldr.w sl, [pc, #0x22c]
 *   0x08297892  ldr.w fp, [pc, #0x298]
 *   0x08297896  mov.w r8, #0
 *   0x0829789a  movs r7, #1
 *   0x0829789c  b #0x82978e4
 *   0x0829789e  ldr r3, [r6]
 *   0x082978a0  mov r1, r8
 *   0x082978a2  ldrb r2, [r3, r7]
 *   0x082978a4  mov r0, sb
 *   0x082978a6  bl #0x81fc270
 *   0x082978aa  ldr r3, [r6]
 *   0x082978ac  ldr r0, [pc, #0x20c]
 *   0x082978ae  ldrb r3, [r3, r7]
 *   0x082978b0  movs r2, #1
 *   0x082978b2  mov r1, sl
 *   0x082978b4  bl #0x81fc310
 *   0x082978b8  adds r7, #1
 *   0x082978ba  b #0x829785c
 *   0x082978bc  ldr r3, [r6]
 *   0x082978be  movs r2, #1
 *   0x082978c0  ldrb r3, [r3, r5]
 *   0x082978c2  mov r1, sb
 *   0x082978c4  mov r0, sl
 *   0x082978c6  bl #0x81fc310
 *   0x082978ca  ldr r3, [r6]
 *   0x082978cc  ldr r0, [pc, #0x200]
 *   0x082978ce  ldrb r2, [r3, r5]
 *   0x082978d0  mov r1, fp
 *   0x082978d2  bl #0x81fc270
 *   0x082978d6  ldr r3, [r6]
 *   0x082978d8  ldrb r3, [r3, r5]
 *   0x082978da  cmp r3, #0xff
 *   0x082978dc  it ne
 *   0x082978de  movs r7, #0
 *   0x082978e0  add.w r8, r8, #1
 *   0x082978e4  ldr r3, [r4]
 *   0x082978e6  uxtb.w r5, r8
 *   0x082978ea  cmp r3, r5
 *   0x082978ec  bhi #0x82978bc
 *   0x082978ee  cbz r7, #0x82978fe
 *   0x082978f0  ldr r3, [pc, #0x1f4]
 *   0x082978f2  ldr r3, [r3]
 *   0x082978f4  cbz r3, #0x82978fe
 *   0x082978f6  movs r0, #0
 *   0x082978f8  blx r3
 *   0x082978fa  movs r3, #0
 *   0x082978fc  str r3, [r4]
 *   0x082978fe  ldr r1, [pc, #0x1ec]
 *   0x08297900  ldr r0, [pc, #0x1cc]
 *   0x08297902  ldr.w sl, [pc, #0x1cc]
 *   0x08297906  bl #0x81fc270
 *   0x0829790a  mov.w fp, #0
 *   0x0829790e  mov.w sb, #2
 *   0x08297912  mov r5, fp
 *   0x08297914  mov r7, fp
 *   0x08297916  ldr r3, [r4]
 *   0x08297918  cmp r3, r7
 *   0x0829791a  bls #0x82979ca
 *   0x0829791c  sub.w r8, r3, r7
 *   0x08297920  ldr r3, [r6]
 *   0x08297922  ldr r1, [pc, #0x1cc]
 *   0x08297924  adds r2, r3, r7
 *   0x08297926  mov r0, sl
 *   0x08297928  strd r2, r3, [sp, #8]
 *   0x0829792c  bl #0x81fc270
 *   0x08297930  ldr r3, [sp, #0xc]
 *   0x08297932  ldrb r3, [r3, r7]
 *   0x08297934  cmp r3, #1
 *   0x08297936  bne #0x82979d0
 *   0x08297938  ldr r1, [pc, #0x1b8]
 *   0x0829793a  mov r0, sl
 *   0x0829793c  bl #0x81fc270
 *   0x08297940  cmp.w r8, #3
 *   0x08297944  bhi #0x8297982
 *   0x08297946  ldr r1, [pc, #0x1b0]
 *   0x08297948  movs r2, #0
 *   0x0829794a  ldr r0, [pc, #0x170]
 *   0x0829794c  add sp, #0x14
 *   0x0829794e  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08297952  b.w #0x81fc2e4
 *   0x08297956  cmp r2, #3
 *   0x08297958  bne #0x82978fe
 *   0x0829795a  ldr r5, [r6]
 *   0x0829795c  movs r1, #0
 *   0x0829795e  movs r3, #1
 *   0x08297960  uxtb r0, r1
 *   0x08297962  cmp r2, r0
 *   0x08297964  bhi #0x8297976
 *   0x08297966  cmp r3, #0
 *   0x08297968  beq #0x82978fe
 *   0x0829796a  ldr r3, [pc, #0x17c]
 *   0x0829796c  ldr r3, [r3]
 *   0x0829796e  cmp r3, #0
 *   0x08297970  beq #0x82978fe
 *   0x08297972  movs r0, #1
 *   0x08297974  b #0x82978f8
 *   0x08297976  ldrb r0, [r5, r0]
 *   0x08297978  cmp r0, #0xff
 *   0x0829797a  it ne
 *   0x0829797c  movs r3, #0
 *   0x0829797e  adds r1, #1
 *   0x08297980  b #0x8297960
 *   0x08297982  ldr r3, [sp, #8]
 *   0x08297984  ldrb r5, [r3, #3]
 *   0x08297986  mov.w sb, #2
 *   0x0829798a  adds r5, #4
 *   0x0829798c  mov r3, r5
 *   0x0829798e  movs r2, #1
 *   0x08297990  ldr r1, [pc, #0x168]
 *   0x08297992  ldr r0, [pc, #0x128]
 *   0x08297994  bl #0x81fc2e4
 *   0x08297998  adds r3, r7, r5
 *   0x0829799a  str r3, [sp, #0xc]
 *   0x0829799c  ldr r3, [r4]
 *   0x0829799e  adds r2, r7, r5
 *   0x082979a0  cmp r2, r3
 *   0x082979a2  bls #0x8297a30
 *   0x082979a4  ldr r0, [r6]
 *   0x082979a6  mov r2, r8
 *   0x082979a8  adds r1, r0, r7
 *   0x082979aa  bl #0x8283798
 *   0x082979ae  ldr r1, [pc, #0x150]
 *   0x082979b0  ldr r0, [pc, #0x11c]
 *   0x082979b2  bl #0x81fc270
 *   0x082979b6  mov r3, r8
 *   0x082979b8  ldr r1, [pc, #0x148]
 *   0x082979ba  ldr r0, [pc, #0x100]
 *   0x082979bc  str r5, [sp]
 *   0x082979be  movs r2, #2
 *   0x082979c0  bl #0x81fc2e4
 *   0x082979c4  ldr r3, [r4]
 *   0x082979c6  subs r7, r3, r7
 *   0x082979c8  str r7, [r4]
 *   0x082979ca  add sp, #0x14
 *   0x082979cc  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082979d0  cmp r3, #2
 *   0x082979d2  bne #0x82979f6
 *   0x082979d4  ldr r1, [pc, #0x130]
 *   0x082979d6  mov r0, sl
 *   0x082979d8  bl #0x81fc270
 *   0x082979dc  cmp.w r8, #4
 *   0x082979e0  bhi #0x82979e8
 *   0x082979e2  ldr r1, [pc, #0x128]
 *   0x082979e4  movs r2, #0
 *   0x082979e6  b #0x829794a
 *   0x082979e8  ldr r3, [sp, #8]
 *   0x082979ea  ldrh.w r5, [r3, #3]
 *   0x082979ee  mov.w sb, #1
 *   0x082979f2  adds r5, #5
 *   0x082979f4  b #0x829798c
 *   0x082979f6  cmp r3, #5
 *   0x082979f8  bne #0x8297a16
 *   0x082979fa  ldr r1, [pc, #0x114]
 *   0x082979fc  mov r0, sl
 *   0x082979fe  bl #0x81fc270
 *   0x08297a02  cmp.w r8, #4
 *   0x08297a06  bls #0x82979ca
 *   0x08297a08  ldr r3, [sp, #8]
 *   0x08297a0a  ldrh.w r5, [r3, #3]
 *   0x08297a0e  mov.w sb, #4
 *   0x08297a12  adds r5, #5
 *   0x08297a14  b #0x829798c
 *   0x08297a16  ldr r1, [pc, #0xfc]
 *   0x08297a18  ldr r0, [pc, #0xa0]
 *   0x08297a1a  movs r2, #1
 *   0x08297a1c  bl #0x81fc2e4
 *   0x08297a20  ldr r2, [pc, #0xf4]
 *   0x08297a22  movs r3, #0xd0
 *   0x08297a24  add.w r1, r2, #0x5a
 *   0x08297a28  movs r0, #0
 *   0x08297a2a  bl #0x81fc7fc
 *   0x08297a2e  b #0x829798c
 *   0x08297a30  itt eq
 *   0x08297a32  movs r3, #0
 *   0x08297a34  str r3, [r4]
 *   0x08297a36  ldr r3, [r4]
 *   0x08297a38  ldr r1, [pc, #0xe0]
 *   0x08297a3a  ldr r0, [pc, #0x80]
 *   0x08297a3c  movs r2, #1
 *   0x08297a3e  bl #0x81fc2e4
 *   0x08297a42  mov r1, r5
 *   0x08297a44  movs r0, #0
 *   0x08297a46  bl #0x8281af0
 *   0x08297a4a  mov r7, r0
 *   0x08297a4c  cbnz r0, #0x8297a54
 *   0x08297a4e  ldr r1, [pc, #0xd0]
 *   0x08297a50  mov r2, r0
 *   0x08297a52  b #0x829794a
 *   0x08297a54  ldr r1, [sp, #8]
 *   0x08297a56  mov r2, r5
 *   0x08297a58  bl #0x8283798
 *   0x08297a5c  mov r2, r5
 *   0x08297a5e  mov r1, r7
 *   0x08297a60  movs r0, #0
 *   0x08297a62  bl #0x81fc368
 *   0x08297a66  bl #0x829688c
 *   0x08297a6a  and r2, sb, #5
 *   0x08297a6e  cmp r2, #1
 *   0x08297a70  bne #0x8297a98
 *   0x08297a72  ldr.w r8, [pc, #0xbc]
 *   0x08297a76  ldr.w r0, [r8]
 *   0x08297a7a  sub.w r1, r7, #0x13
 *   0x08297a7e  adds r0, #4
 *   0x08297a80  bl #0x8281ea4
 *   0x08297a84  ldr.w fp, [r8]
 *   0x08297a88  bl #0x82968cc
 *   0x08297a8c  mov r1, fp
 *   0x08297a8e  mov r0, sb
 *   0x08297a90  bl #0x82e6628
 *   0x08297a94  ldr r7, [sp, #0xc]
 *   0x08297a96  b #0x8297916
 *   0x08297a98  cmp.w sb, #2
 *   0x08297a9c  bne #0x8297aaa
 *   0x08297a9e  ldr.w r8, [pc, #0x94]
 *   0x08297aa2  ldr.w r0, [r8]
 *   0x08297aa6  movs r2, #1
 *   0x08297aa8  b #0x8297a7a
 *   0x08297aaa  cmp.w sb, #4
 *   0x08297aae  bne #0x8297a88
 *   0x08297ab0  ldr.w r8, [pc, #0x84]
 *   0x08297ab4  b #0x8297aa2
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc270(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc368(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281af0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829688c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082968cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e6628(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08297810(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08297810;
L08297810:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x0605054Cu;
    r0 = 0x0830F84Du;
    r4 = 0x14241A3Cu;
    r6 = 0x14241A20u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x14241A0Cu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x00000800u;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = r3 + r0;
    r5 = r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    if (r0 == 0) goto L08297872;
L0829783c:
    r1 = 0x0832E71Du;
    r0 = 0x0832E72Bu;
    r8 = 0x08331632u;
    r9 = 0x0832E72Bu;
    r10 = 0x0604E56Bu;
    r0 = ext_081fc270(r0, r1, r2, r3);
    r1 = 0x0604EDA9u;
    r0 = 0x0830F84Du;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829785c:
    { int64_t _d = (int64_t)(r7) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r5)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829789e;
L08297860:
    r1 = 0x0832E733u;
    r0 = 0x0832E72Bu;
    r0 = ext_081fc270(r0, r1, r2, r3);
    r1 = 0x0604ED48u;
    r0 = 0x0830F84Du;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
L08297872:
    r2 = r5;
    r1 = 0x0832E743u;
    r0 = 0x0832E72Bu;
    r0 = ext_081fc270(r0, r1, r2, r3);
    r1 = 0x0832E758u;
    r0 = 0x0832E72Bu;
    r0 = ext_081fc270(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08297956;
L0829788a:
    r9 = 0x0604E56Bu;
    r10 = 0x0830F84Du;
    r11 = 0x083177B5u;
    r8 = 0x00000000u;
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082978e4;
L0829789e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = r8;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r7));
    r0 = r9;
    r0 = ext_081fc270(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = 0x0830F84Du;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r7));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r10;
    r0 = ext_081fc310(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L0829785c;
L082978bc:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r5));
    r1 = r9;
    r0 = r10;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = 0x0832E72Bu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r5));
    r1 = r11;
    r0 = ext_081fc270(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r5));
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r7 = 0x00000000u;
    }
    r8 = r8 + 0x00000001u;
L082978e4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r5 = r8 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082978bc;
L082978ee:
    if (r7 == 0) goto L082978fe;
L082978f0:
    r3 = 0x14241A28u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L082978fe;
L082978f6:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082978f8:
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
L082978fe:
    r1 = 0x0832BBFFu;
    r0 = 0x0832E72Bu;
    r10 = 0x0832E72Bu;
    r0 = ext_081fc270(r0, r1, r2, r3);
    r11 = 0x00000000u;
    r9 = 0x00000002u;
    r5 = r11;
    r7 = r11;
L08297916:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082979ca;
L0829791c:
    r8 = r3 - r7;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x0832E765u;
    { uint64_t _s = (uint64_t)(r3) + (r7);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r10;
    *(volatile uint32_t *)((_frame + 976)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r3;
    r0 = ext_081fc270(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r7));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082979d0;
L08297938:
    r1 = 0x0832E779u;
    r0 = r10;
    r0 = ext_081fc270(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r8) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000003u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08297982;
L08297946:
    r1 = 0x0605044Eu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829794a:
    r0 = 0x0830F84Du;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_081fc2e4(r0, r1, r2, r3);
L08297956:
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082978fe;
L0829795a:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08297960:
    r0 = r1 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08297976;
L08297966:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082978fe;
L0829796a:
    r3 = 0x14241A28u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082978fe;
L08297972:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082978f8;
L08297976:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r0));
    { int64_t _d = (int64_t)(r0) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000FFu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000000u;
    }
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L08297960;
L08297982:
    r3 = *(volatile uint32_t *)((_frame + 976));
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    r9 = 0x00000002u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
L0829798c:
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060503A3u;
    r0 = 0x0830F84Du;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r7) + (r5);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { uint64_t _s = (uint64_t)(r7) + (r5);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08297a30;
L082979a4:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = r8;
    { uint64_t _s = (uint64_t)(r0) + (r7);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = 0x0832E794u;
    r0 = 0x0832E72Bu;
    r0 = ext_081fc270(r0, r1, r2, r3);
    r3 = r8;
    r1 = 0x06050351u;
    r0 = 0x0830F84Du;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r7;
L082979ca:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082979d0:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082979f6;
L082979d4:
    r1 = 0x0832E782u;
    r0 = r10;
    r0 = ext_081fc270(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r8) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000004u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082979e8;
L082979e2:
    r1 = 0x06050410u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829794a;
L082979e8:
    r3 = *(volatile uint32_t *)((_frame + 976));
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    r9 = 0x00000001u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L0829798c;
L082979f6:
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08297a16;
L082979fa:
    r1 = 0x0832E78Bu;
    r0 = r10;
    r0 = ext_081fc270(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r8) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000004u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082979ca;
L08297a08:
    r3 = *(volatile uint32_t *)((_frame + 976));
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    r9 = 0x00000004u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L0829798c;
L08297a16:
    r1 = 0x060503DDu;
    r0 = 0x0830F84Du;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = 0x060E41BDu;
    r3 = 0x000000D0u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000005Au;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    goto L0829798c;
L08297a30:
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000000u;
    }
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    }
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x0605031Bu;
    r0 = 0x0830F84Du;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r1 = r5;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08281af0(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L08297a54;
L08297a4e:
    r1 = 0x060502DBu;
    r2 = r0;
    goto L0829794a;
L08297a54:
    r1 = *(volatile uint32_t *)((_frame + 976));
    r2 = r5;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = r5;
    r1 = r7;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc368(r0, r1, r2, r3);
    r0 = ext_0829688c(r0, r1, r2, r3);
    r2 = (r9 & 0x00000005u);
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08297a98;
L08297a72:
    r8 = 0x142418B4u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
L08297a7a:
    r1 = r7 - 0x00000013u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08281ea4(r0, r1, r2, r3);
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
L08297a88:
    r0 = ext_082968cc(r0, r1, r2, r3);
    r1 = r11;
    r0 = r9;
    r0 = ext_082e6628(r0, r1, r2, r3);
    r7 = *(volatile uint32_t *)((_frame + 980));
    goto L08297916;
L08297a98:
    { int64_t _d = (int64_t)(r9) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000002u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08297aaa;
L08297a9e:
    r8 = 0x14241898u;
L08297aa2:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08297a7a;
L08297aaa:
    { int64_t _d = (int64_t)(r9) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000004u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08297a88;
L08297ab0:
    r8 = 0x14241A2Cu;
    goto L08297aa2;
    return r0;
}
