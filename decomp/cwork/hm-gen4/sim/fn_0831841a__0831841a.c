/*
 * fn_0831841a — S865 CM4 image, flash 0x0831841A, 1566 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0831841a  push {lr}
 *   0x0831841c  ldm r4, {r0, r1, r2, r3, r4, r5, r6, r7}
 *   0x0831841e  add r1, sp, #0x3f8
 *   0x08318420  subs r2, #0xfe
 *   0x08318422  cmp r3, #0
 *   0x08318424  strb r0, [r0, r4]
 *   0x08318426  subs r7, r7, r3
 *   0x08318428  ands r0, r0
 *   0x0831842a  strb r0, [r0, #4]
 *   0x0831842c  movs r6, #0
 *   0x0831842e  add r6, sp, #0
 *   0x08318430  nop 
 *   0x08318432  b #0x8318a36
 *   0x08318a36  adds r3, #0xff
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0831841a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0831841a;
L0831841a:
    *(uint32_t *)(_frame + 1020) = lr_;
    _ea = (uintptr_t)r4;
    r0 = *(volatile uint32_t *)((uint8_t *)_ea + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)_ea + 4);
    r2 = *(volatile uint32_t *)((uint8_t *)_ea + 8);
    r3 = *(volatile uint32_t *)((uint8_t *)_ea + 12);
    r4 = *(volatile uint32_t *)((uint8_t *)_ea + 16);
    r5 = *(volatile uint32_t *)((uint8_t *)_ea + 20);
    r6 = *(volatile uint32_t *)((uint8_t *)_ea + 24);
    r7 = *(volatile uint32_t *)((uint8_t *)_ea + 28);
    r1 = (uint32_t)(uintptr_t)(_frame + 1020) + 0x000003F8u;
    { int64_t _d = (int64_t)(r2) - (0x000000FEu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FEu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r4)) = (uint8_t)r0;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r0 = (r0 & r0);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint8_t)r0;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = (uint32_t)(uintptr_t)(_frame + 1020) + 0x00000000u;
    /* nop (no observable effect in model) */
    goto L08318a36;
L08318a36:
    { uint64_t _s = (uint64_t)(r3) + (0x000000FFu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x000000FFu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    return r0;
}
