/*
 * boot_08004a00 — boot region, flash 0x08004A00, 62 bytes.
 * GENERATED candidate (Task CE, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x08004a00  push {r0, r1, r2, r3, r4, r5, r6, lr}
 *   0x08004a02  mov r6, r0
 *   0x08004a04  mov r5, r1
 *   0x08004a06  mov r4, r2
 *   0x08004a08  add.w r1, sp, #7
 *   0x08004a0c  mov r2, r0
 *   0x08004a0e  add r0, sp, #0xc
 *   0x08004a10  bl #0x800495a
 *   0x08004a14  cbnz r0, #0x8004a36
 *   0x08004a16  mov r2, r6
 *   0x08004a18  add.w r1, sp, #7
 *   0x08004a1c  add r0, sp, #8
 *   0x08004a1e  bl #0x80049b0
 *   0x08004a22  cbnz r0, #0x8004a36
 *   0x08004a24  ldr r3, [sp, #0xc]
 *   0x08004a26  cmp r3, r5
 *   0x08004a28  bhi #0x8004a3a
 *   0x08004a2a  ldr r3, [sp, #8]
 *   0x08004a2c  adds r1, r4, r5
 *   0x08004a2e  subs r2, r1, #1
 *   0x08004a30  cmp r2, r3
 *   0x08004a32  it hi
 *   0x08004a34  movs r0, #0xfc
 *   0x08004a36  add sp, #0x10
 *   0x08004a38  pop {r4, r5, r6, pc}
 *   0x08004a3a  movs r0, #0xff
 *   0x08004a3c  b #0x8004a36
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800495a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080049b0(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_08004a00"), used))
uint32_t boot_08004a00(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08004a00;
L08004a00:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r5 = r1;
    r4 = r2;
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000007u;
    r2 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    r0 = ext_0800495a(r0, r1, r2, r3);
    if (r0 != 0) goto L08004a36;
L08004a16:
    r2 = r6;
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000007u;
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000008u;
    r0 = ext_080049b0(r0, r1, r2, r3);
    if (r0 != 0) goto L08004a36;
L08004a24:
    r3 = *(uint32_t *)((_frame + 1004));
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08004a3a;
L08004a2a:
    r3 = *(uint32_t *)((_frame + 1000));
    { uint64_t _s = (uint64_t)(r4) + (r5);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((_itfC && !_itfZ)) {
        r0 = 0x000000FCu;
        _res = r0;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
L08004a36:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08004a3a:
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08004a36;
    return r0;
}
