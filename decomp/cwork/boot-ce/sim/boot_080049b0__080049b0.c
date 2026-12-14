/*
 * boot_080049b0 — boot region, flash 0x080049B0, 80 bytes.
 * GENERATED candidate (Task CE, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x080049b0  push {r0, r1, r4, lr}
 *   0x080049b2  mov r4, r0
 *   0x080049b4  cbz r0, #0x80049f8
 *   0x080049b6  cbz r1, #0x80049f8
 *   0x080049b8  subs r2, #1
 *   0x080049ba  uxth r2, r2
 *   0x080049bc  cmp r2, #0xf
 *   0x080049be  ittet ls
 *   0x080049c0  ldr r3, [pc, #0x38]
 *   0x080049c2  adds r2, r2, r3
 *   0x080049c4  movs r2, #0
 *   0x080049c6  ldrb.w r2, [r2, #0x59c]
 *   0x080049ca  subs r3, r2, #1
 *   0x080049cc  adds r3, #3
 *   0x080049ce  bhi #0x80049f8
 *   0x080049d0  cmp r2, #0x20
 *   0x080049d2  bne #0x80049ec
 *   0x080049d4  add r0, sp, #4
 *   0x080049d6  bl #0x8004930
 *   0x080049da  ldr r3, [sp, #4]
 *   0x080049dc  add.w r3, r3, #0x1000
 *   0x080049e0  str r3, [r4]
 *   0x080049e2  ldr r3, [r4]
 *   0x080049e4  subs r3, #1
 *   0x080049e6  str r3, [r4]
 *   0x080049e8  movs r0, #0
 *   0x080049ea  b #0x80049f4
 *   0x080049ec  bl #0x800495a
 *   0x080049f0  cmp r0, #0
 *   0x080049f2  beq #0x80049e2
 *   0x080049f4  add sp, #8
 *   0x080049f6  pop {r4, pc}
 *   0x080049f8  movs r0, #0xff
 *   0x080049fa  b #0x80049f4
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08004930(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800495a(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_080049b0"), used))
uint32_t boot_080049b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L080049b0;
L080049b0:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if (r0 == 0) goto L080049f8;
L080049b6:
    if (r1 == 0) goto L080049f8;
L080049b8:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 & 0xFFFFu;
    { int64_t _d = (int64_t)(r2) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Fu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((!_itfC || _itfZ)) {
        r3 = 0x04005B6Cu;
    }
    if ((!_itfC || _itfZ)) {
        { uint64_t _s = (uint64_t)(r2) + (r3);
          _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
          fV = (int)((((r2) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
        r2 = _res;
    }
    if ((_itfC && !_itfZ)) {
        r2 = 0x00000000u;
        _res = r2;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if ((!_itfC || _itfZ)) {
        r2 = *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1436));
    }
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r3) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if ((fC && !fZ)) goto L080049f8;
L080049d0:
    { int64_t _d = (int64_t)(r2) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000020u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080049ec;
L080049d4:
    r0 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000004u;
    r0 = ext_08004930(r0, r1, r2, r3);
    r3 = *(uint32_t *)((_frame + 1012));
    r3 = r3 + 0x00001000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
L080049e2:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080049f4;
L080049ec:
    r0 = ext_0800495a(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080049e2;
L080049f4:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L080049f8:
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080049f4;
    return r0;
}
