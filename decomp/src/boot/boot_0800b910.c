/*
 * boot_0800b910 — boot region, flash 0x0800B910, entry of shared-body
 * unit span [0x0800B910, 0x0800BA4C).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x0800b910  push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x0800b914  movs r2, #9
 *   0x0800b916  movs r1, #0
 *   0x0800b918  add r0, sp, #4
 *   0x0800b91a  ldr.w sb, [pc, #0x12c]
 *   0x0800b91e  ldr r7, [pc, #0x124]
 *   0x0800b920  bl #0x8008b38
 *   0x0800b924  mov.w r8, #0
 *   0x0800b928  mov r5, sb
 *   0x0800b92a  movs r6, #0xe
 *   0x0800b92c  movs r4, #1
 *   0x0800b92e  cmp.w r8, #0x1f
 *   0x0800b932  bne #0x800b9a6
 *   0x0800b934  ldrb.w r3, [sp, #7]
 *   0x0800b938  cbnz r3, #0x800b942
 *   0x0800b93a  mov.w r0, #0x12
 *   0x0800b93e  bl #0x800a75c
 *   0x0800b942  ldrb.w r3, [sp, #8]
 *   0x0800b946  cbnz r3, #0x800b950
 *   0x0800b948  mov.w r0, #0x1a
 *   0x0800b94c  bl #0x800a75c
 *   0x0800b950  ldrb.w r3, [sp, #9]
 *   0x0800b954  cbnz r3, #0x800b95e
 *   0x0800b956  mov.w r0, #0x2a
 *   0x0800b95a  bl #0x800a75c
 *   0x0800b95e  ldrb.w r3, [sp, #5]
 *   0x0800b962  cbnz r3, #0x800b968
 *   0x0800b964  bl #0x800a5c4
 *   0x0800b968  ldrb.w r3, [sp, #6]
 *   0x0800b96c  cbnz r3, #0x800b974
 *   0x0800b96e  movs r0, #5
 *   0x0800b970  bl #0x800ac70
 *   0x0800b974  ldrb.w r3, [sp, #0xa]
 *   0x0800b978  cbnz r3, #0x800b982
 *   0x0800b97a  mov.w r0, #0x15
 *   0x0800b97e  bl #0x800a75c
 *   0x0800b982  ldrb.w r3, [sp, #0xb]
 *   0x0800b986  cbnz r3, #0x800b990
 *   0x0800b988  mov.w r0, #0x1d
 *   0x0800b98c  bl #0x800a75c
 *   0x0800b990  ldrb.w r3, [sp, #0xc]
 *   0x0800b994  cbnz r3, #0x800b99e
 *   0x0800b996  mov.w r0, #0x2d
 *   0x0800b99a  bl #0x800a75c
 *   0x0800b99e  movs r0, #0
 *   0x0800b9a0  add sp, #0x10
 *   0x0800b9a2  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x0800b9a6  uxtb.w r0, r8
 *   0x0800b9aa  bl #0x800a644
 *   0x0800b9ae  mov sl, r0
 *   0x0800b9b0  ldrh.w r0, [sb, #0xa]
 *   0x0800b9b4  cmp r0, #0xd0
 *   0x0800b9b6  bhi #0x800b9ea
 *   0x0800b9b8  movs r1, #0
 *   0x0800b9ba  bl #0x800b6bc
 *   0x0800b9be  uxtb r3, r0
 *   0x0800b9c0  cmp r3, #1
 *   0x0800b9c2  beq #0x800b9e0
 *   0x0800b9c4  mla r3, r6, r8, r5
 *   0x0800b9c8  ldrb.w r3, [r3, sl]
 *   0x0800b9cc  and r2, r3, #7
 *   0x0800b9d0  cmp r2, #2
 *   0x0800b9d2  bne #0x800ba0e
 *   0x0800b9d4  and r3, r3, #0x38
 *   0x0800b9d8  cmp r3, #0x10
 *   0x0800b9da  bne #0x800b9fa
 *   0x0800b9dc  strb.w r4, [sp, #7]
 *   0x0800b9e0  add.w r8, r8, #1
 *   0x0800b9e4  add.w sb, sb, #0xe
 *   0x0800b9e8  b #0x800b92e
 *   0x0800b9ea  sub.w r3, r0, #0xd2
 *   0x0800b9ee  cmp r3, #4
 *   0x0800b9f0  bhi #0x800b9e0
 *   0x0800b9f2  adds r3, r7, r0
 *   0x0800b9f4  ldrb.w r3, [r3, #0x37e]
 *   0x0800b9f8  b #0x800b9c0
 *   0x0800b9fa  cmp r3, #0x18
 *   0x0800b9fc  bne #0x800ba04
 *   0x0800b9fe  strb.w r4, [sp, #8]
 *   0x0800ba02  b #0x800b9e0
 *   0x0800ba04  cmp r3, #0x28
 *   0x0800ba06  bne #0x800b9e0
 *   0x0800ba08  strb.w r4, [sp, #9]
 *   0x0800ba0c  b #0x800b9e0
 *   0x0800ba0e  tst.w r3, #6
 *   0x0800ba12  bne #0x800ba1a
 *   0x0800ba14  strb.w r4, [sp, #5]
 *   0x0800ba18  b #0x800b9e0
 *   0x0800ba1a  cmp r2, #5
 *   0x0800ba1c  bne #0x800b9e0
 *   0x0800ba1e  and r3, r3, #0x38
 *   0x0800ba22  cmp r3, #0x10
 *   0x0800ba24  strb.w r4, [sp, #6]
 *   0x0800ba28  bne #0x800ba30
 *   0x0800ba2a  strb.w r4, [sp, #0xa]
 *   0x0800ba2e  b #0x800b9e0
 *   0x0800ba30  cmp r3, #0x18
 *   0x0800ba32  bne #0x800ba3a
 *   0x0800ba34  strb.w r4, [sp, #0xb]
 *   0x0800ba38  b #0x800b9e0
 *   0x0800ba3a  cmp r3, #0x28
 *   0x0800ba3c  it eq
 *   0x0800ba3e  strb.w r4, [sp, #0xc]
 *   0x0800ba42  b #0x800b9e0
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08008b38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a5c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a644(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a75c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800ac70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b6bc(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_0800b910"), used))
uint32_t boot_0800b910(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800b910;
L0800b910:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r3;
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x00000009u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    r9 = 0x04006F00u;
    r7 = 0x04015000u;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r8 = 0x00000000u;
    r5 = r9;
    r6 = 0x0000000Eu;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800b92e:
    { int64_t _d = (int64_t)(r8) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x0000001Fu)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800b9a6;
L0800b934:
    r3 = *(volatile uint8_t *)((_frame + 983));
    if (r3 != 0) goto L0800b942;
L0800b93a:
    r0 = 0x00000012u;
    r0 = ext_0800a75c(r0, r1, r2, r3);
L0800b942:
    r3 = *(volatile uint8_t *)((_frame + 984));
    if (r3 != 0) goto L0800b950;
L0800b948:
    r0 = 0x0000001Au;
    r0 = ext_0800a75c(r0, r1, r2, r3);
L0800b950:
    r3 = *(volatile uint8_t *)((_frame + 985));
    if (r3 != 0) goto L0800b95e;
L0800b956:
    r0 = 0x0000002Au;
    r0 = ext_0800a75c(r0, r1, r2, r3);
L0800b95e:
    r3 = *(volatile uint8_t *)((_frame + 981));
    if (r3 != 0) goto L0800b968;
L0800b964:
    r0 = ext_0800a5c4(r0, r1, r2, r3);
L0800b968:
    r3 = *(volatile uint8_t *)((_frame + 982));
    if (r3 != 0) goto L0800b974;
L0800b96e:
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800ac70(r0, r1, r2, r3);
L0800b974:
    r3 = *(volatile uint8_t *)((_frame + 986));
    if (r3 != 0) goto L0800b982;
L0800b97a:
    r0 = 0x00000015u;
    r0 = ext_0800a75c(r0, r1, r2, r3);
L0800b982:
    r3 = *(volatile uint8_t *)((_frame + 987));
    if (r3 != 0) goto L0800b990;
L0800b988:
    r0 = 0x0000001Du;
    r0 = ext_0800a75c(r0, r1, r2, r3);
L0800b990:
    r3 = *(volatile uint8_t *)((_frame + 988));
    if (r3 != 0) goto L0800b99e;
L0800b996:
    r0 = 0x0000002Du;
    r0 = ext_0800a75c(r0, r1, r2, r3);
L0800b99e:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800b9a6:
    r0 = r8 & 0xFFu;
    r0 = ext_0800a644(r0, r1, r2, r3);
    r10 = r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 10));
    { int64_t _d = (int64_t)(r0) - (0x000000D0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000D0u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0800b9ea;
L0800b9b8:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b6bc(r0, r1, r2, r3);
    r3 = r0 & 0xFFu;
L0800b9c0:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800b9e0;
L0800b9c4:
    r3 = r6 * r8 + r5;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r10));
    r2 = (r3 & 0x00000007u);
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800ba0e;
L0800b9d4:
    r3 = (r3 & 0x00000038u);
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800b9fa;
L0800b9dc:
    *(volatile uint8_t *)((_frame + 983)) = (uint8_t)r4;
L0800b9e0:
    r8 = r8 + 0x00000001u;
    r9 = r9 + 0x0000000Eu;
    goto L0800b92e;
L0800b9ea:
    r3 = r0 - 0x000000D2u;
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0800b9e0;
L0800b9f2:
    { uint64_t _s = (uint64_t)(r7) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 894));
    goto L0800b9c0;
L0800b9fa:
    { int64_t _d = (int64_t)(r3) - (0x00000018u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000018u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800ba04;
L0800b9fe:
    *(volatile uint8_t *)((_frame + 984)) = (uint8_t)r4;
    goto L0800b9e0;
L0800ba04:
    { int64_t _d = (int64_t)(r3) - (0x00000028u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000028u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800b9e0;
L0800ba08:
    *(volatile uint8_t *)((_frame + 985)) = (uint8_t)r4;
    goto L0800b9e0;
L0800ba0e:
    _res = (r3 & 0x00000006u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800ba1a;
L0800ba14:
    *(volatile uint8_t *)((_frame + 981)) = (uint8_t)r4;
    goto L0800b9e0;
L0800ba1a:
    { int64_t _d = (int64_t)(r2) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000005u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800b9e0;
L0800ba1e:
    r3 = (r3 & 0x00000038u);
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 982)) = (uint8_t)r4;
    if (!fZ) goto L0800ba30;
L0800ba2a:
    *(volatile uint8_t *)((_frame + 986)) = (uint8_t)r4;
    goto L0800b9e0;
L0800ba30:
    { int64_t _d = (int64_t)(r3) - (0x00000018u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000018u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800ba3a;
L0800ba34:
    *(volatile uint8_t *)((_frame + 987)) = (uint8_t)r4;
    goto L0800b9e0;
L0800ba3a:
    { int64_t _d = (int64_t)(r3) - (0x00000028u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000028u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r4;
    }
    goto L0800b9e0;
    return r0;
}
