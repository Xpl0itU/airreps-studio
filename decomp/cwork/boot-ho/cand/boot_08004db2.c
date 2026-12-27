/*
 * boot_08004db2 — boot region, flash 0x08004DB2, entry of shared-body
 * unit span [0x08004DB2, 0x08004EA0).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08004db2  push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, lr}
 *   0x08004db6  mov r5, r0
 *   0x08004db8  mov r6, r1
 *   0x08004dba  mov r7, r2
 *   0x08004dbc  bl #0x800406c
 *   0x08004dc0  cmn.w r0, #0x64
 *   0x08004dc4  mov r4, r0
 *   0x08004dc6  beq #0x8004e64
 *   0x08004dc8  movs r0, #0x92
 *   0x08004dca  bl #0x800b84c
 *   0x08004dce  ldr.w r8, [pc, #0xcc]
 *   0x08004dd2  cmp r6, #0
 *   0x08004dd4  beq #0x8004e6c
 *   0x08004dd6  cmp r5, #0
 *   0x08004dd8  beq #0x8004e6c
 *   0x08004dda  cmp r7, #0
 *   0x08004ddc  beq #0x8004e6c
 *   0x08004dde  ldr r3, [r7, #4]
 *   0x08004de0  bic r2, r3, #8
 *   0x08004de4  cmp r2, #0x10
 *   0x08004de6  beq #0x8004dec
 *   0x08004de8  cmp r3, #0x20
 *   0x08004dea  bne #0x8004e72
 *   0x08004dec  ldr r3, [r6, #4]
 *   0x08004dee  ands r4, r3, #0xf
 *   0x08004df2  bne #0x8004e78
 *   0x08004df4  ldr r2, [r5, #4]
 *   0x08004df6  cmp r3, r2
 *   0x08004df8  bhi #0x8004e7e
 *   0x08004dfa  add r0, sp, #0xc
 *   0x08004dfc  bl #0x800b818
 *   0x08004e00  ldr r3, [pc, #0x88]
 *   0x08004e02  movs r2, #0x80
 *   0x08004e04  str.w r2, [r3, #0x180]
 *   0x08004e08  ldr r0, [sp, #0xc]
 *   0x08004e0a  bl #0x800b808
 *   0x08004e0e  str r2, [r3]
 *   0x08004e10  ldr r1, [r7]
 *   0x08004e12  ldrb r0, [r7, #4]
 *   0x08004e14  bl #0x800854c
 *   0x08004e18  movs r1, #1
 *   0x08004e1a  movs r0, #2
 *   0x08004e1c  bl #0x8008524
 *   0x08004e20  ldr r3, [pc, #0x6c]
 *   0x08004e22  str r3, [sp]
 *   0x08004e24  ldr r2, [r5]
 *   0x08004e26  ldrh r3, [r5, #4]
 *   0x08004e28  ldrh r1, [r6, #4]
 *   0x08004e2a  ldr r0, [r6]
 *   0x08004e2c  str r4, [sp, #4]
 *   0x08004e2e  strb.w r4, [r8, #0x19d]
 *   0x08004e32  bl #0x8008564
 *   0x08004e36  cmp r0, #0
 *   0x08004e38  blt #0x8004e84
 *   0x08004e3a  ldr r3, [pc, #0x58]
 *   0x08004e3c  ldr r4, [r3]
 *   0x08004e3e  ands r4, r4, #0x10
 *   0x08004e42  bne #0x8004e3c
 *   0x08004e44  ldr r2, [pc, #0x50]
 *   0x08004e46  ldr r0, [pc, #0x48]
 *   0x08004e48  ldr r3, [r2]
 *   0x08004e4a  orr r3, r3, #0x10000
 *   0x08004e4e  str r3, [r2]
 *   0x08004e50  bl #0x8008624
 *   0x08004e54  ldr r3, [r6, #4]
 *   0x08004e56  str r3, [r5, #4]
 *   0x08004e58  movs r0, #0x92
 *   0x08004e5a  bl #0x800ba4c
 *   0x08004e5e  movs r3, #0
 *   0x08004e60  strb.w r3, [r8, #0x19e]
 *   0x08004e64  mov r0, r4
 *   0x08004e66  add sp, #0x10
 *   0x08004e68  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x08004e6c  mvn r4, #1
 *   0x08004e70  b #0x8004e58
 *   0x08004e72  mvn r4, #6
 *   0x08004e76  b #0x8004e58
 *   0x08004e78  mvn r4, #7
 *   0x08004e7c  b #0x8004e58
 *   0x08004e7e  mvn r4, #8
 *   0x08004e82  b #0x8004e58
 *   0x08004e84  mvn r4, #0xc
 *   0x08004e88  b #0x8004e58
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800406c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008524(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800854c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008564(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008624(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b818(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b84c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800ba4c(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_08004db2"), used))
uint32_t boot_08004db2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08004db2;
L08004db2:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r3;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r6 = r1;
    r7 = r2;
    r0 = ext_0800406c(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000064u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000064u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (fZ) goto L08004e64;
L08004dc8:
    r0 = 0x00000092u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b84c(r0, r1, r2, r3);
    r8 = 0x04015000u;
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08004e6c;
L08004dd6:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08004e6c;
L08004dda:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08004e6c;
L08004dde:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    r2 = (r3 & ~0x00000008u);
    { int64_t _d = (int64_t)(r2) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000010u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08004dec;
L08004de8:
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08004e72;
L08004dec:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r4 = (r3 & 0x0000000Fu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08004e78;
L08004df4:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08004e7e;
L08004dfa:
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x0000000Cu;
    r0 = ext_0800b818(r0, r1, r2, r3);
    r3 = 0xE000E100u;
    r2 = 0x00000080u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 384)) = (uint32_t)r2;
    r0 = *(volatile uint32_t *)((_frame + 996));
    r0 = ext_0800b808(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    r0 = ext_0800854c(r0, r1, r2, r3);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08008524(r0, r1, r2, r3);
    r3 = 0x040093BCu;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 413)) = (uint8_t)r4;
    r0 = ext_08008564(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L08004e84;
L08004e3a:
    r3 = 0xA0020004u;
L08004e3c:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r4 = (r4 & 0x00000010u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08004e3c;
L08004e44:
    r2 = 0xA0020008u;
    r0 = 0x040093BCu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = (r3 | 0x00010000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r0 = ext_08008624(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r3;
L08004e58:
    r0 = 0x00000092u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800ba4c(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 414)) = (uint8_t)r3;
L08004e64:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08004e6c:
    r4 = ~0x00000001u;
    goto L08004e58;
L08004e72:
    r4 = ~0x00000006u;
    goto L08004e58;
L08004e78:
    r4 = ~0x00000007u;
    goto L08004e58;
L08004e7e:
    r4 = ~0x00000008u;
    goto L08004e58;
L08004e84:
    r4 = ~0x0000000Cu;
    goto L08004e58;
    return r0;
}
