/*
 * fn_0836183a — S865 CM4 image, flash 0x0836183A, 60 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0836183a  strh r3, [r7, #4]
 *   0x0836183c  ldrd r2, r3, [sb, #8]
 *   0x08361840  adds r2, r2, r5
 *   0x08361842  adc r3, r3, #0
 *   0x08361846  strd r2, r3, [sb, #8]
 *   0x0836184a  mov r1, r6
 *   0x0836184c  mov r2, r6
 *   0x0836184e  mov r0, r7
 *   0x08361850  bl #0x835e6c4
 *   0x08361854  ldrb.w r0, [sb, #0x64]
 *   0x08361858  ldr.w r3, [sb, #0x5c]
 *   0x0836185c  subs r0, #1
 *   0x0836185e  add.w r2, sb, #0xa0
 *   0x08361862  muls r0, r3, r0
 *   0x08361864  mov r1, r6
 *   0x08361866  bl #0x835e6c4
 *   0x0836186a  ldr.w r3, [sb, #0x234]
 *   0x0836186e  ldr r3, [r3, #0x44]
 *   0x08361870  cmp sb, r3
 *   0x08361872  ittt eq
 *   0x08361874  ldr r3, [pc, #0x1f0]
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835e6c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0836183a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0836183a;
L0836183a:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 4)) = (uint16_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 8));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r9 + 8)) + 4);
    { uint64_t _s = (uint64_t)(r2) + (r5);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r3) + (0x00000000u) + fC;
      _res = (uint32_t)_s; }
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 8)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r9 + 8)) + 4) = r3;
    r1 = r6;
    r2 = r6;
    r0 = r7;
    r0 = ext_0835e6c4(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 100));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 92));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r2 = r9 + 0x000000A0u;
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = ext_0835e6c4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 564));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 68));
    { int64_t _d = (int64_t)(r9) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r3)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x14245AF8u;
    }
    return r0;
}
