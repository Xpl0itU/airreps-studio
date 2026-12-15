/*
 * func_0829572c — S865 CM4 image, flash 0x0829572C, 96 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0829572c  push {r4, lr}
 *   0x0829572e  ldrsb.w r3, [r0, #0xc]
 *   0x08295732  ldrb r4, [r0, #0xc]
 *   0x08295734  cmp r3, #0
 *   0x08295736  blt #0x8295780
 *   0x08295738  ldr r3, [pc, #0x50]
 *   0x0829573a  ldrb r0, [r3, #9]
 *   0x0829573c  cbz r0, #0x8295744
 *   0x0829573e  ldrb r0, [r1]
 *   0x08295740  cmp r0, #0x87
 *   0x08295742  bne #0x8295784
 *   0x08295744  ldrb r0, [r3, #8]
 *   0x08295746  cmp r0, #0x40
 *   0x08295748  bne #0x8295754
 *   0x0829574a  cmp r4, #0x40
 *   0x0829574c  ldr r0, [pc, #0x40]
 *   0x0829574e  it ne
 *   0x08295750  movs r0, #0
 *   0x08295752  pop {r4, pc}
 *   0x08295754  tst.w r0, #0xef
 *   0x08295758  beq #0x8295784
 *   0x0829575a  ldrb r1, [r1]
 *   0x0829575c  add.w r0, r1, #0x7f
 *   0x08295760  uxtb r0, r0
 *   0x08295762  cmp r0, #1
 *   0x08295764  bls #0x8295784
 *   0x08295766  cmp r1, #0x87
 *   0x08295768  beq #0x8295784
 *   0x0829576a  cbz r2, #0x8295770
 *   0x0829576c  cmp r1, #0x85
 *   0x0829576e  beq #0x8295784
 *   0x08295770  ldrb r3, [r3, #0x10]
 *   0x08295772  cmp r3, #1
 *   0x08295774  bne #0x8295788
 *   0x08295776  cmp r1, #0x88
 *   0x08295778  ldr r0, [pc, #0x14]
 *   0x0829577a  it eq
 *   0x0829577c  movs r0, #0
 *   0x0829577e  b #0x8295752
 *   0x08295780  ldr r0, [pc, #0x10]
 *   0x08295782  b #0x8295752
 *   0x08295784  ldr r0, [pc, #8]
 *   0x08295786  b #0x8295752
 *   0x08295788  movs r0, #0
 *   0x0829578a  b #0x8295752
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_0829572c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0829572c;
L0829572c:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r0 + 12)));
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L08295780;
L08295738:
    r3 = 0x1424193Cu;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    if (r0 == 0) goto L08295744;
L0829573e:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    { int64_t _d = (int64_t)(r0) - (0x00000087u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000087u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295784;
L08295744:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295754;
L0829574a:
    { int64_t _d = (int64_t)(r4) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000040u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x03FFFFF1u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000000u;
    }
L08295752:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08295754:
    _res = (r0 & 0x000000EFu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08295784;
L0829575a:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r0 = r1 + 0x0000007Fu;
    r0 = r0 & 0xFFu;
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08295784;
L08295766:
    { int64_t _d = (int64_t)(r1) - (0x00000087u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000087u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08295784;
L0829576a:
    if (r2 == 0) goto L08295770;
L0829576c:
    { int64_t _d = (int64_t)(r1) - (0x00000085u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000085u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08295784;
L08295770:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295788;
L08295776:
    { int64_t _d = (int64_t)(r1) - (0x00000088u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000088u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x03FFFFF1u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = 0x00000000u;
    }
    goto L08295752;
L08295780:
    r0 = 0x03FFFFFAu;
    goto L08295752;
L08295784:
    r0 = 0x03FFFFF1u;
    goto L08295752;
L08295788:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08295752;
    return r0;
}
