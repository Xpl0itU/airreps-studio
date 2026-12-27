/*
 * boot_0800326c — boot region, flash 0x0800326C, entry of shared-body
 * unit span [0x0800326C, 0x080032D4).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x0800326c  ldr r3, [pc, #0x5c]
 *   0x0800326e  push {r4, r5, r6, lr}
 *   0x08003270  movs r4, #0
 *   0x08003272  strb.w r4, [r3, #0x184]
 *   0x08003276  cbnz r1, #0x80032c2
 *   0x08003278  ldr r3, [r0]
 *   0x0800327a  movs r2, #0x30
 *   0x0800327c  strb r2, [r3]
 *   0x0800327e  ldr r3, [r0]
 *   0x08003280  adds r3, #1
 *   0x08003282  str r3, [r0]
 *   0x08003284  pop {r4, r5, r6, pc}
 *   0x08003286  udiv r5, r1, r2
 *   0x0800328a  mls r4, r2, r5, r1
 *   0x0800328e  cmp r4, #9
 *   0x08003290  mov r1, r5
 *   0x08003292  bhi #0x80032b6
 *   0x08003294  adds r4, #0x30
 *   0x08003296  strb r4, [r3, #-0x1]
 *   0x0800329a  subs r3, #1
 *   0x0800329c  cmp r1, #0
 *   0x0800329e  bne #0x8003286
 *   0x080032a0  subs r3, #1
 *   0x080032a2  ldrb r2, [r3, #1]!
 *   0x080032a6  cmp r2, #0
 *   0x080032a8  beq #0x8003284
 *   0x080032aa  ldr r1, [r0]
 *   0x080032ac  strb r2, [r1]
 *   0x080032ae  ldr r2, [r0]
 *   0x080032b0  adds r2, #1
 *   0x080032b2  str r2, [r0]
 *   0x080032b4  b #0x80032a2
 *   0x080032b6  cmp r2, #0x10
 *   0x080032b8  bne #0x800329c
 *   0x080032ba  add r4, r6
 *   0x080032bc  ldrb r4, [r4, #-0xa]
 *   0x080032c0  b #0x8003296
 *   0x080032c2  ldr r6, [pc, #0xc]
 *   0x080032c4  add.w r3, r3, #0x184
 *   0x080032c8  b #0x800329c
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

__attribute__((section(".text.func_0800326c"), used))
uint32_t boot_0800326c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800326c;
L0800326c:
    r3 = 0x04015000u;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 388)) = (uint8_t)r4;
    if (r1 != 0) goto L080032c2;
L08003278:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r3;
L08003284:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08003286:
    r5 = r2 ? (r1 / r2) : 0;
    r4 = r1 - r2 * r5;
    { int64_t _d = (int64_t)(r4) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000009u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    if ((fC && !fZ)) goto L080032b6;
L08003294:
    { uint64_t _s = (uint64_t)(r4) + (0x00000030u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000030u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L08003296:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -1)) = (uint8_t)r4;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L0800329c:
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08003286;
L080032a0:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L080032a2:
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r3 + 1));
    r2 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r3 = (uint32_t)_ea;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08003284;
L080032aa:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r2;
    goto L080032a2;
L080032b6:
    { int64_t _d = (int64_t)(r2) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000010u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800329c;
L080032ba:
    r4 = r4 + r6;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -10));
    goto L08003296;
L080032c2:
    r6 = 0x0400619Cu;
    r3 = r3 + 0x00000184u;
    goto L0800329c;
    return r0;
}
