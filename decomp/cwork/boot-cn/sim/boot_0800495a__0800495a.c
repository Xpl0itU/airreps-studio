/*
 * boot_0800495a — boot region, flash 0x0800495A, 86 bytes.
 * GENERATED candidate (Task CN, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x0800495a  push {r3, r4, r5, lr}
 *   0x0800495c  mov r4, r0
 *   0x0800495e  cbz r0, #0x80049ac
 *   0x08004960  cbz r1, #0x80049ac
 *   0x08004962  cmp r2, #8
 *   0x08004964  bhi #0x800498e
 *   0x08004966  cbz r2, #0x8004992
 *   0x08004968  subs r2, #1
 *   0x0800496a  cmp r2, #7
 *   0x0800496c  bhi #0x8004992
 *   0x0800496e  tbb [pc, r2]
 *   0x0800497a  mov.w r5, #0x200
 *   0x0800497e  mov r0, r4
 *   0x08004980  bl #0x8004930
 *   0x08004984  cbnz r0, #0x800498c
 *   0x08004986  ldr r3, [r4]
 *   0x08004988  add r5, r3
 *   0x0800498a  str r5, [r4]
 *   0x0800498c  pop {r3, r4, r5, pc}
 *   0x0800498e  cmp r2, #0x10
 *   0x08004990  beq #0x80049a6
 *   0x08004992  movs r0, #0x14
 *   0x08004994  b #0x800498c
 *   0x08004996  mov.w r5, #0x100
 *   0x0800499a  b #0x800497e
 *   0x0800499c  movs r5, #0
 *   0x0800499e  b #0x800497e
 *   0x080049a0  mov.w r5, #0x180
 *   0x080049a4  b #0x800497e
 *   0x080049a6  mov.w r5, #0x280
 *   0x080049aa  b #0x800497e
 *   0x080049ac  movs r0, #0xff
 *   0x080049ae  b #0x800498c
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08004930(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_0800495a"), used))
uint32_t boot_0800495a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (int _k = 0; _k < 2048; _k++) _frame[_k] = (uint8_t)((_k - 1024) & 0xFF);
    goto L0800495a;
L0800495a:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if (r0 == 0) goto L080049ac;
L08004960:
    if (r1 == 0) goto L080049ac;
L08004962:
    { int64_t _d = (int64_t)(r2) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000008u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0800498e;
L08004966:
    if (r2 == 0) goto L08004992;
L08004968:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000007u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08004992;
L0800496e:
    switch (r2) {
    case 0: goto L0800499c;
    case 1: goto L08004996;
    case 2: goto L08004992;
    case 3: goto L080049a0;
    case 4: goto L08004992;
    case 5: goto L08004992;
    case 6: goto L08004992;
    case 7: goto L0800497a;
    default: return r0; }
L0800497a:
    r5 = 0x00000200u;
L0800497e:
    r0 = r4;
    r0 = ext_08004930(r0, r1, r2, r3);
    if (r0 != 0) goto L0800498c;
L08004986:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r5 = r5 + r3;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r5;
L0800498c:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800498e:
    { int64_t _d = (int64_t)(r2) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000010u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080049a6;
L08004992:
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800498c;
L08004996:
    r5 = 0x00000100u;
    goto L0800497e;
L0800499c:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800497e;
L080049a0:
    r5 = 0x00000180u;
    goto L0800497e;
L080049a6:
    r5 = 0x00000280u;
    goto L0800497e;
L080049ac:
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800498c;
    return r0;
}
