/*
 * boot_08005ce8 — boot region, flash 0x08005CE8, 124 bytes.
 * GENERATED candidate (Task CN, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x08005ce8  push {r4, r5, lr}
 *   0x08005cea  sub sp, #0x2c
 *   0x08005cec  mov r5, r0
 *   0x08005cee  mov r4, r1
 *   0x08005cf0  movs r2, #0x1c
 *   0x08005cf2  movs r1, #0
 *   0x08005cf4  add r0, sp, #0xc
 *   0x08005cf6  str r1, [sp, #8]
 *   0x08005cf8  bl #0x8008b38
 *   0x08005cfc  mvn r3, #0xff
 *   0x08005d00  str r3, [sp, #4]
 *   0x08005d02  cbnz r4, #0x8005d0a
 *   0x08005d04  movs r0, #0x14
 *   0x08005d06  add sp, #0x2c
 *   0x08005d08  pop {r4, r5, pc}
 *   0x08005d0a  cmp r5, #0
 *   0x08005d0c  beq #0x8005d04
 *   0x08005d0e  mov r0, r5
 *   0x08005d10  bl #0x8005e48
 *   0x08005d14  cmp r4, r0
 *   0x08005d16  it hi
 *   0x08005d18  uxtb r4, r0
 *   0x08005d1a  cmp r4, #0x1b
 *   0x08005d1c  bhi #0x8005d04
 *   0x08005d1e  mov r2, r4
 *   0x08005d20  mov r1, r5
 *   0x08005d22  add r0, sp, #8
 *   0x08005d24  bl #0x8008b1c
 *   0x08005d28  ldr r2, [sp, #4]
 *   0x08005d2a  mov r1, r4
 *   0x08005d2c  add r0, sp, #8
 *   0x08005d2e  bl #0x80032d4
 *   0x08005d32  movs r2, #4
 *   0x08005d34  add.w r1, sp, r2
 *   0x08005d38  str r0, [sp, #4]
 *   0x08005d3a  add r0, sp, #0x24
 *   0x08005d3c  bl #0x8008b1c
 *   0x08005d40  movs r2, #0x20
 *   0x08005d42  add r1, sp, #8
 *   0x08005d44  movs r0, #8
 *   0x08005d46  bl #0x8005564
 *   0x08005d4a  cmp r0, #0xfc
 *   0x08005d4c  bne #0x8005d06
 *   0x08005d4e  movs r0, #8
 *   0x08005d50  bl #0x8005780
 *   0x08005d54  cmp r0, #0
 *   0x08005d56  bne #0x8005d06
 *   0x08005d58  movs r2, #0x20
 *   0x08005d5a  add r1, sp, #8
 *   0x08005d5c  movs r0, #8
 *   0x08005d5e  bl #0x8005564
 *   0x08005d62  b #0x8005d06
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080032d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005564(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005780(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005e48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b38(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_08005ce8"), used))
uint32_t boot_08005ce8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int _itfN = 0, _itfZ = 0, _itfC = 0, _itfV = 0;
    uint8_t _frame[2048];
    (void)_frame; (void)lr_;
    for (int _k = 0; _k < 2048; _k++) _frame[_k] = (uint8_t)((_k - 1024) & 0xFF);
    goto L08005ce8;
L08005ce8:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r4 = r1;
    r2 = 0x0000001Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Cu;
    *(uint32_t *)((_frame + 976)) = (uint32_t)r1;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r3 = ~0x000000FFu;
    *(uint32_t *)((_frame + 972)) = (uint32_t)r3;
    if (r4 != 0) goto L08005d0a;
L08005d04:
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08005d06:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08005d0a:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08005d04;
L08005d0e:
    r0 = r5;
    r0 = ext_08005e48(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r0)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((fC && !fZ)) {
        r4 = r0 & 0xFFu;
    }
    { int64_t _d = (int64_t)(r4) - (0x0000001Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000001Bu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08005d04;
L08005d1e:
    r2 = r4;
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r0 = ext_08008b1c(r0, r1, r2, r3);
    r2 = *(uint32_t *)((_frame + 972));
    r1 = r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r0 = ext_080032d4(r0, r1, r2, r3);
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + r2;
    *(uint32_t *)((_frame + 972)) = (uint32_t)r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000024u;
    r0 = ext_08008b1c(r0, r1, r2, r3);
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08005564(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x000000FCu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000FCu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08005d06;
L08005d4e:
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08005780(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08005d06;
L08005d58:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08005564(r0, r1, r2, r3);
    goto L08005d06;
    return r0;
}
