/*
 * boot_08004a9c — boot region, flash 0x08004A9C, entry of shared-body
 * unit span [0x08004A9C, 0x08004C54).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08004a9c  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08004aa0  sub sp, #0x4c
 *   0x08004aa2  mov sb, r1
 *   0x08004aa4  mov r5, r0
 *   0x08004aa6  mov sl, r2
 *   0x08004aa8  str r2, [sp]
 *   0x08004aaa  mov r3, r1
 *   0x08004aac  mov r2, r0
 *   0x08004aae  ldr r1, [pc, #0x198]
 *   0x08004ab0  movs r0, #0
 *   0x08004ab2  bl #0x80045e0
 *   0x08004ab6  cmp.w sb, #0
 *   0x08004aba  beq #0x8004b98
 *   0x08004abc  movs r1, #0
 *   0x08004abe  movs r2, #0x1c
 *   0x08004ac0  add r0, sp, #0x2c
 *   0x08004ac2  str r1, [sp, #0x28]
 *   0x08004ac4  bl #0x8008b38
 *   0x08004ac8  mov r0, r5
 *   0x08004aca  bl #0x8003230
 *   0x08004ace  mov r7, r0
 *   0x08004ad0  cmp r0, #0
 *   0x08004ad2  beq.w #0x8004c44
 *   0x08004ad6  ldrb r3, [r0, #7]
 *   0x08004ad8  cmp r3, #0
 *   0x08004ada  bne.w #0x8004bf2
 *   0x08004ade  mov r0, r3
 *   0x08004ae0  ldr r1, [pc, #0x168]
 *   0x08004ae2  mov r2, r5
 *   0x08004ae4  bl #0x80045e0
 *   0x08004ae8  mov r2, r5
 *   0x08004aea  add.w r1, sp, #0x1f
 *   0x08004aee  add r0, sp, #0x20
 *   0x08004af0  bl #0x800495a
 *   0x08004af4  mov r2, r0
 *   0x08004af6  cmp r0, #0
 *   0x08004af8  bne.w #0x8004c34
 *   0x08004afc  mov r2, r5
 *   0x08004afe  add.w r1, sp, #0x1f
 *   0x08004b02  add r0, sp, #0x24
 *   0x08004b04  bl #0x80049b0
 *   0x08004b08  mov r2, r0
 *   0x08004b0a  cmp r0, #0
 *   0x08004b0c  bne.w #0x8004c34
 *   0x08004b10  cmp r5, #4
 *   0x08004b12  bhi #0x8004b90
 *   0x08004b14  subs r3, r5, #1
 *   0x08004b16  cmp r3, #1
 *   0x08004b18  bhi #0x8004b98
 *   0x08004b1a  movs r6, #2
 *   0x08004b1c  ldrd fp, r4, [sp, #0x20]
 *   0x08004b20  adds r4, #1
 *   0x08004b22  sub.w r4, r4, fp
 *   0x08004b26  sxth r4, r4
 *   0x08004b28  cmp r4, #0
 *   0x08004b2a  ble.w #0x8004c32
 *   0x08004b2e  movs r3, #0x20
 *   0x08004b30  str r3, [sp, #0xc]
 *   0x08004b32  uxth r3, r6
 *   0x08004b34  mov.w r8, #0
 *   0x08004b38  str r3, [sp, #0x14]
 *   0x08004b3a  cmp r4, #0
 *   0x08004b3c  beq #0x8004bce
 *   0x08004b3e  movs r2, #0x20
 *   0x08004b40  movs r1, #0
 *   0x08004b42  add r0, sp, #0x28
 *   0x08004b44  bl #0x8008b38
 *   0x08004b48  ldrb.w r2, [sp, #0x1f]
 *   0x08004b4c  cmp r2, #0
 *   0x08004b4e  bne #0x8004c3c
 *   0x08004b50  movs r2, #0x20
 *   0x08004b52  add r1, sp, #0x28
 *   0x08004b54  mov r0, fp
 *   0x08004b56  bl #0x8004104
 *   0x08004b5a  mov r2, r0
 *   0x08004b5c  cmp r0, #0
 *   0x08004b5e  bne #0x8004c34
 *   0x08004b60  ldr r3, [sp, #0xc]
 *   0x08004b62  cmp r4, #0x1f
 *   0x08004b64  it le
 *   0x08004b66  mov r3, r4
 *   0x08004b68  subs r4, r4, r3
 *   0x08004b6a  str r3, [sp, #0xc]
 *   0x08004b6c  add.w fp, fp, #0x20
 *   0x08004b70  sdiv r3, r3, r6
 *   0x08004b74  sxth r4, r4
 *   0x08004b76  str r3, [sp, #0x10]
 *   0x08004b78  mov lr, r0
 *   0x08004b7a  ldr r3, [sp, #0x10]
 *   0x08004b7c  uxth.w r2, lr
 *   0x08004b80  cmp r2, r3
 *   0x08004b82  bge #0x8004b3a
 *   0x08004b84  add r1, sp, #0x28
 *   0x08004b86  mla r1, r2, r6, r1
 *   0x08004b8a  mov r3, r1
 *   0x08004b8c  movs r1, #0
 *   0x08004b8e  b #0x8004bac
 *   0x08004b90  cmp r5, #8
 *   0x08004b92  beq #0x8004b9c
 *   0x08004b94  cmp r5, #0x10
 *   0x08004b96  beq #0x8004b1a
 *   0x08004b98  movs r2, #0x14
 *   0x08004b9a  b #0x8004c34
 *   0x08004b9c  movs r6, #0x20
 *   0x08004b9e  b #0x8004b1c
 *   0x08004ba0  ldrb r0, [r3], #1
 *   0x08004ba4  cmp r0, #0xff
 *   0x08004ba6  add.w r1, r1, #1
 *   0x08004baa  bne #0x8004bb6
 *   0x08004bac  ldr r0, [sp, #0x14]
 *   0x08004bae  uxth.w ip, r1
 *   0x08004bb2  cmp r0, ip
 *   0x08004bb4  bhi #0x8004ba0
 *   0x08004bb6  ldr r1, [sp, #0x14]
 *   0x08004bb8  cmp r1, ip
 *   0x08004bba  add.w lr, lr, #1
 *   0x08004bbe  bls #0x8004bc8
 *   0x08004bc0  add r8, r6
 *   0x08004bc2  sxth.w r8, r8
 *   0x08004bc6  b #0x8004b7a
 *   0x08004bc8  ldr r3, [sp, #0x10]
 *   0x08004bca  cmp r2, r3
 *   0x08004bcc  bge #0x8004b3a
 *   0x08004bce  sdiv r2, r8, r6
 *   0x08004bd2  mls r3, r6, r2, r8
 *   0x08004bd6  cbnz r3, #0x8004c32
 *   0x08004bd8  ldr r3, [sp, #0x20]
 *   0x08004bda  cmp.w r8, #0
 *   0x08004bde  beq #0x8004be4
 *   0x08004be0  subs r3, r3, r6
 *   0x08004be2  add r3, r8
 *   0x08004be4  str r3, [r7]
 *   0x08004be6  ldrb.w r3, [sp, #0x1f]
 *   0x08004bea  strb r3, [r7, #6]
 *   0x08004bec  movs r3, #1
 *   0x08004bee  strh r2, [r7, #4]
 *   0x08004bf0  strb r3, [r7, #7]
 *   0x08004bf2  mov r0, r5
 *   0x08004bf4  bl #0x8003230
 *   0x08004bf8  mov r4, r0
 *   0x08004bfa  cbz r0, #0x8004c44
 *   0x08004bfc  ldr r1, [r0]
 *   0x08004bfe  mov r2, sl
 *   0x08004c00  mov r0, r5
 *   0x08004c02  bl #0x8004a00
 *   0x08004c06  mov r2, r0
 *   0x08004c08  cbnz r0, #0x8004c34
 *   0x08004c0a  ldrb r3, [r4, #6]
 *   0x08004c0c  cbnz r3, #0x8004c40
 *   0x08004c0e  mov r2, sl
 *   0x08004c10  ldr r0, [r4]
 *   0x08004c12  mov r1, sb
 *   0x08004c14  bl #0x8004104
 *   0x08004c18  mov r2, r0
 *   0x08004c1a  ldrb.w r3, [sb, #1]
 *   0x08004c1e  str r3, [sp]
 *   0x08004c20  ldr r1, [pc, #0x2c]
 *   0x08004c22  ldrb.w r3, [sb]
 *   0x08004c26  str r2, [sp, #0xc]
 *   0x08004c28  movs r0, #0
 *   0x08004c2a  bl #0x80045e0
 *   0x08004c2e  ldr r2, [sp, #0xc]
 *   0x08004c30  b #0x8004c34
 *   0x08004c32  movs r2, #0xff
 *   0x08004c34  mov r0, r2
 *   0x08004c36  add sp, #0x4c
 *   0x08004c38  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08004c3c  movs r2, #0xfe
 *   0x08004c3e  b #0x8004c34
 *   0x08004c40  movs r2, #0xfe
 *   0x08004c42  b #0x8004c1a
 *   0x08004c44  movs r2, #0x12
 *   0x08004c46  b #0x8004c34
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08003230(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080045e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800495a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080049b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004a00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b38(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_08004a9c"), used))
uint32_t boot_08004a9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08004a9c;
L08004a9c:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r9 = r1;
    r5 = r0;
    r10 = r2;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r2;
    r3 = r1;
    r2 = r0;
    r1 = 0x040061EAu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08004b98;
L08004abc:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000001Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x0000002Cu;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r1;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08003230(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08004c44;
L08004ad6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 7));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08004bf2;
L08004ade:
    r0 = r3;
    r1 = 0x04006218u;
    r2 = r5;
    r0 = ext_080045e0(r0, r1, r2, r3);
    r2 = r5;
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x0000001Fu;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000020u;
    r0 = ext_0800495a(r0, r1, r2, r3);
    r2 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08004c34;
L08004afc:
    r2 = r5;
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x0000001Fu;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000024u;
    r0 = ext_080049b0(r0, r1, r2, r3);
    r2 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08004c34;
L08004b10:
    { int64_t _d = (int64_t)(r5) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000004u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08004b90;
L08004b14:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08004b98;
L08004b1a:
    r6 = 0x00000002u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08004b1c:
    r11 = *(volatile uint32_t *)((_frame + 944));
    r4 = *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4);
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r4 = r4 - r11;
    r4 = (uint32_t)((int32_t)(r4 << 16) >> 16);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L08004c32;
L08004b2e:
    r3 = 0x00000020u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r3 = r6 & 0xFFFFu;
    r8 = 0x00000000u;
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
L08004b3a:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08004bce;
L08004b3e:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)((_frame + 943));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08004c3c;
L08004b50:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    r0 = r11;
    r0 = ext_08004104(r0, r1, r2, r3);
    r2 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08004c34;
L08004b60:
    r3 = *(volatile uint32_t *)((_frame + 924));
    { int64_t _d = (int64_t)(r4) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000001Fu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r3 = r4;
    }
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r11 = r11 + 0x00000020u;
    r3 = (uint32_t)(r6 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r6 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r6);
    r4 = (uint32_t)((int32_t)(r4 << 16) >> 16);
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    lr_ = r0;
L08004b7a:
    r3 = *(volatile uint32_t *)((_frame + 928));
    r2 = lr_ & 0xFFFFu;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L08004b3a;
L08004b84:
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    r1 = r2 * r6 + r1;
    r3 = r1;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08004bac;
L08004b90:
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08004b9c;
L08004b94:
    { int64_t _d = (int64_t)(r5) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000010u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08004b1a;
L08004b98:
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08004c34;
L08004b9c:
    r6 = 0x00000020u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08004b1c;
L08004ba0:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 += 1;
    { int64_t _d = (int64_t)(r0) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000FFu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + 0x00000001u;
    if (!fZ) goto L08004bb6;
L08004bac:
    r0 = *(volatile uint32_t *)((_frame + 932));
    r12 = r1 & 0xFFFFu;
    { int64_t _d = (int64_t)(r0) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r12)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08004ba0;
L08004bb6:
    r1 = *(volatile uint32_t *)((_frame + 932));
    { int64_t _d = (int64_t)(r1) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r12)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = lr_ + 0x00000001u;
    if ((!fC || fZ)) goto L08004bc8;
L08004bc0:
    r8 = r8 + r6;
    r8 = (uint32_t)((int32_t)(r8 << 16) >> 16);
    goto L08004b7a;
L08004bc8:
    r3 = *(volatile uint32_t *)((_frame + 928));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L08004b3a;
L08004bce:
    r2 = (uint32_t)(r6 == 0 ? 0 : ((int32_t)r8 == (-2147483647 - 1) && (int32_t)r6 == -1) ? (-2147483647 - 1) : (int32_t)r8 / (int32_t)r6);
    r3 = r8 - r6 * r2;
    if (r3 != 0) goto L08004c32;
L08004bd8:
    r3 = *(volatile uint32_t *)((_frame + 944));
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08004be4;
L08004be0:
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 + r8;
L08004be4:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 943));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 6)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 4)) = (uint16_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 7)) = (uint8_t)r3;
L08004bf2:
    r0 = r5;
    r0 = ext_08003230(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08004c44;
L08004bfc:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = r10;
    r0 = r5;
    r0 = ext_08004a00(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L08004c34;
L08004c0a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    if (r3 != 0) goto L08004c40;
L08004c0e:
    r2 = r10;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = r9;
    r0 = ext_08004104(r0, r1, r2, r3);
    r2 = r0;
L08004c1a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r1 = 0x04006239u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r2;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 924));
    goto L08004c34;
L08004c32:
    r2 = 0x000000FFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08004c34:
    r0 = r2;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08004c3c:
    r2 = 0x000000FEu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08004c34;
L08004c40:
    r2 = 0x000000FEu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08004c1a;
L08004c44:
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08004c34;
    return r0;
}
