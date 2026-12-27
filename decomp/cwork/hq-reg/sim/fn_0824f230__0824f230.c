/*
 * fn_0824f230 — S865 CM4 image, flash 0x0824F230, 112 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0824f230  push {r4, r5, lr}
 *   0x0824f232  movs r3, #0
 *   0x0824f234  sub sp, #0x24
 *   0x0824f236  strd r3, r3, [sp, #0x18]
 *   0x0824f23a  add r3, sp, #0x1c
 *   0x0824f23c  str r3, [sp]
 *   0x0824f23e  add r2, sp, #0x14
 *   0x0824f240  mov r4, r0
 *   0x0824f242  add r3, sp, #0x18
 *   0x0824f244  mov r0, r1
 *   0x0824f246  add r1, sp, #0x10
 *   0x0824f248  bl #0x8255704
 *   0x0824f24c  ldr r2, [sp, #0x10]
 *   0x0824f24e  cmp r2, #1
 *   0x0824f250  bne #0x824f26e
 *   0x0824f252  ldr r3, [sp, #0x14]
 *   0x0824f254  cmp r3, #0x56
 *   0x0824f256  bne #0x824f272
 *   0x0824f258  ldr r2, [sp, #0x18]
 *   0x0824f25a  str r2, [sp, #0xc]
 *   0x0824f25c  bl #0x81fdb00
 *   0x0824f260  cmp r0, #0x20
 *   0x0824f262  ldr r2, [sp, #0xc]
 *   0x0824f264  bne #0x824f26e
 *   0x0824f266  ldr r1, [pc, #0x38]
 *   0x0824f268  mov r0, r4
 *   0x0824f26a  bl #0x824f188
 *   0x0824f26e  add sp, #0x24
 *   0x0824f270  pop {r4, r5, pc}
 *   0x0824f272  cmp r3, #0x74
 *   0x0824f274  bne #0x824f26e
 *   0x0824f276  ldr r5, [sp, #0x18]
 *   0x0824f278  ldr r1, [pc, #0x28]
 *   0x0824f27a  ldrb r3, [r5]
 *   0x0824f27c  ldr r0, [pc, #0x28]
 *   0x0824f27e  bl #0x8309260
 *   0x0824f282  bl #0x81fdb00
 *   0x0824f286  cmp r0, #0x20
 *   0x0824f288  bne #0x824f26e
 *   0x0824f28a  ldr r2, [r4]
 *   0x0824f28c  ldrb r3, [r5]
 *   0x0824f28e  strb r3, [r2, #0xc]
 *   0x0824f290  cmp r3, #0
 *   0x0824f292  bne #0x824f26e
 *   0x0824f294  strb r3, [r2]
 *   0x0824f296  mov r1, r4
 *   0x0824f298  mov r0, r4
 *   0x0824f29a  bl #0x8240758
 *   0x0824f29e  b #0x824f26e
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08240758(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824f188(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255704(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0824f230(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0824f230;
L0824f230:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1000)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000001Cu;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000014u;
    r4 = r0;
    r3 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000018u;
    r0 = r1;
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000010u;
    r0 = ext_08255704(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 992));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824f26e;
L0824f252:
    r3 = *(volatile uint32_t *)((_frame + 996));
    { int64_t _d = (int64_t)(r3) - (0x00000056u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000056u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824f272;
L0824f258:
    r2 = *(volatile uint32_t *)((_frame + 1000));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r2;
    r0 = ext_081fdb00(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)((_frame + 988));
    if (!fZ) goto L0824f26e;
L0824f266:
    r1 = 0xF8152000u;
    r0 = r4;
    r0 = ext_0824f188(r0, r1, r2, r3);
L0824f26e:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0824f272:
    { int64_t _d = (int64_t)(r3) - (0x00000074u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000074u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824f26e;
L0824f276:
    r5 = *(volatile uint32_t *)((_frame + 1000));
    r1 = 0x060AA695u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081fdb00(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824f26e;
L0824f28a:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 12)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824f26e;
L0824f294:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r1 = r4;
    r0 = r4;
    r0 = ext_08240758(r0, r1, r2, r3);
    goto L0824f26e;
    return r0;
}
