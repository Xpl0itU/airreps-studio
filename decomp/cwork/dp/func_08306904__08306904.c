/*
 * func_08306904 — S865 CM4 image, flash 0x08306904, 724 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08306904  ldr r3, [pc, #4]
 *   0x08306906  ldr r0, [r3]
 *   0x08306908  b.w #0x8306910
 *   0x08306910  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08306914  sub sp, #0x34
 *   0x08306916  mov r7, r0
 *   0x08306918  bl #0x83079d8
 *   0x0830691c  ldr r1, [pc, #0x2b8]
 *   0x0830691e  ldr r6, [pc, #0x2bc]
 *   0x08306920  mov r5, r0
 *   0x08306922  mov r0, r7
 *   0x08306924  bl #0x83079c8
 *   0x08306928  mov r4, r0
 *   0x0830692a  cbnz r0, #0x830694a
 *   0x0830692c  ldr r3, [pc, #0x2b0]
 *   0x0830692e  ldr r2, [pc, #0x2b4]
 *   0x08306930  str r0, [r3]
 *   0x08306932  ldr r3, [pc, #0x2b4]
 *   0x08306934  str r0, [r3]
 *   0x08306936  ldr r3, [pc, #0x2b4]
 *   0x08306938  ldr r0, [r6]
 *   0x0830693a  strd r2, r2, [r3]
 *   0x0830693e  bl #0x8309090
 *   0x08306942  str r4, [r6]
 *   0x08306944  add sp, #0x34
 *   0x08306946  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x0830694a  ldr r1, [r6]
 *   0x0830694c  cmp r1, #0
 *   0x0830694e  bne #0x8306a10
 *   0x08306950  ldr r0, [r6]
 *   0x08306952  bl #0x8309090
 *   0x08306956  mov r0, r4
 *   0x08306958  bl #0x81cb184
 *   0x0830695c  adds r1, r0, #1
 *   0x0830695e  mov r0, r7
 *   0x08306960  bl #0x8309010
 *   0x08306964  str r0, [r6]
 *   0x08306966  cmp r0, #0
 *   0x08306968  bne #0x8306a1a
 *   0x0830696a  ldrb r3, [r4]
 *   0x0830696c  ldr r2, [pc, #0x280]
 *   0x0830696e  ldr r1, [pc, #0x284]
 *   0x08306970  cmp r3, #0x3a
 *   0x08306972  it eq
 *   0x08306974  adds r4, #1
 *   0x08306976  add r6, sp, #0x28
 *   0x08306978  mov r3, r6
 *   0x0830697a  mov r0, r4
 *   0x0830697c  bl #0x8306388
 *   0x08306980  cmp r0, #0
 *   0x08306982  ble #0x8306944
 *   0x08306984  ldr r3, [sp, #0x28]
 *   0x08306986  adds r7, r4, r3
 *   0x08306988  ldrb r3, [r4, r3]
 *   0x0830698a  cmp r3, #0x2d
 *   0x0830698c  bne #0x8306a22
 *   0x0830698e  adds r7, #1
 *   0x08306990  mov.w r4, #-1
 *   0x08306994  add.w sl, sp, #0x20
 *   0x08306998  add.w fp, sp, #0x1e
 *   0x0830699c  mov.w r8, #0
 *   0x083069a0  strd r6, sl, [sp, #4]
 *   0x083069a4  ldr r1, [pc, #0x250]
 *   0x083069a6  str r6, [sp, #0xc]
 *   0x083069a8  str.w fp, [sp]
 *   0x083069ac  mov r3, r6
 *   0x083069ae  add r2, sp, #0x1c
 *   0x083069b0  mov r0, r7
 *   0x083069b2  strh.w r8, [sp, #0x1e]
 *   0x083069b6  strh.w r8, [sp, #0x20]
 *   0x083069ba  bl #0x8306388
 *   0x083069be  cmp r0, r8
 *   0x083069c0  ble #0x8306944
 *   0x083069c2  ldrh.w r3, [sp, #0x1e]
 *   0x083069c6  ldrh.w r2, [sp, #0x20]
 *   0x083069ca  ldr.w sb, [pc, #0x238]
 *   0x083069ce  movs r1, #0x3c
 *   0x083069d0  mla r2, r1, r3, r2
 *   0x083069d4  ldrh.w r3, [sp, #0x1c]
 *   0x083069d8  mov.w r1, #0xe10
 *   0x083069dc  mla r3, r1, r3, r2
 *   0x083069e0  muls r4, r3, r4
 *   0x083069e2  str r4, [r5, #0x28]
 *   0x083069e4  ldr r4, [pc, #0x204]
 *   0x083069e6  ldr r3, [pc, #0x208]
 *   0x083069e8  str r3, [r4]
 *   0x083069ea  ldr r3, [sp, #0x28]
 *   0x083069ec  ldr r1, [pc, #0x204]
 *   0x083069ee  add r7, r3
 *   0x083069f0  mov r2, sb
 *   0x083069f2  mov r3, r6
 *   0x083069f4  mov r0, r7
 *   0x083069f6  bl #0x8306388
 *   0x083069fa  cmp r0, r8
 *   0x083069fc  bgt #0x8306a2c
 *   0x083069fe  ldr r3, [r4]
 *   0x08306a00  str r3, [r4, #4]
 *   0x08306a02  ldr r3, [pc, #0x1dc]
 *   0x08306a04  ldr r2, [r5, #0x28]
 *   0x08306a06  str r2, [r3]
 *   0x08306a08  ldr r3, [pc, #0x1dc]
 *   0x08306a0a  str.w r8, [r3]
 *   0x08306a0e  b #0x8306944
 *   0x08306a10  bl #0x81cb170
 *   0x08306a14  cmp r0, #0
 *   0x08306a16  bne #0x8306950
 *   0x08306a18  b #0x8306944
 *   0x08306a1a  mov r1, r4
 *   0x08306a1c  bl #0x83063fe
 *   0x08306a20  b #0x830696a
 *   0x08306a22  cmp r3, #0x2b
 *   0x08306a24  it eq
 *   0x08306a26  adds r7, #1
 *   0x08306a28  movs r4, #1
 *   0x08306a2a  b #0x8306994
 *   0x08306a2c  ldr r3, [sp, #0x28]
 *   0x08306a2e  str.w sb, [r4, #4]
 *   0x08306a32  adds r4, r7, r3
 *   0x08306a34  ldrb r3, [r7, r3]
 *   0x08306a36  cmp r3, #0x2d
 *   0x08306a38  bne.w #0x8306b52
 *   0x08306a3c  adds r4, #1
 *   0x08306a3e  mov.w r7, #-1
 *   0x08306a42  movs r3, #0
 *   0x08306a44  strh.w r3, [sp, #0x1c]
 *   0x08306a48  strh.w r3, [sp, #0x1e]
 *   0x08306a4c  strh.w r3, [sp, #0x20]
 *   0x08306a50  str r3, [sp, #0x28]
 *   0x08306a52  strd sl, r6, [sp, #8]
 *   0x08306a56  strd fp, r6, [sp]
 *   0x08306a5a  ldr r1, [pc, #0x19c]
 *   0x08306a5c  mov r3, r6
 *   0x08306a5e  add r2, sp, #0x1c
 *   0x08306a60  mov r0, r4
 *   0x08306a62  bl #0x8306388
 *   0x08306a66  cmp r0, #0
 *   0x08306a68  bgt #0x8306b5c
 *   0x08306a6a  ldr r7, [r5, #0x28]
 *   0x08306a6c  sub.w r7, r7, #0xe10
 *   0x08306a70  ldr r3, [sp, #0x28]
 *   0x08306a72  str r7, [r5, #0x50]
 *   0x08306a74  add r4, r3
 *   0x08306a76  mov r7, r5
 *   0x08306a78  mov.w sb, #0
 *   0x08306a7c  ldrb r3, [r4]
 *   0x08306a7e  cmp r3, #0x2c
 *   0x08306a80  it eq
 *   0x08306a82  adds r4, #1
 *   0x08306a84  ldrb.w r8, [r4]
 *   0x08306a88  cmp.w r8, #0x4d
 *   0x08306a8c  bne #0x8306b80
 *   0x08306a8e  add.w r3, sp, #0x26
 *   0x08306a92  strd r6, r3, [sp, #4]
 *   0x08306a96  add r3, sp, #0x24
 *   0x08306a98  str r3, [sp]
 *   0x08306a9a  ldr r1, [pc, #0x160]
 *   0x08306a9c  str r6, [sp, #0xc]
 *   0x08306a9e  mov r3, r6
 *   0x08306aa0  add.w r2, sp, #0x22
 *   0x08306aa4  mov r0, r4
 *   0x08306aa6  bl #0x8306388
 *   0x08306aaa  cmp r0, #3
 *   0x08306aac  bne.w #0x8306944
 *   0x08306ab0  ldrh.w r1, [sp, #0x22]
 *   0x08306ab4  subs r3, r1, #1
 *   0x08306ab6  cmp r3, #0xb
 *   0x08306ab8  bhi.w #0x8306944
 *   0x08306abc  ldrh.w r2, [sp, #0x24]
 *   0x08306ac0  subs r3, r2, #1
 *   0x08306ac2  cmp r3, #4
 *   0x08306ac4  bhi.w #0x8306944
 *   0x08306ac8  ldrh.w r3, [sp, #0x26]
 *   0x08306acc  cmp r3, #6
 *   0x08306ace  bhi.w #0x8306944
 *   0x08306ad2  strd r1, r2, [r7, #0xc]
 *   0x08306ad6  strb.w r8, [r7, #8]
 *   0x08306ada  str r3, [r7, #0x14]
 *   0x08306adc  ldr r3, [sp, #0x28]
 *   0x08306ade  add.w r8, r4, r3
 *   0x08306ae2  movs r3, #2
 *   0x08306ae4  strh.w r3, [sp, #0x1c]
 *   0x08306ae8  movs r3, #0
 *   0x08306aea  strh.w r3, [sp, #0x1e]
 *   0x08306aee  strh.w r3, [sp, #0x20]
 *   0x08306af2  str r3, [sp, #0x28]
 *   0x08306af4  ldrb.w r3, [r8]
 *   0x08306af8  cmp r3, #0x2f
 *   0x08306afa  bne #0x8306b10
 *   0x08306afc  strd sl, r6, [sp, #8]
 *   0x08306b00  strd fp, r6, [sp]
 *   0x08306b04  ldr r1, [pc, #0xf8]
 *   0x08306b06  mov r3, r6
 *   0x08306b08  add r2, sp, #0x1c
 *   0x08306b0a  mov r0, r8
 *   0x08306b0c  bl #0x8306388
 *   0x08306b10  ldrh.w r3, [sp, #0x1e]
 *   0x08306b14  ldrh.w r2, [sp, #0x20]
 *   0x08306b18  movs r1, #0x3c
 *   0x08306b1a  mla r2, r1, r3, r2
 *   0x08306b1e  ldrh.w r3, [sp, #0x1c]
 *   0x08306b22  mov.w r1, #0xe10
 *   0x08306b26  mla r3, r1, r3, r2
 *   0x08306b2a  str r3, [r7, #0x18]
 *   0x08306b2c  ldr r4, [sp, #0x28]
 *   0x08306b2e  adds r7, #0x28
 *   0x08306b30  add r4, r8
 *   0x08306b32  cmp.w sb, #0
 *   0x08306b36  beq #0x8306b7a
 *   0x08306b38  ldr r0, [r5, #4]
 *   0x08306b3a  bl #0x830679c
 *   0x08306b3e  ldr r3, [pc, #0xa0]
 *   0x08306b40  ldr r2, [r5, #0x28]
 *   0x08306b42  str r2, [r3]
 *   0x08306b44  ldr r3, [r5, #0x50]
 *   0x08306b46  subs r3, r3, r2
 *   0x08306b48  ldr r2, [pc, #0x9c]
 *   0x08306b4a  it ne
 *   0x08306b4c  movs r3, #1
 *   0x08306b4e  str r3, [r2]
 *   0x08306b50  b #0x8306944
 *   0x08306b52  cmp r3, #0x2b
 *   0x08306b54  it eq
 *   0x08306b56  adds r4, #1
 *   0x08306b58  movs r7, #1
 *   0x08306b5a  b #0x8306a42
 *   0x08306b5c  ldrh.w r3, [sp, #0x1e]
 *   0x08306b60  ldrh.w r2, [sp, #0x20]
 *   0x08306b64  movs r1, #0x3c
 *   0x08306b66  mla r2, r1, r3, r2
 *   0x08306b6a  ldrh.w r3, [sp, #0x1c]
 *   0x08306b6e  mov.w r1, #0xe10
 *   0x08306b72  mla r3, r1, r3, r2
 *   0x08306b76  muls r7, r3, r7
 *   0x08306b78  b #0x8306a70
 *   0x08306b7a  mov.w sb, #1
 *   0x08306b7e  b #0x8306a7c
 *   0x08306b80  cmp.w r8, #0x4a
 *   0x08306b84  itte eq
 *   0x08306b86  adds r4, #1
 *   0x08306b88  mov r3, r8
 *   0x08306b8a  movs r3, #0x44
 *   0x08306b8c  movs r2, #0xa
 *   0x08306b8e  add r1, sp, #0x2c
 *   0x08306b90  mov r0, r4
 *   0x08306b92  str r3, [sp, #0x14]
 *   0x08306b94  bl #0x8306788
 *   0x08306b98  ldr.w r8, [sp, #0x2c]
 *   0x08306b9c  ldr r3, [sp, #0x14]
 *   0x08306b9e  strh.w r0, [sp, #0x26]
 *   0x08306ba2  cmp r8, r4
 *   0x08306ba4  bne #0x8306bd0
 *   0x08306ba6  movs r3, #0x4d
 *   0x08306ba8  cmp.w sb, #0
 *   0x08306bac  bne #0x8306bbe
 *   0x08306bae  strb r3, [r5, #8]
 *   0x08306bb0  movs r1, #3
 *   0x08306bb2  movs r3, #2
 *   0x08306bb4  strd r1, r3, [r5, #0xc]
 *   0x08306bb8  str.w sb, [r5, #0x14]
 *   0x08306bbc  b #0x8306ae2
 *   0x08306bbe  strb.w r3, [r5, #0x30]
 *   0x08306bc2  movs r2, #0xb
 *   0x08306bc4  movs r3, #1
 *   0x08306bc6  strd r2, r3, [r5, #0x34]
 *   0x08306bca  movs r3, #0
 *   0x08306bcc  str r3, [r5, #0x3c]
 *   0x08306bce  b #0x8306ae2
 *   0x08306bd0  uxth r0, r0
 *   0x08306bd2  strb r3, [r7, #8]
 *   0x08306bd4  str r0, [r7, #0x14]
 *   0x08306bd6  b #0x8306ae2
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb170(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306388(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083063fe(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306788(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830679c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083079c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083079d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309010(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309090(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08306904(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08306904;
L08306904:
    r3 = 0x14208D8Cu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    goto L08306910;
L08306910:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r0;
    r0 = ext_083079d8(r0, r1, r2, r3);
    r1 = 0x083386F6u;
    r6 = 0x14247C28u;
    r5 = r0;
    r0 = r7;
    r0 = ext_083079c8(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0830694a;
L0830692c:
    r3 = 0x14247C30u;
    r2 = 0x083386F9u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    r3 = 0x14247C2Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    r3 = 0x14208DF0u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3)) + 4) = r2;
    r0 = ext_08309090(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r4;
L08306944:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0830694a:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306a10;
L08306950:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_08309090(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r7;
    r0 = ext_08309010(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306a1a;
L0830696a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = 0x14247C1Bu;
    r1 = 0x083386FDu;
    { int64_t _d = (int64_t)(r3) - (0x0000003Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = r4 + 0x00000001u;
    }
    r6 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000028u;
    r3 = r6;
    r0 = r4;
    r0 = ext_08306388(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L08306944;
L08306984:
    r3 = *(volatile uint32_t *)((_frame + 976));
    { uint64_t _s = (uint64_t)(r4) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    { int64_t _d = (int64_t)(r3) - (0x0000002Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000002Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306a22;
L0830698e:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r4 = 0xFFFFFFFFu;
L08306994:
    r10 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000020u;
    r11 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Eu;
    r8 = 0x00000000u;
    *(volatile uint32_t *)((_frame + 940)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 940)) + 4) = r10;
    r1 = 0x08338720u;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r6;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r11;
    r3 = r6;
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    r0 = r7;
    *(volatile uint16_t *)((_frame + 966)) = (uint16_t)r8;
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r8;
    r0 = ext_08306388(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r8)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L08306944;
L083069c2:
    r3 = *(volatile uint16_t *)((_frame + 966));
    r2 = *(volatile uint16_t *)((_frame + 968));
    r9 = 0x14247C10u;
    r1 = 0x0000003Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r1 * r3 + r2;
    r3 = *(volatile uint16_t *)((_frame + 964));
    r1 = 0x00000E10u;
    r3 = r1 * r3 + r2;
    r4 = r3 * r4;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 40)) = (uint32_t)r4;
    r4 = 0x14208DF0u;
    r3 = 0x14247C1Bu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 976));
    r1 = 0x083386FDu;
    r7 = r7 + r3;
    r2 = r9;
    r3 = r6;
    r0 = r7;
    r0 = ext_08306388(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r8)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L08306a2c;
L083069fe:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r3;
    r3 = 0x14247C30u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 40));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 = 0x14247C2Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r8;
    goto L08306944;
L08306a10:
    r0 = ext_081cb170(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306950;
L08306a18:
    goto L08306944;
L08306a1a:
    r1 = r4;
    r0 = ext_083063fe(r0, r1, r2, r3);
    goto L0830696a;
L08306a22:
    { int64_t _d = (int64_t)(r3) - (0x0000002Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000002Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r7 = r7 + 0x00000001u;
    }
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08306994;
L08306a2c:
    r3 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r9;
    { uint64_t _s = (uint64_t)(r7) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r3));
    { int64_t _d = (int64_t)(r3) - (0x0000002Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000002Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306b52;
L08306a3c:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r7 = 0xFFFFFFFFu;
L08306a42:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 964)) = (uint16_t)r3;
    *(volatile uint16_t *)((_frame + 966)) = (uint16_t)r3;
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 944)) = r10;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r6;
    *(volatile uint32_t *)((_frame + 936)) = r11;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r6;
    r1 = 0x08338720u;
    r3 = r6;
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    r0 = r4;
    r0 = ext_08306388(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L08306b5c;
L08306a6a:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 40));
    r7 = r7 - 0x00000E10u;
L08306a70:
    r3 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 80)) = (uint32_t)r7;
    r4 = r4 + r3;
    r7 = r5;
    r9 = 0x00000000u;
L08306a7c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x0000002Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000002Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = r4 + 0x00000001u;
    }
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r8) - (0x0000004Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x0000004Du)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306b80;
L08306a8e:
    r3 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000026u;
    *(volatile uint32_t *)((_frame + 940)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 940)) + 4) = r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000024u;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r1 = 0x0833870Cu;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r6;
    r3 = r6;
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000022u;
    r0 = r4;
    r0 = ext_08306388(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306944;
L08306ab0:
    r1 = *(volatile uint16_t *)((_frame + 970));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08306944;
L08306abc:
    r2 = *(volatile uint16_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08306944;
L08306ac8:
    r3 = *(volatile uint16_t *)((_frame + 974));
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08306944;
L08306ad2:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 12)) = r1;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r7 + 12)) + 4) = r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8)) = (uint8_t)r8;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 20)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 976));
    r8 = r4 + r3;
L08306ae2:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 964)) = (uint16_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 966)) = (uint16_t)r3;
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    { int64_t _d = (int64_t)(r3) - (0x0000002Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000002Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306b10;
L08306afc:
    *(volatile uint32_t *)((_frame + 944)) = r10;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r6;
    *(volatile uint32_t *)((_frame + 936)) = r11;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r6;
    r1 = 0x0833871Fu;
    r3 = r6;
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    r0 = r8;
    r0 = ext_08306388(r0, r1, r2, r3);
L08306b10:
    r3 = *(volatile uint16_t *)((_frame + 966));
    r2 = *(volatile uint16_t *)((_frame + 968));
    r1 = 0x0000003Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r1 * r3 + r2;
    r3 = *(volatile uint16_t *)((_frame + 964));
    r1 = 0x00000E10u;
    r3 = r1 * r3 + r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 24)) = (uint32_t)r3;
    r4 = *(volatile uint32_t *)((_frame + 976));
    { uint64_t _s = (uint64_t)(r7) + (0x00000028u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000028u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r4 = r4 + r8;
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08306b7a;
L08306b38:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_0830679c(r0, r1, r2, r3);
    r3 = 0x14247C30u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 40));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 80));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = 0x14247C2Cu;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000001u;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    goto L08306944;
L08306b52:
    { int64_t _d = (int64_t)(r3) - (0x0000002Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000002Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = r4 + 0x00000001u;
    }
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08306a42;
L08306b5c:
    r3 = *(volatile uint16_t *)((_frame + 966));
    r2 = *(volatile uint16_t *)((_frame + 968));
    r1 = 0x0000003Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r1 * r3 + r2;
    r3 = *(volatile uint16_t *)((_frame + 964));
    r1 = 0x00000E10u;
    r3 = r1 * r3 + r2;
    r7 = r3 * r7;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08306a70;
L08306b7a:
    r9 = 0x00000001u;
    goto L08306a7c;
L08306b80:
    { int64_t _d = (int64_t)(r8) - (0x0000004Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x0000004Au)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = r4 + 0x00000001u;
    }
    if (fZ) {
        r3 = r8;
    }
    if (!fZ) {
        r3 = 0x00000044u;
    }
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000002Cu;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r0 = ext_08306788(r0, r1, r2, r3);
    r8 = *(volatile uint32_t *)((_frame + 980));
    r3 = *(volatile uint32_t *)((_frame + 956));
    *(volatile uint16_t *)((_frame + 974)) = (uint16_t)r0;
    { int64_t _d = (int64_t)(r8) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r4)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306bd0;
L08306ba6:
    r3 = 0x0000004Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306bbe;
L08306bae:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint8_t)r3;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = r1;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12)) + 4) = r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint32_t)r9;
    goto L08306ae2;
L08306bbe:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 48)) = (uint8_t)r3;
    r2 = 0x0000000Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5 + 52)) + 4) = r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 60)) = (uint32_t)r3;
    goto L08306ae2;
L08306bd0:
    r0 = r0 & 0xFFFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8)) = (uint8_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 20)) = (uint32_t)r0;
    goto L08306ae2;
    return r0;
}
