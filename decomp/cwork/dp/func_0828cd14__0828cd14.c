/*
 * func_0828cd14 — S865 CM4 image, flash 0x0828CD14, 676 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0828cd14  push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, lr}
 *   0x0828cd18  mov r4, r0
 *   0x0828cd1a  mov r3, r0
 *   0x0828cd1c  mov r6, r1
 *   0x0828cd1e  ldr r0, [pc, #0x298]
 *   0x0828cd20  ldr r1, [pc, #0x298]
 *   0x0828cd22  movs r2, #1
 *   0x0828cd24  subs r4, #1
 *   0x0828cd26  bl #0x81fc2e4
 *   0x0828cd2a  cmp r4, #6
 *   0x0828cd2c  bhi.w #0x828cf58
 *   0x0828cd30  tbh [pc, r4, lsl #1]
 *   0x0828cd42  ldr r4, [r6]
 *   0x0828cd44  str r4, [sp, #8]
 *   0x0828cd46  cbz r4, #0x828cd6c
 *   0x0828cd48  ldr r3, [pc, #0x274]
 *   0x0828cd4a  str r3, [r4, #0x20]
 *   0x0828cd4c  mov r0, r4
 *   0x0828cd4e  bl #0x8285ea8
 *   0x0828cd52  str r0, [sp, #0xc]
 *   0x0828cd54  ldr r3, [r4, #0x30]
 *   0x0828cd56  ldr r0, [pc, #0x26c]
 *   0x0828cd58  orr r3, r3, #4
 *   0x0828cd5c  str r3, [r4, #0x30]
 *   0x0828cd5e  add r2, sp, #8
 *   0x0828cd60  movs r1, #0
 *   0x0828cd62  bl #0x81fd558
 *   0x0828cd66  b #0x828cd6c
 *   0x0828cd68  ldr r7, [r6]
 *   0x0828cd6a  cbnz r7, #0x828cd70
 *   0x0828cd6c  movs r4, #0
 *   0x0828cd6e  b #0x828cdec
 *   0x0828cd70  ldr r4, [r7, #0x30]
 *   0x0828cd72  bic r3, r4, #4
 *   0x0828cd76  orr r3, r3, #8
 *   0x0828cd7a  ands r4, r4, #0x10
 *   0x0828cd7e  str r3, [r7, #0x30]
 *   0x0828cd80  beq #0x828cda8
 *   0x0828cd82  mov r0, r7
 *   0x0828cd84  bl #0x8285efc
 *   0x0828cd88  ldr r5, [r7, #0x30]
 *   0x0828cd8a  mov r4, r0
 *   0x0828cd8c  cbz r0, #0x828cddc
 *   0x0828cd8e  bic r5, r5, #0x10
 *   0x0828cd92  ldr r1, [pc, #0x234]
 *   0x0828cd94  str r5, [r7, #0x30]
 *   0x0828cd96  mov r0, r7
 *   0x0828cd98  bl #0x828cc18
 *   0x0828cd9c  mov r4, r0
 *   0x0828cd9e  cbnz r0, #0x828cdb4
 *   0x0828cda0  ldr r3, [r7, #0x30]
 *   0x0828cda2  orr r3, r3, #0x30
 *   0x0828cda6  str r3, [r7, #0x30]
 *   0x0828cda8  ldr r3, [r6]
 *   0x0828cdaa  str r3, [sp, #8]
 *   0x0828cdac  ldr r0, [pc, #0x21c]
 *   0x0828cdae  add r2, sp, #8
 *   0x0828cdb0  movs r1, #0
 *   0x0828cdb2  b #0x828ce1c
 *   0x0828cdb4  ldr r3, [pc, #0x218]
 *   0x0828cdb6  cmp r0, r3
 *   0x0828cdb8  bne #0x828cda8
 *   0x0828cdba  ldr r1, [pc, #0x218]
 *   0x0828cdbc  ldr r0, [pc, #0x1f8]
 *   0x0828cdbe  mov r3, r7
 *   0x0828cdc0  movs r2, #1
 *   0x0828cdc2  bl #0x81fc2e4
 *   0x0828cdc6  movs r3, #3
 *   0x0828cdc8  strb.w r3, [r7, #0x24]
 *   0x0828cdcc  movs r3, #0x20
 *   0x0828cdce  str r3, [r7, #0x28]
 *   0x0828cdd0  add.w r0, r7, #0x1c
 *   0x0828cdd4  bl #0x8281bd8
 *   0x0828cdd8  movs r4, #0
 *   0x0828cdda  b #0x828cda8
 *   0x0828cddc  bic r5, r5, #8
 *   0x0828cde0  mov r2, r0
 *   0x0828cde2  ldr r1, [pc, #0x1f4]
 *   0x0828cde4  ldr r0, [pc, #0x1d0]
 *   0x0828cde6  str r5, [r7, #0x30]
 *   0x0828cde8  bl #0x81fc2e4
 *   0x0828cdec  mov r0, r4
 *   0x0828cdee  add sp, #0x10
 *   0x0828cdf0  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x0828cdf4  ldr r5, [r6]
 *   0x0828cdf6  mov r0, r5
 *   0x0828cdf8  bl #0x8285ea8
 *   0x0828cdfc  ldr r1, [pc, #0x1dc]
 *   0x0828cdfe  bl #0x8283d60
 *   0x0828ce02  mov r3, r0
 *   0x0828ce04  cbz r0, #0x828ce22
 *   0x0828ce06  ldr r1, [pc, #0x1d8]
 *   0x0828ce08  ldr r0, [pc, #0x1ac]
 *   0x0828ce0a  movs r2, #1
 *   0x0828ce0c  bl #0x81fc2e4
 *   0x0828ce10  movs r4, #0
 *   0x0828ce12  ldr r0, [pc, #0x1d0]
 *   0x0828ce14  str r4, [r5, #0x30]
 *   0x0828ce16  add r2, sp, #8
 *   0x0828ce18  str r5, [sp, #8]
 *   0x0828ce1a  mov r1, r4
 *   0x0828ce1c  bl #0x81fd558
 *   0x0828ce20  b #0x828cdec
 *   0x0828ce22  mov r2, r0
 *   0x0828ce24  ldr r1, [pc, #0x1c0]
 *   0x0828ce26  ldr r0, [pc, #0x190]
 *   0x0828ce28  bl #0x81fc2e4
 *   0x0828ce2c  b #0x828ce10
 *   0x0828ce2e  ldr r5, [r6, #8]
 *   0x0828ce30  ldr.w r8, [r6]
 *   0x0828ce34  ldr r1, [pc, #0x1b4]
 *   0x0828ce36  ldr r0, [pc, #0x180]
 *   0x0828ce38  str.w r8, [sp]
 *   0x0828ce3c  mov r3, r5
 *   0x0828ce3e  movs r2, #2
 *   0x0828ce40  bl #0x81fc2e4
 *   0x0828ce44  cmp r5, #0
 *   0x0828ce46  beq #0x828cd6c
 *   0x0828ce48  cmp.w r8, #0
 *   0x0828ce4c  beq #0x828cd6c
 *   0x0828ce4e  ldrh r3, [r5, #6]
 *   0x0828ce50  ldr r1, [pc, #0x19c]
 *   0x0828ce52  add r5, r3
 *   0x0828ce54  mov r0, r5
 *   0x0828ce56  bl #0x83064a6
 *   0x0828ce5a  mov r6, r0
 *   0x0828ce5c  cbz r0, #0x828ce7a
 *   0x0828ce5e  movs r4, #0
 *   0x0828ce60  movs r2, #0xa
 *   0x0828ce62  mov r1, r4
 *   0x0828ce64  adds r0, #5
 *   0x0828ce66  strd r8, r4, [sp, #8]
 *   0x0828ce6a  bl #0x8306788
 *   0x0828ce6e  add r2, sp, #8
 *   0x0828ce70  strb.w r0, [sp, #0xc]
 *   0x0828ce74  mov r1, r4
 *   0x0828ce76  ldr r0, [pc, #0x17c]
 *   0x0828ce78  b #0x828ce1c
 *   0x0828ce7a  ldr r1, [pc, #0x17c]
 *   0x0828ce7c  mov r0, r5
 *   0x0828ce7e  bl #0x83064a6
 *   0x0828ce82  mov r4, r0
 *   0x0828ce84  cbz r0, #0x828cea0
 *   0x0828ce86  movs r2, #0xa
 *   0x0828ce88  mov r1, r6
 *   0x0828ce8a  adds r0, #5
 *   0x0828ce8c  strd r8, r6, [sp, #8]
 *   0x0828ce90  bl #0x8306788
 *   0x0828ce94  add r2, sp, #8
 *   0x0828ce96  strb.w r0, [sp, #0xc]
 *   0x0828ce9a  mov r1, r6
 *   0x0828ce9c  ldr r0, [pc, #0x15c]
 *   0x0828ce9e  b #0x828cd62
 *   0x0828cea0  ldr r1, [pc, #0x15c]
 *   0x0828cea2  mov r0, r5
 *   0x0828cea4  bl #0x83064a6
 *   0x0828cea8  cbz r0, #0x828ceb4
 *   0x0828ceaa  mov r1, r4
 *   0x0828ceac  mov r0, r8
 *   0x0828ceae  bl #0x828ca18
 *   0x0828ceb2  b #0x828cdec
 *   0x0828ceb4  ldr r1, [pc, #0x14c]
 *   0x0828ceb6  mov r0, r5
 *   0x0828ceb8  bl #0x83064a6
 *   0x0828cebc  mov r4, r0
 *   0x0828cebe  cbz r0, #0x828ceca
 *   0x0828cec0  ldr r1, [pc, #0x144]
 *   0x0828cec2  mov r0, r8
 *   0x0828cec4  bl #0x828ca18
 *   0x0828cec8  b #0x828cd6c
 *   0x0828ceca  ldr r1, [pc, #0x140]
 *   0x0828cecc  mov r0, r5
 *   0x0828cece  bl #0x83064a6
 *   0x0828ced2  cmp r0, #0
 *   0x0828ced4  beq.w #0x828cd6c
 *   0x0828ced8  ldr r0, [pc, #0x134]
 *   0x0828ceda  str.w r8, [sp, #8]
 *   0x0828cede  add r2, sp, #8
 *   0x0828cee0  mov r1, r4
 *   0x0828cee2  b #0x828ce1c
 *   0x0828cee4  ldr r5, [r6]
 *   0x0828cee6  ldr r2, [r5, #0x30]
 *   0x0828cee8  ands r6, r2, #8
 *   0x0828ceec  bne.w #0x828cd6c
 *   0x0828cef0  orr r2, r2, #8
 *   0x0828cef4  ldr r1, [pc, #0xd0]
 *   0x0828cef6  str r2, [r5, #0x30]
 *   0x0828cef8  mov r0, r5
 *   0x0828cefa  bl #0x828cc18
 *   0x0828cefe  mov r4, r0
 *   0x0828cf00  cbnz r0, #0x828cf1a
 *   0x0828cf02  ldr r2, [r5, #0x30]
 *   0x0828cf04  orr r2, r2, #8
 *   0x0828cf08  str r2, [r5, #0x30]
 *   0x0828cf0a  mov r1, r0
 *   0x0828cf0c  add r2, sp, #8
 *   0x0828cf0e  ldr r0, [pc, #0xbc]
 *   0x0828cf10  str r5, [sp, #8]
 *   0x0828cf12  bl #0x81fd558
 *   0x0828cf16  str r5, [sp, #8]
 *   0x0828cf18  b #0x828cdac
 *   0x0828cf1a  ldr r3, [pc, #0xb4]
 *   0x0828cf1c  cmp r0, r3
 *   0x0828cf1e  bne #0x828cf16
 *   0x0828cf20  ldr r1, [pc, #0xf0]
 *   0x0828cf22  ldr r0, [pc, #0x94]
 *   0x0828cf24  mov r3, r5
 *   0x0828cf26  movs r2, #1
 *   0x0828cf28  bl #0x81fc2e4
 *   0x0828cf2c  movs r3, #3
 *   0x0828cf2e  strb.w r3, [r5, #0x24]
 *   0x0828cf32  movs r3, #0x20
 *   0x0828cf34  str r3, [r5, #0x28]
 *   0x0828cf36  add.w r0, r5, #0x1c
 *   0x0828cf3a  bl #0x8281bd8
 *   0x0828cf3e  mov r4, r6
 *   0x0828cf40  b #0x828cf16
 *   0x0828cf42  ldr r1, [pc, #0xd4]
 *   0x0828cf44  ldr r0, [r6]
 *   0x0828cf46  bl #0x8285900
 *   0x0828cf4a  mov r4, r0
 *   0x0828cf4c  cbz r0, #0x828cf5c
 *   0x0828cf4e  ldr r1, [pc, #0xcc]
 *   0x0828cf50  movs r2, #0
 *   0x0828cf52  ldr r0, [pc, #0x64]
 *   0x0828cf54  bl #0x81fc2e4
 *   0x0828cf58  ldr r4, [pc, #0xac]
 *   0x0828cf5a  b #0x828cdec
 *   0x0828cf5c  mov.w r2, #0x16c
 *   0x0828cf60  ldr r1, [pc, #0xbc]
 *   0x0828cf62  movs r0, #0xe
 *   0x0828cf64  bl #0x82828f4
 *   0x0828cf68  mov r2, r0
 *   0x0828cf6a  cbnz r0, #0x828cf70
 *   0x0828cf6c  ldr r1, [pc, #0xb4]
 *   0x0828cf6e  b #0x828cf52
 *   0x0828cf70  str r0, [r6, #4]
 *   0x0828cf72  b #0x828cdec
 *   0x0828cf74  ldr r4, [r6]
 *   0x0828cf76  ldr r3, [r4, #0x30]
 *   0x0828cf78  lsls r3, r3, #0x1c
 *   0x0828cf7a  bpl #0x828cf88
 *   0x0828cf7c  ldr r0, [pc, #0x64]
 *   0x0828cf7e  str r4, [sp, #8]
 *   0x0828cf80  add r2, sp, #8
 *   0x0828cf82  movs r1, #0
 *   0x0828cf84  bl #0x81fd558
 *   0x0828cf88  ldrb.w r3, [r4, #0x24]
 *   0x0828cf8c  cbz r3, #0x828cfa6
 *   0x0828cf8e  ldr r1, [pc, #0x98]
 *   0x0828cf90  ldr r0, [pc, #0x24]
 *   0x0828cf92  movs r2, #1
 *   0x0828cf94  bl #0x81fc2e4
 *   0x0828cf98  add.w r0, r4, #0x1c
 *   0x0828cf9c  bl #0x8281c04
 *   0x0828cfa0  movs r3, #0
 *   0x0828cfa2  strb.w r3, [r4, #0x24]
 *   0x0828cfa6  ldr r2, [pc, #0x78]
 *   0x0828cfa8  mov.w r3, #0x186
 *   0x0828cfac  mov r1, r4
 *   0x0828cfae  movs r0, #0xe
 *   0x0828cfb0  bl #0x828298c
 *   0x0828cfb4  b #0x828cd6c
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281bd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281c04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082828f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828298c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283d60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285900(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285ea8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285efc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828ca18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828cc18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083064a6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306788(uint32_t, uint32_t, uint32_t, uint32_t);

static int _shc;
static inline __attribute__((always_inline)) uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline __attribute__((always_inline)) uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t func_0828cd14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828cd14;
L0828cd14:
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
    r4 = r0;
    r3 = r0;
    r6 = r1;
    r0 = 0x0832DCA7u;
    r1 = 0x0602E962u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000006u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0828cf58;
L0828cd30:
    switch (r4) {
    case 0: goto L0828cd42;
    case 1: goto L0828cd68;
    case 2: goto L0828cdf4;
    case 3: goto L0828ce2e;
    case 4: goto L0828cee4;
    case 5: goto L0828cf42;
    case 6: goto L0828cf74;
    default: return r0; }
L0828cd42:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r4;
    if (r4 == 0) goto L0828cd6c;
L0828cd48:
    r3 = 0x0828D02Du;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_08285ea8(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r0 = 0x54000001u;
    r3 = (r3 | 0x00000004u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828cd62:
    r0 = ext_081fd558(r0, r1, r2, r3);
    goto L0828cd6c;
L0828cd68:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    if (r7 != 0) goto L0828cd70;
L0828cd6c:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828cdec;
L0828cd70:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 48));
    r3 = (r4 & ~0x00000004u);
    r3 = (r3 | 0x00000008u);
    r4 = (r4 & 0x00000010u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 48)) = (uint32_t)r3;
    if (fZ) goto L0828cda8;
L0828cd82:
    r0 = r7;
    r0 = ext_08285efc(r0, r1, r2, r3);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 48));
    r4 = r0;
    if (r0 == 0) goto L0828cddc;
L0828cd8e:
    r5 = (r5 & ~0x00000010u);
    r1 = 0x08310EF9u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 48)) = (uint32_t)r5;
    r0 = r7;
    r0 = ext_0828cc18(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0828cdb4;
L0828cda0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 48));
    r3 = (r3 | 0x00000030u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 48)) = (uint32_t)r3;
L0828cda8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
L0828cdac:
    r0 = 0x54000002u;
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828ce1c;
L0828cdb4:
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828cda8;
L0828cdba:
    r1 = 0x0602E91Cu;
    r0 = 0x0832DCA7u;
    r3 = r7;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 36)) = (uint8_t)r3;
    r3 = 0x00000020u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 40)) = (uint32_t)r3;
    r0 = r7 + 0x0000001Cu;
    r0 = ext_08281bd8(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828cda8;
L0828cddc:
    r5 = (r5 & ~0x00000008u);
    r2 = r0;
    r1 = 0x0602E8F1u;
    r0 = 0x0832DCA7u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 48)) = (uint32_t)r5;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
L0828cdec:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828cdf4:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = r5;
    r0 = ext_08285ea8(r0, r1, r2, r3);
    r1 = 0x0828D339u;
    r0 = ext_08283d60(r0, r1, r2, r3);
    r3 = r0;
    if (r0 == 0) goto L0828ce22;
L0828ce06:
    r1 = 0x0602E8AAu;
    r0 = 0x0832DCA7u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
L0828ce10:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x54000003u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48)) = (uint32_t)r4;
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r5;
    r1 = r4;
L0828ce1c:
    r0 = ext_081fd558(r0, r1, r2, r3);
    goto L0828cdec;
L0828ce22:
    r2 = r0;
    r1 = 0x0602E86Eu;
    r0 = 0x0832DCA7u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    goto L0828ce10;
L0828ce2e:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x0602E82Fu;
    r0 = 0x0832DCA7u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r8;
    r3 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828cd6c;
L0828ce48:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828cd6c;
L0828ce4e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r1 = 0x0832DCAFu;
    r5 = r5 + r3;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r6 = r0;
    if (r0 == 0) goto L0828ce7a;
L0828ce5e:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    { uint64_t _s = (uint64_t)(r0) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 992)) = r8;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r4;
    r0 = ext_08306788(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r0;
    r1 = r4;
    r0 = 0x54000008u;
    goto L0828ce1c;
L0828ce7a:
    r1 = 0x0832DCB7u;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0828cea0;
L0828ce86:
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    { uint64_t _s = (uint64_t)(r0) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 992)) = r8;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r6;
    r0 = ext_08306788(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r0;
    r1 = r6;
    r0 = 0x54000007u;
    goto L0828cd62;
L0828cea0:
    r1 = 0x08311F05u;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    if (r0 == 0) goto L0828ceb4;
L0828ceaa:
    r1 = r4;
    r0 = r8;
    r0 = ext_0828ca18(r0, r1, r2, r3);
    goto L0828cdec;
L0828ceb4:
    r1 = 0x0830E857u;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0828ceca;
L0828cec0:
    r1 = 0x03FFFFF1u;
    r0 = r8;
    r0 = ext_0828ca18(r0, r1, r2, r3);
    goto L0828cd6c;
L0828ceca:
    r1 = 0x0832D556u;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828cd6c;
L0828ced8:
    r0 = 0x54000006u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r8;
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r1 = r4;
    goto L0828ce1c;
L0828cee4:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    r6 = (r2 & 0x00000008u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828cd6c;
L0828cef0:
    r2 = (r2 | 0x00000008u);
    r1 = 0x08310EF9u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48)) = (uint32_t)r2;
    r0 = r5;
    r0 = ext_0828cc18(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0828cf1a;
L0828cf02:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    r2 = (r2 | 0x00000008u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48)) = (uint32_t)r2;
    r1 = r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r0 = 0x54000002u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r5;
    r0 = ext_081fd558(r0, r1, r2, r3);
L0828cf16:
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r5;
    goto L0828cdac;
L0828cf1a:
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828cf16;
L0828cf20:
    r1 = 0x0602E7E9u;
    r0 = 0x0832DCA7u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 36)) = (uint8_t)r3;
    r3 = 0x00000020u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 40)) = (uint32_t)r3;
    r0 = r5 + 0x0000001Cu;
    r0 = ext_08281bd8(r0, r1, r2, r3);
    r4 = r6;
    goto L0828cf16;
L0828cf42:
    r1 = 0x0828CD15u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_08285900(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0828cf5c;
L0828cf4e:
    r1 = 0x0602E7A8u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828cf52:
    r0 = 0x0832DCA7u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
L0828cf58:
    r4 = 0x03FFFFF1u;
    goto L0828cdec;
L0828cf5c:
    r2 = 0x0000016Cu;
    r1 = 0x0832DCD5u;
    r0 = 0x0000000Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082828f4(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L0828cf70;
L0828cf6c:
    r1 = 0x0602E769u;
    goto L0828cf52;
L0828cf70:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r0;
    goto L0828cdec;
L0828cf74:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r3 = sh_lsl(r3, 0x0000001Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0828cf88;
L0828cf7c:
    r0 = 0x54000003u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r4;
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd558(r0, r1, r2, r3);
L0828cf88:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    if (r3 == 0) goto L0828cfa6;
L0828cf8e:
    r1 = 0x0602E72Eu;
    r0 = 0x0832DCA7u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = r4 + 0x0000001Cu;
    r0 = ext_08281c04(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint8_t)r3;
L0828cfa6:
    r2 = 0x0832DCD5u;
    r3 = 0x00000186u;
    r1 = r4;
    r0 = 0x0000000Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828298c(r0, r1, r2, r3);
    goto L0828cd6c;
    return r0;
}
