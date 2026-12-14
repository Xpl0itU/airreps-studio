/*
 * boot_08005dc6 — boot region, flash 0x08005DC6, 130 bytes.
 * GENERATED candidate (Task CE, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x08005dc6  push {r3, r4, r5, r6, r7, lr}
 *   0x08005dc8  mov r2, r0
 *   0x08005dca  mov r3, r1
 *   0x08005dcc  mov r5, r0
 *   0x08005dce  mov r4, r1
 *   0x08005dd0  movs r0, #0
 *   0x08005dd2  ldr r1, [pc, #0x6c]
 *   0x08005dd4  ldr r7, [pc, #0x6c]
 *   0x08005dd6  bl #0x80045e0
 *   0x08005dda  cbnz r4, #0x8005de0
 *   0x08005ddc  mov r0, r4
 *   0x08005dde  pop {r3, r4, r5, r6, r7, pc}
 *   0x08005de0  bl #0x8005118
 *   0x08005de4  cmp.w r4, #0x1000
 *   0x08005de8  bhs #0x8005e00
 *   0x08005dea  mov r2, r4
 *   0x08005dec  mov r1, r7
 *   0x08005dee  movs r0, #0
 *   0x08005df0  bl #0x80045e0
 *   0x08005df4  mov.w r4, #0x1000
 *   0x08005df8  mov.w r6, #0x1000
 *   0x08005dfc  movs r1, #0
 *   0x08005dfe  b #0x8005e1e
 *   0x08005e00  cmp.w r4, #0x10000
 *   0x08005e04  blo #0x8005e2c
 *   0x08005e06  uxth r3, r5
 *   0x08005e08  cbz r3, #0x8005e34
 *   0x08005e0a  ubfx r3, r5, #0, #0xf
 *   0x08005e0e  cmp r3, #0
 *   0x08005e10  itete ne
 *   0x08005e12  mov.w r6, #0x1000
 *   0x08005e16  mov.w r6, #0x8000
 *   0x08005e1a  movs r1, #0
 *   0x08005e1c  movs r1, #1
 *   0x08005e1e  mov r0, r5
 *   0x08005e20  bl #0x8005658
 *   0x08005e24  cbnz r0, #0x8005e3c
 *   0x08005e26  add r5, r6
 *   0x08005e28  subs r4, r4, r6
 *   0x08005e2a  b #0x8005dda
 *   0x08005e2c  cmp.w r4, #0x8000
 *   0x08005e30  bhs #0x8005e0a
 *   0x08005e32  b #0x8005df8
 *   0x08005e34  mov.w r6, #0x10000
 *   0x08005e38  movs r1, #2
 *   0x08005e3a  b #0x8005e1e
 *   0x08005e3c  movs r0, #0xb4
 *   0x08005e3e  b #0x8005dde
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080045e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005118(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005658(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_08005dc6"), used))
uint32_t boot_08005dc6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08005dc6;
L08005dc6:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = r0;
    r3 = r1;
    r5 = r0;
    r4 = r1;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x04006871u;
    r7 = 0x04006892u;
    r0 = ext_080045e0(r0, r1, r2, r3);
L08005dda:
    if (r4 != 0) goto L08005de0;
L08005ddc:
    r0 = r4;
L08005dde:
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08005de0:
    r0 = ext_08005118(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00001000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08005e00;
L08005dea:
    r2 = r4;
    r1 = r7;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r4 = 0x00001000u;
L08005df8:
    r6 = 0x00001000u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08005e1e;
L08005e00:
    { int64_t _d = (int64_t)(r4) - (0x00010000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00010000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08005e2c;
L08005e06:
    r3 = r5 & 0xFFFFu;
    if (r3 == 0) goto L08005e34;
L08005e0a:
    r3 = (r5 >> 0) & 0x00007FFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfZ) {
        r6 = 0x00001000u;
    }
    if (_itfZ) {
        r6 = 0x00008000u;
    }
    if (!_itfZ) {
        r1 = 0x00000000u;
        _res = r1;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (_itfZ) {
        r1 = 0x00000001u;
        _res = r1;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
L08005e1e:
    r0 = r5;
    r0 = ext_08005658(r0, r1, r2, r3);
    if (r0 != 0) goto L08005e3c;
L08005e26:
    r5 = r5 + r6;
    { int64_t _d = (int64_t)(r4) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r6)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L08005dda;
L08005e2c:
    { int64_t _d = (int64_t)(r4) - (0x00008000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00008000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08005e0a;
L08005e32:
    goto L08005df8;
L08005e34:
    r6 = 0x00010000u;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08005e1e;
L08005e3c:
    r0 = 0x000000B4u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08005dde;
    return r0;
}
