/*
 * func_08287854 — S865 CM4 image, flash 0x08287854, 172 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x08287854  push {r4, r5, r6, lr}
 *   0x08287856  sub sp, #0x18
 *   0x08287858  movs r3, #0
 *   0x0828785a  mov r4, r0
 *   0x0828785c  mov r6, r2
 *   0x0828785e  str r3, [sp, #4]
 *   0x08287860  mov r5, r1
 *   0x08287862  cbnz r1, #0x8287872
 *   0x08287864  ldr r2, [pc, #0x98]
 *   0x08287866  movs r3, #0x65
 *   0x08287868  add.w r1, r2, #0x50
 *   0x0828786c  mov r0, r5
 *   0x0828786e  bl #0x81fc7fc
 *   0x08287872  ldr r1, [pc, #0x90]
 *   0x08287874  ldr r0, [pc, #0x90]
 *   0x08287876  mov r3, r4
 *   0x08287878  movs r2, #1
 *   0x0828787a  bl #0x81fc310
 *   0x0828787e  cmp r4, #0x40
 *   0x08287880  bne #0x82878aa
 *   0x08287882  mov r0, r5
 *   0x08287884  bl #0x8286ad4
 *   0x08287888  str r0, [sp, #4]
 *   0x0828788a  cbnz r0, #0x8287898
 *   0x0828788c  ldr r2, [pc, #0x7c]
 *   0x0828788e  movs r3, #0x6a
 *   0x08287890  add.w r1, r2, #0x50
 *   0x08287894  bl #0x81fc7fc
 *   0x08287898  ldr r3, [sp, #4]
 *   0x0828789a  str r3, [sp, #8]
 *   0x0828789c  add r1, sp, #8
 *   0x0828789e  movs r0, #0x40
 *   0x082878a0  bl #0x827cbd8
 *   0x082878a4  ldr r0, [sp, #4]
 *   0x082878a6  add sp, #0x18
 *   0x082878a8  pop {r4, r5, r6, pc}
 *   0x082878aa  cmp r4, #0x20
 *   0x082878ac  bne #0x82878e4
 *   0x082878ae  add r0, sp, #4
 *   0x082878b0  bl #0x8286550
 *   0x082878b4  mov r3, r0
 *   0x082878b6  cbnz r0, #0x82878d8
 *   0x082878b8  ldr r3, [sp, #4]
 *   0x082878ba  ldrb r2, [r6, #0xa]
 *   0x082878bc  strb.w r2, [r3, #0x30]
 *   0x082878c0  ldrb r2, [r6, #0xb]
 *   0x082878c2  strb.w r2, [r3, #0x31]
 *   0x082878c6  movs r2, #3
 *   0x082878c8  strd r3, r6, [sp, #0x10]
 *   0x082878cc  strh.w r2, [sp, #0xc]
 *   0x082878d0  str r5, [sp, #8]
 *   0x082878d2  add r1, sp, #8
 *   0x082878d4  mov r0, r4
 *   0x082878d6  b #0x82878a0
 *   0x082878d8  ldr r1, [pc, #0x34]
 *   0x082878da  ldr r0, [pc, #0x2c]
 *   0x082878dc  movs r2, #1
 *   0x082878de  bl #0x81fc310
 *   0x082878e2  b #0x82878a4
 *   0x082878e4  mov r3, r4
 *   0x082878e6  ldr r1, [pc, #0x2c]
 *   0x082878e8  ldr r0, [pc, #0x1c]
 *   0x082878ea  movs r2, #1
 *   0x082878ec  bl #0x81fc33c
 *   0x082878f0  ldr r2, [pc, #0x24]
 *   0x082878f2  movs r3, #0x7f
 *   0x082878f4  add.w r1, r2, #0x50
 *   0x082878f8  movs r0, #0
 *   0x082878fa  bl #0x81fc7fc
 *   0x082878fe  b #0x82878a4
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827cbd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08286550(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08286ad4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08287854(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08287854;
L08287854:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r6 = r2;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r5 = r1;
    if (r1 != 0) goto L08287872;
L08287864:
    r2 = 0x060E18E6u;
    r3 = 0x00000065u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000050u;
    r0 = r5;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08287872:
    r1 = 0x0603A95Eu;
    r0 = 0x0830F7BFu;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000040u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082878aa;
L08287882:
    r0 = r5;
    r0 = ext_08286ad4(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    if (r0 != 0) goto L08287898;
L0828788c:
    r2 = 0x060E1954u;
    r3 = 0x0000006Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000050u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08287898:
    r3 = *(volatile uint32_t *)((_frame + 988));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082878a0:
    r0 = ext_0827cbd8(r0, r1, r2, r3);
L082878a4:
    r0 = *(volatile uint32_t *)((_frame + 988));
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082878aa:
    { int64_t _d = (int64_t)(r4) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000020u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082878e4;
L082878ae:
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r0 = ext_08286550(r0, r1, r2, r3);
    r3 = r0;
    if (r0 != 0) goto L082878d8;
L082878b8:
    r3 = *(volatile uint32_t *)((_frame + 988));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 10));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 48)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 11));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 49)) = (uint8_t)r2;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1000)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r6;
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r2;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r5;
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r0 = r4;
    goto L082878a0;
L082878d8:
    r1 = 0x0603A918u;
    r0 = 0x0830F7BFu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    goto L082878a4;
L082878e4:
    r3 = r4;
    r1 = 0x0603A8DDu;
    r0 = 0x0830F7BFu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r2 = 0x060E19BFu;
    r3 = 0x0000007Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000050u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    goto L082878a4;
    return r0;
}
