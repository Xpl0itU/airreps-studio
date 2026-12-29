/*
 * fn_08346a0c — S865 CM4 image, flash 0x08346A0C, 92 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08346a0c  push {r3, r4, r5, lr}
 *   0x08346a0e  mov.w r3, #-0x50000000
 *   0x08346a12  movs r5, #0
 *   0x08346a14  str.w r5, [r3, #0x10c]
 *   0x08346a18  ldr r3, [pc, #0x4c]
 *   0x08346a1a  ldrb.w r2, [r3, #0x68]
 *   0x08346a1e  cmp r2, #1
 *   0x08346a20  beq #0x8346a46
 *   0x08346a22  ldr r4, [pc, #0x48]
 *   0x08346a24  bl #0x835e328
 *   0x08346a28  movs r3, #1
 *   0x08346a2a  strb r3, [r4]
 *   0x08346a2c  bl #0x8351e18
 *   0x08346a30  strb r5, [r4]
 *   0x08346a32  bl #0x83663b8
 *   0x08346a36  bl #0x8365fc8
 *   0x08346a3a  bl #0x83469dc
 *   0x08346a3e  pop.w {r3, r4, r5, lr}
 *   0x08346a42  b.w #0x835e470
 *   0x08346a46  ldrb r3, [r3]
 *   0x08346a48  cmp r3, #8
 *   0x08346a4a  bhi #0x8346a62
 *   0x08346a4c  ldr r3, [pc, #0x20]
 *   0x08346a4e  ldr.w r0, [r3, #0x114]
 *   0x08346a52  ldrh.w r1, [r3, #0x118]
 *   0x08346a56  uxth r1, r1
 *   0x08346a58  bl #0x835e544
 *   0x08346a5c  bl #0x835e26c
 *   0x08346a60  b #0x8346a3a
 *   0x08346a62  bl #0x835e578
 *   0x08346a66  b #0x8346a5c
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083469dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08351e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e26c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e328(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e544(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e578(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08365fc8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083663b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08346a0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08346a0c;
L08346a0c:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0xB0000000u;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 268)) = (uint32_t)r5;
    r3 = 0x0402445Cu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 104));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08346a46;
L08346a22:
    r4 = 0x142453A6u;
    r0 = ext_0835e328(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r0 = ext_08351e18(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r5;
    r0 = ext_083663b8(r0, r1, r2, r3);
    r0 = ext_08365fc8(r0, r1, r2, r3);
L08346a3a:
    r0 = ext_083469dc(r0, r1, r2, r3);
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L08346a46:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08346a62;
L08346a4c:
    r3 = 0xB0010000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 276));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 280));
    r1 = r1 & 0xFFFFu;
    r0 = ext_0835e544(r0, r1, r2, r3);
L08346a5c:
    r0 = ext_0835e26c(r0, r1, r2, r3);
    goto L08346a3a;
L08346a62:
    r0 = ext_0835e578(r0, r1, r2, r3);
    goto L08346a5c;
    return r0;
}
