/*
 * func_0826bcb0 — S865 CM4 image, flash 0x0826BCB0, 72 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0826bcb0  push {r3, r4, r5, lr}
 *   0x0826bcb2  mov r4, r0
 *   0x0826bcb4  bl #0x829688c
 *   0x0826bcb8  bl #0x829728c
 *   0x0826bcbc  cbz r0, #0x826bcf2
 *   0x0826bcbe  ldr r3, [pc, #0x38]
 *   0x0826bcc0  ldr r5, [r3]
 *   0x0826bcc2  adds r5, #0x24
 *   0x0826bcc4  adds r4, #8
 *   0x0826bcc6  ldr r1, [pc, #0x34]
 *   0x0826bcc8  mov r2, r4
 *   0x0826bcca  mov r0, r5
 *   0x0826bccc  bl #0x8281ef2
 *   0x0826bcd0  cbz r0, #0x826bce2
 *   0x0826bcd2  ldr r2, [pc, #0x2c]
 *   0x0826bcd4  movw r3, #0x27e
 *   0x0826bcd8  add.w r1, r2, #0x46
 *   0x0826bcdc  movs r0, #0
 *   0x0826bcde  bl #0x81fc7fc
 *   0x0826bce2  movs r2, #0
 *   0x0826bce4  mov r1, r4
 *   0x0826bce6  mov r0, r5
 *   0x0826bce8  bl #0x8281ea4
 *   0x0826bcec  bl #0x82968cc
 *   0x0826bcf0  pop {r3, r4, r5, pc}
 *   0x0826bcf2  ldr r3, [pc, #0x10]
 *   0x0826bcf4  ldr r5, [r3]
 *   0x0826bcf6  b #0x826bcc4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829688c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082968cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829728c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0826bcb0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0826bcb0;
L0826bcb0:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_0829688c(r0, r1, r2, r3);
    r0 = ext_0829728c(r0, r1, r2, r3);
    if (r0 == 0) goto L0826bcf2;
L0826bcbe:
    r3 = 0x142416FCu;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { uint64_t _s = (uint64_t)(r5) + (0x00000024u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000024u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
L0826bcc4:
    { uint64_t _s = (uint64_t)(r4) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r1 = 0x0826B9CDu;
    r2 = r4;
    r0 = r5;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    if (r0 == 0) goto L0826bce2;
L0826bcd2:
    r2 = 0x060D3BD7u;
    r3 = 0x027Eu;
    r1 = r2 + 0x00000046u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826bce2:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r5;
    r0 = ext_08281ea4(r0, r1, r2, r3);
    r0 = ext_082968cc(r0, r1, r2, r3);
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0826bcf2:
    r3 = 0x14241898u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    goto L0826bcc4;
    return r0;
}
