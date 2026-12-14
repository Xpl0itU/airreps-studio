/*
 * func_0828db40 — S865 CM4 image, flash 0x0828DB40, 150 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x0828db40  push {r4, r5, lr}
 *   0x0828db42  mov r4, r0
 *   0x0828db44  sub sp, #0x14
 *   0x0828db46  bl #0x82832d0
 *   0x0828db4a  ldrb.w r3, [r4, #0x9d]
 *   0x0828db4e  str r3, [sp, #4]
 *   0x0828db50  ldrb.w r3, [r4, #0x9c]
 *   0x0828db54  ldr r0, [pc, #0x80]
 *   0x0828db56  str r3, [sp]
 *   0x0828db58  ldr r1, [pc, #0x80]
 *   0x0828db5a  mov r3, r4
 *   0x0828db5c  movs r2, #3
 *   0x0828db5e  bl #0x81fc310
 *   0x0828db62  mov r0, r4
 *   0x0828db64  bl #0x828f2d0
 *   0x0828db68  cbnz r0, #0x828db9a
 *   0x0828db6a  ldr r3, [r4, #0x24]
 *   0x0828db6c  cbz r3, #0x828db9a
 *   0x0828db6e  mov r0, r4
 *   0x0828db70  bl #0x827a028
 *   0x0828db74  ldrh.w r3, [r4, #0x8c]
 *   0x0828db78  movs r2, #1
 *   0x0828db7a  cmp r3, #0
 *   0x0828db7c  mov r1, r0
 *   0x0828db7e  strb.w r2, [r4, #0x9f]
 *   0x0828db82  it eq
 *   0x0828db84  mov.w r3, #0x102
 *   0x0828db88  ldrb.w r2, [r4, #0x2d]
 *   0x0828db8c  add r0, sp, #0xc
 *   0x0828db8e  bl #0x828d8c8
 *   0x0828db92  mov r5, r0
 *   0x0828db94  bl #0x82832ec
 *   0x0828db98  b #0x828dbb8
 *   0x0828db9a  ldrb.w r3, [r4, #0x9c]
 *   0x0828db9e  cmp r3, #2
 *   0x0828dba0  bne #0x828dbb2
 *   0x0828dba2  ldr r3, [r4, #0x24]
 *   0x0828dba4  cbz r3, #0x828dbb2
 *   0x0828dba6  ldrb.w r3, [r4, #0x9d]
 *   0x0828dbaa  and r3, r3, #0xef
 *   0x0828dbae  cmp r3, #3
 *   0x0828dbb0  bne #0x828dbbe
 *   0x0828dbb2  bl #0x82832ec
 *   0x0828dbb6  ldr r5, [pc, #0x28]
 *   0x0828dbb8  mov r0, r5
 *   0x0828dbba  add sp, #0x14
 *   0x0828dbbc  pop {r4, r5, pc}
 *   0x0828dbbe  mov r0, r4
 *   0x0828dbc0  bl #0x828f63c
 *   0x0828dbc4  mov r5, r0
 *   0x0828dbc6  cbz r0, #0x828dbce
 *   0x0828dbc8  ldr r3, [pc, #0x18]
 *   0x0828dbca  cmp r0, r3
 *   0x0828dbcc  bne #0x828db94
 *   0x0828dbce  movs r3, #0x13
 *   0x0828dbd0  strb.w r3, [r4, #0x9d]
 *   0x0828dbd4  b #0x828db94
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a028(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828d8c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828f2d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828f63c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0828db40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int _itfN = 0, _itfZ = 0, _itfC = 0, _itfV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0828db40;
L0828db40:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 157));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 156));
    r0 = 0x0830F7CEu;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r1 = 0x06036137u;
    r3 = r4;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0828f2d0(r0, r1, r2, r3);
    if (r0 != 0) goto L0828db9a;
L0828db6a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    if (r3 == 0) goto L0828db9a;
L0828db6e:
    r0 = r4;
    r0 = ext_0827a028(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 140));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 159)) = (uint8_t)r2;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfZ) {
        r3 = 0x00000102u;
    }
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 45));
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    r0 = ext_0828d8c8(r0, r1, r2, r3);
    r5 = r0;
L0828db94:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L0828dbb8;
L0828db9a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 156));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828dbb2;
L0828dba2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    if (r3 == 0) goto L0828dbb2;
L0828dba6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 157));
    r3 = (r3 & 0x000000EFu);
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828dbbe;
L0828dbb2:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r5 = 0x03FFFFF1u;
L0828dbb8:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828dbbe:
    r0 = r4;
    r0 = ext_0828f63c(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L0828dbce;
L0828dbc8:
    r3 = 0x03FFFFF9u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828db94;
L0828dbce:
    r3 = 0x00000013u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 157)) = (uint8_t)r3;
    goto L0828db94;
    return r0;
}
