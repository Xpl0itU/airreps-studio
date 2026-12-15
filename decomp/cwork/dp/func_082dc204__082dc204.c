/*
 * func_082dc204 — S865 CM4 image, flash 0x082DC204, 100 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082dc204  push {r4, r5, r6, lr}
 *   0x082dc206  ldr r4, [pc, #0x60]
 *   0x082dc208  ldr r6, [pc, #0x60]
 *   0x082dc20a  ldr.w r5, [r4, #0x22c]
 *   0x082dc20e  ldrb.w r3, [r5, #0x19c]
 *   0x082dc212  cbz r3, #0x82dc22e
 *   0x082dc214  ldr r3, [pc, #0x58]
 *   0x082dc216  ldr.w r3, [r3, #0x1b4]
 *   0x082dc21a  movw r0, #0x153
 *   0x082dc21e  ubfx r3, r3, #0x10, #0xc
 *   0x082dc222  str.w r3, [r4, #0x320]
 *   0x082dc226  str r3, [r6, #0x38]
 *   0x082dc228  bl #0x830a130
 *   0x082dc22c  str r0, [r6, #0x40]
 *   0x082dc22e  movs r0, #0x18
 *   0x082dc230  bl #0x83093a0
 *   0x082dc234  mov r0, r5
 *   0x082dc236  bl #0x830a030
 *   0x082dc23a  ldrb.w r3, [r4, #0x304]
 *   0x082dc23e  subs r3, #1
 *   0x082dc240  cmp r3, #5
 *   0x082dc242  bls #0x82dc250
 *   0x082dc244  ldr r1, [pc, #0x2c]
 *   0x082dc246  ldr r0, [pc, #0x30]
 *   0x082dc248  movw r2, #0xb49
 *   0x082dc24c  bl #0x8267dd4
 *   0x082dc250  ldrb.w r2, [r4, #0x304]
 *   0x082dc254  ldr r3, [pc, #0x24]
 *   0x082dc256  ldr.w r3, [r3, r2, lsl #2]
 *   0x082dc25a  str r3, [r6, #0x14]
 *   0x082dc25c  movs r2, #0
 *   0x082dc25e  strb.w r2, [r6, #0x20]
 *   0x082dc262  pop.w {r4, r5, r6, lr}
 *   0x082dc266  bx r3
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083093a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a030(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a130(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082dc204(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082dc204;
L082dc204:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x04025B98u;
    r6 = 0x0402445Cu;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 556));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 412));
    if (r3 == 0) goto L082dc22e;
L082dc214:
    r3 = 0xB0010000u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436));
    r0 = 0x0153u;
    r3 = (r3 >> 16) & 0x00000FFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 800)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56)) = (uint32_t)r3;
    r0 = ext_0830a130(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 64)) = (uint32_t)r0;
L082dc22e:
    r0 = 0x00000018u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083093a0(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_0830a030(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 772));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082dc250;
L082dc244:
    r1 = 0x0833117Bu;
    r0 = 0x0832E881u;
    r2 = 0x0B49u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082dc250:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 772));
    r3 = 0x08331198u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r2 << 2)));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 32)) = (uint8_t)r2;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
