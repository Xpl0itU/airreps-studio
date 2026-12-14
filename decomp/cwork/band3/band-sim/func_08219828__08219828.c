/*
 * func_08219828 — S865 CM4 image, flash 0x08219828, 186 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x08219828  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0821982c  mov r4, r0
 *   0x0821982e  sub sp, #0x34
 *   0x08219830  movs r0, #0xc8
 *   0x08219832  bl #0x820e492
 *   0x08219836  movs r5, #0
 *   0x08219838  cmp r4, r5
 *   0x0821983a  mov.w r2, #2
 *   0x0821983e  mov r1, r0
 *   0x08219840  mov r6, r0
 *   0x08219842  ite ne
 *   0x08219844  movs r3, #6
 *   0x08219846  mov r3, r5
 *   0x08219848  add.w r0, sp, #0x2f
 *   0x0821984c  strb.w r5, [sp, #0x2f]
 *   0x08219850  bl #0x82196a8
 *   0x08219854  ldrb.w r2, [sp, #0x2f]
 *   0x08219858  ldr.w sb, [pc, #0x8c]
 *   0x0821985c  cbz r2, #0x8219882
 *   0x0821985e  movs r1, #2
 *   0x08219860  mov r0, r6
 *   0x08219862  bl #0x82197b8
 *   0x08219866  ldr.w sl, [pc, #0x84]
 *   0x0821986a  ldr.w fp, [pc, #0x84]
 *   0x0821986e  mov r8, r6
 *   0x08219870  mov r7, sb
 *   0x08219872  ldrb.w r3, [sp, #0x2f]
 *   0x08219876  adds r2, r7, #6
 *   0x08219878  cmp r3, r5
 *   0x0821987a  add.w r4, r8, #0x14
 *   0x0821987e  str r2, [sp, #0x24]
 *   0x08219880  bhi #0x8219898
 *   0x08219882  ldrb.w r3, [sp, #0x2f]
 *   0x08219886  strb.w r3, [sb, #0x199]
 *   0x0821988a  mov r0, r6
 *   0x0821988c  bl #0x820e486
 *   0x08219890  ldr r0, [pc, #0x50]
 *   0x08219892  add sp, #0x34
 *   0x08219894  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08219898  ldr r2, [r4, #-0x8]
 *   0x0821989c  str r2, [sp, #0x1c]
 *   0x0821989e  ldrb r2, [r4, #-0xf]
 *   0x082198a2  str r2, [sp, #0x18]
 *   0x082198a4  ldrb r2, [r4, #-0x10]
 *   0x082198a8  str r2, [sp, #0x14]
 *   0x082198aa  ldrb r2, [r4, #-0x11]
 *   0x082198ae  str r2, [sp, #0x10]
 *   0x082198b0  ldrb r2, [r4, #-0x12]
 *   0x082198b4  str r2, [sp, #0xc]
 *   0x082198b6  ldrb r2, [r4, #-0x13]
 *   0x082198ba  str r2, [sp, #8]
 *   0x082198bc  ldrb r2, [r4, #-0x14]
 *   0x082198c0  mov r1, sl
 *   0x082198c2  strd r5, r2, [sp]
 *   0x082198c6  mov r0, fp
 *   0x082198c8  movs r2, #9
 *   0x082198ca  bl #0x8309260
 *   0x082198ce  mov r1, r8
 *   0x082198d0  add.w r0, r7, #0x19a
 *   0x082198d4  movs r2, #6
 *   0x082198d6  bl #0x820e4aa
 *   0x082198da  adds r5, #1
 *   0x082198dc  ldr r7, [sp, #0x24]
 *   0x082198de  mov r8, r4
 *   0x082198e0  b #0x8219872
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e486(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e492(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082196a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082197b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08219828(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08219828;
L08219828:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = 0x000000C8u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820e492(r0, r1, r2, r3);
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r4) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r5)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    r1 = r0;
    r6 = r0;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfZ) {
        r3 = 0x00000006u;
        _res = r3;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (_itfZ) {
        r3 = r5;
    }
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000002Fu;
    *(volatile uint8_t *)((_frame + 983)) = (uint8_t)r5;
    r0 = ext_082196a8(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)((_frame + 983));
    r9 = 0x14233170u;
    if (r2 == 0) goto L08219882;
L0821985e:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_082197b8(r0, r1, r2, r3);
    r10 = 0x0607CA9Au;
    r11 = 0x08339484u;
    r8 = r6;
    r7 = r9;
L08219872:
    r3 = *(volatile uint8_t *)((_frame + 983));
    { uint64_t _s = (uint64_t)(r7) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r8 + 0x00000014u;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r2;
    if ((fC && !fZ)) goto L08219898;
L08219882:
    r3 = *(volatile uint8_t *)((_frame + 983));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 409)) = (uint8_t)r3;
    r0 = r6;
    r0 = ext_0820e486(r0, r1, r2, r3);
    r0 = 0x14233309u;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08219898:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -8));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -15));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -16));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -17));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -18));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -19));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -20));
    r1 = r10;
    *(volatile uint32_t *)((_frame + 936)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r2;
    r0 = r11;
    r2 = 0x00000009u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = r8;
    r0 = r7 + 0x0000019Au;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r7 = *(volatile uint32_t *)((_frame + 972));
    r8 = r4;
    goto L08219872;
    return r0;
}
