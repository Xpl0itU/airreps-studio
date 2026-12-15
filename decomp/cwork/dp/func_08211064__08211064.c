/*
 * func_08211064 — S865 CM4 image, flash 0x08211064, 120 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08211064  push {r4, r5, r6, r7, lr}
 *   0x08211066  sub sp, #0x14
 *   0x08211068  mov r7, r0
 *   0x0821106a  mov r6, r1
 *   0x0821106c  bl #0x8212ec4
 *   0x08211070  mov r5, r0
 *   0x08211072  cbz r0, #0x82110c0
 *   0x08211074  ldr.w r0, [r0, #0xa4]
 *   0x08211078  bl #0x820ec64
 *   0x0821107c  mov r4, r0
 *   0x0821107e  cbnz r7, #0x82110c6
 *   0x08211080  cbnz r6, #0x82110d4
 *   0x08211082  cmp r0, #0xe
 *   0x08211084  bhi #0x821108a
 *   0x08211086  adds r4, #1
 *   0x08211088  uxtb r4, r4
 *   0x0821108a  mov r1, r4
 *   0x0821108c  ldr.w r0, [r5, #0xa4]
 *   0x08211090  bl #0x820ebcc
 *   0x08211094  movs r3, #0
 *   0x08211096  mov r0, r4
 *   0x08211098  strd r3, r3, [sp, #4]
 *   0x0821109c  str r3, [sp, #0xc]
 *   0x0821109e  bl #0x820e5d4
 *   0x082110a2  ldr r2, [pc, #0x38]
 *   0x082110a4  mov r3, r0
 *   0x082110a6  movs r1, #0xc
 *   0x082110a8  add r0, sp, #4
 *   0x082110aa  bl #0x83062e0
 *   0x082110ae  add r0, sp, #4
 *   0x082110b0  ldr r4, [r5, #4]
 *   0x082110b2  bl #0x820e4b2
 *   0x082110b6  add r1, sp, #4
 *   0x082110b8  uxth r2, r0
 *   0x082110ba  mov r0, r4
 *   0x082110bc  bl #0x8288c94
 *   0x082110c0  movs r0, #1
 *   0x082110c2  add sp, #0x14
 *   0x082110c4  pop {r4, r5, r6, r7, pc}
 *   0x082110c6  cmp r7, #1
 *   0x082110c8  bne #0x821108a
 *   0x082110ca  cbnz r6, #0x82110d8
 *   0x082110cc  cmp r0, #0
 *   0x082110ce  beq #0x821108a
 *   0x082110d0  subs r4, r0, #1
 *   0x082110d2  b #0x8211088
 *   0x082110d4  movs r4, #0xf
 *   0x082110d6  b #0x821108a
 *   0x082110d8  movs r4, #0
 *   0x082110da  b #0x821108a
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e5d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ebcc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ec64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212ec4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288c94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08211064(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08211064;
L08211064:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r0;
    r6 = r1;
    r0 = ext_08212ec4(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L082110c0;
L08211074:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 164));
    r0 = ext_0820ec64(r0, r1, r2, r3);
    r4 = r0;
    if (r7 != 0) goto L082110c6;
L08211080:
    if (r6 != 0) goto L082110d4;
L08211082:
    { int64_t _d = (int64_t)(r0) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Eu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0821108a;
L08211086:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L08211088:
    r4 = r4 & 0xFFu;
L0821108a:
    r1 = r4;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 164));
    r0 = ext_0820ebcc(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    *(volatile uint32_t *)((_frame + 988)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 988)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r0 = ext_0820e5d4(r0, r1, r2, r3);
    r2 = 0x0831098Eu;
    r3 = r0;
    r1 = 0x0000000Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r2 = r0 & 0xFFFFu;
    r0 = r4;
    r0 = ext_08288c94(r0, r1, r2, r3);
L082110c0:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082110c6:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821108a;
L082110ca:
    if (r6 != 0) goto L082110d8;
L082110cc:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821108a;
L082110d0:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L08211088;
L082110d4:
    r4 = 0x0000000Fu;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821108a;
L082110d8:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821108a;
    return r0;
}
