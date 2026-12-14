/*
 * func_082728c4 — S865 CM4 image, flash 0x082728C4, 186 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x082728c4  push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, lr}
 *   0x082728c8  mov r6, r0
 *   0x082728ca  mov r7, r1
 *   0x082728cc  mov r4, r2
 *   0x082728ce  mov r5, r3
 *   0x082728d0  ldr r0, [pc, #0xac]
 *   0x082728d2  mov r3, r1
 *   0x082728d4  movs r2, #1
 *   0x082728d6  ldr r1, [pc, #0xac]
 *   0x082728d8  bl #0x81fc2e4
 *   0x082728dc  cbz r6, #0x827290c
 *   0x082728de  cbnz r4, #0x82728ea
 *   0x082728e0  movs r5, #0
 *   0x082728e2  mov r0, r5
 *   0x082728e4  add sp, #0x10
 *   0x082728e6  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x082728ea  ldrh r3, [r4, #4]
 *   0x082728ec  strh.w r3, [sp, #0xc]
 *   0x082728f0  add r0, sp, #0xc
 *   0x082728f2  movs r3, #0x13
 *   0x082728f4  strb.w r3, [sp, #0xe]
 *   0x082728f8  bl #0x8271d2c
 *   0x082728fc  ldrh r3, [r4, #4]
 *   0x082728fe  ldr r1, [pc, #0x88]
 *   0x08272900  str r0, [sp]
 *   0x08272902  movs r2, #2
 *   0x08272904  ldr r0, [pc, #0x78]
 *   0x08272906  bl #0x81fc33c
 *   0x0827290a  b #0x82728e0
 *   0x0827290c  ldr r3, [pc, #0x7c]
 *   0x0827290e  ldrb.w r8, [r5, #4]
 *   0x08272912  cmp r7, r3
 *   0x08272914  beq #0x8272926
 *   0x08272916  ldr r2, [pc, #0x78]
 *   0x08272918  movw r3, #0x67f
 *   0x0827291c  add.w r1, r2, #0x49
 *   0x08272920  mov r0, r6
 *   0x08272922  bl #0x81fc7fc
 *   0x08272926  cmp.w r8, #0x3e
 *   0x0827292a  beq #0x82728e0
 *   0x0827292c  ldr r6, [pc, #0x64]
 *   0x0827292e  ldr.w r1, [r6, #0x130]
 *   0x08272932  cbz r1, #0x8272946
 *   0x08272934  movw r3, #0x686
 *   0x08272938  ldr r2, [pc, #0x5c]
 *   0x0827293a  movs r0, #0
 *   0x0827293c  bl #0x82824b0
 *   0x08272940  movs r3, #0
 *   0x08272942  str.w r3, [r6, #0x130]
 *   0x08272946  movs r2, #8
 *   0x08272948  adds r1, r5, #7
 *   0x0827294a  add.w r0, r4, #0x6c
 *   0x0827294e  bl #0x8283798
 *   0x08272952  ldr r2, [r4, #0x68]
 *   0x08272954  cbz r2, #0x827297a
 *   0x08272956  movs r3, #1
 *   0x08272958  strb.w r3, [r4, #0x77]
 *   0x0827295c  movs r1, #0
 *   0x0827295e  ldr r0, [pc, #0x3c]
 *   0x08272960  bl #0x8272104
 *   0x08272964  movw r3, #0x68e
 *   0x08272968  ldr r2, [pc, #0x2c]
 *   0x0827296a  ldr r1, [r4, #0x68]
 *   0x0827296c  mov r5, r0
 *   0x0827296e  movs r0, #0
 *   0x08272970  bl #0x82824b0
 *   0x08272974  movs r3, #0
 *   0x08272976  str r3, [r4, #0x68]
 *   0x08272978  b #0x82728e2
 *   0x0827297a  ldr r5, [pc, #0x24]
 *   0x0827297c  b #0x82728e2
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271d2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082728c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082728c4;
L082728c4:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r3;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r7 = r1;
    r4 = r2;
    r5 = r3;
    r0 = 0x0830F803u;
    r3 = r1;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x06049ECDu;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r6 == 0) goto L0827290c;
L082728de:
    if (r4 != 0) goto L082728ea;
L082728e0:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082728e2:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082728ea:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x0000000Cu;
    r3 = 0x00000013u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 998)) = (uint8_t)r3;
    r0 = ext_08271d2c(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = 0x06049E0Cu;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0830F803u;
    r0 = ext_081fc33c(r0, r1, r2, r3);
    goto L082728e0;
L0827290c:
    r3 = 0x0C01043Eu;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08272926;
L08272916:
    r2 = 0x060D6800u;
    r3 = 0x067Fu;
    r1 = r2 + 0x00000049u;
    r0 = r6;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08272926:
    { int64_t _d = (int64_t)(r8) - (0x0000003Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x0000003Eu)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082728e0;
L0827292c:
    r6 = 0x14241518u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 304));
    if (r1 == 0) goto L08272946;
L08272934:
    r3 = 0x0686u;
    r2 = 0x0832C3E4u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 304)) = (uint32_t)r3;
L08272946:
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (0x00000007u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000007u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r4 + 0x0000006Cu;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104));
    if (r2 == 0) goto L0827297a;
L08272956:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 119)) = (uint8_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x1000000Au;
    r0 = ext_08272104(r0, r1, r2, r3);
    r3 = 0x068Eu;
    r2 = 0x0832C3E4u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104));
    r5 = r0;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104)) = (uint32_t)r3;
    goto L082728e2;
L0827297a:
    r5 = 0x03FFFFF1u;
    goto L082728e2;
    return r0;
}
