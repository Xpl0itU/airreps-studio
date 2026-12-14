/*
 * boot_080051ec — boot region, flash 0x080051EC, 50 bytes.
 * GENERATED candidate (Task CE, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x080051ec  push {r4, lr}
 *   0x080051ee  movs r3, #2
 *   0x080051f0  sub sp, #0x18
 *   0x080051f2  strd r0, r3, [sp, #8]
 *   0x080051f6  movs r2, #0x6b
 *   0x080051f8  str r3, [sp, #0x14]
 *   0x080051fa  strb.w r2, [sp, #4]
 *   0x080051fe  str r1, [sp, #0x10]
 *   0x08005200  movs r4, #0
 *   0x08005202  add r0, sp, #4
 *   0x08005204  bl #0x800c140
 *   0x08005208  adds r4, #1
 *   0x0800520a  tst.w r0, #0xff
 *   0x0800520e  uxtb r4, r4
 *   0x08005210  beq #0x8005218
 *   0x08005212  cmp r4, #0x3d
 *   0x08005214  bne #0x8005202
 *   0x08005216  b #0x8005216
 *   0x08005218  mov r0, r4
 *   0x0800521a  add sp, #0x18
 *   0x0800521c  pop {r4, pc}
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800c140(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_080051ec"), used))
uint32_t boot_080051ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    (void)_frame; (void)lr_;
    goto L080051ec;
L080051ec:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 1000)) = r0;
    *(uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r3;
    r2 = 0x0000006Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 1012)) = (uint32_t)r3;
    *(uint8_t *)((_frame + 996)) = (uint8_t)r2;
    *(uint32_t *)((_frame + 1008)) = (uint32_t)r1;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08005202:
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000004u;
    r0 = ext_0800c140(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    _res = (r0 & 0x000000FFu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 & 0xFFu;
    if (fZ) goto L08005218;
L08005212:
    { int64_t _d = (int64_t)(r4) - (0x0000003Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000003Du)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08005202;
L08005216:
    goto L08005216;
L08005218:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
