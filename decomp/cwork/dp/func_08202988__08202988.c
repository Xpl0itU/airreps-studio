/*
 * func_08202988 — S865 CM4 image, flash 0x08202988, 666 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08202988  push.w {r4, r5, r6, r7, r8, lr}
 *   0x0820298c  sub sp, #0x28
 *   0x0820298e  strd r2, r3, [sp]
 *   0x08202992  ldr r0, [pc, #0x290]
 *   0x08202994  mov r6, r2
 *   0x08202996  mov r5, r3
 *   0x08202998  movs r2, #3
 *   0x0820299a  mov r3, r1
 *   0x0820299c  ldr r1, [pc, #0x288]
 *   0x0820299e  bl #0x8309260
 *   0x082029a2  movs r2, #1
 *   0x082029a4  add r1, sp, #0x14
 *   0x082029a6  mov.w r0, #0x100
 *   0x082029aa  bl #0x81ff2dc
 *   0x082029ae  cmp r0, #0
 *   0x082029b0  beq.w #0x8202ad2
 *   0x082029b4  add r1, sp, #0x14
 *   0x082029b6  movs r0, #1
 *   0x082029b8  bl #0x81fed7c
 *   0x082029bc  cmp r6, #1
 *   0x082029be  mov r7, r0
 *   0x082029c0  bne.w #0x8202b76
 *   0x082029c4  cmp r0, #0
 *   0x082029c6  beq #0x8202ac4
 *   0x082029c8  ldrb r3, [r0, #0x14]
 *   0x082029ca  ldr r4, [pc, #0x260]
 *   0x082029cc  cbz r3, #0x82029e4
 *   0x082029ce  ldr r0, [r0, #8]
 *   0x082029d0  bl #0x82753e4
 *   0x082029d4  ldr r3, [pc, #0x258]
 *   0x082029d6  cmp r0, r3
 *   0x082029d8  beq #0x82029dc
 *   0x082029da  cbnz r0, #0x82029e4
 *   0x082029dc  ldrb r3, [r4]
 *   0x082029de  orr r3, r3, #4
 *   0x082029e2  strb r3, [r4]
 *   0x082029e4  ldr r3, [pc, #0x24c]
 *   0x082029e6  ldr r3, [r3]
 *   0x082029e8  cbz r3, #0x8202a00
 *   0x082029ea  ldrb r3, [r3, #3]
 *   0x082029ec  cbz r3, #0x8202a00
 *   0x082029ee  movs r1, #0
 *   0x082029f0  mov r0, r1
 *   0x082029f2  bl #0x81ff084
 *   0x082029f6  cbnz r0, #0x8202a00
 *   0x082029f8  ldrb r3, [r4]
 *   0x082029fa  orr r3, r3, #1
 *   0x082029fe  strb r3, [r4]
 *   0x08202a00  movs r3, #1
 *   0x08202a02  ldr r0, [r7, #8]
 *   0x08202a04  strb.w r3, [sp, #0x10]
 *   0x08202a08  add r1, sp, #0x10
 *   0x08202a0a  bl #0x82754a0
 *   0x08202a0e  cbnz r0, #0x8202a18
 *   0x08202a10  ldrb r3, [r4]
 *   0x08202a12  orr r3, r3, #2
 *   0x08202a16  strb r3, [r4]
 *   0x08202a18  movs r2, #0
 *   0x08202a1a  mov r1, r2
 *   0x08202a1c  mvn r0, #0x100
 *   0x08202a20  bl #0x81ff2dc
 *   0x08202a24  cmp r0, #3
 *   0x08202a26  bne #0x8202ae4
 *   0x08202a28  ldr r1, [pc, #0x20c]
 *   0x08202a2a  ldr r0, [pc, #0x1f8]
 *   0x08202a2c  movs r2, #0
 *   0x08202a2e  bl #0x8309260
 *   0x08202a32  bl #0x8248e14
 *   0x08202a36  mov r1, r0
 *   0x08202a38  cmp r0, #0
 *   0x08202a3a  bne #0x8202ad8
 *   0x08202a3c  movs r0, #1
 *   0x08202a3e  bl #0x81feca4
 *   0x08202a42  ldr r3, [r0, #0x20]
 *   0x08202a44  lsls r3, r3, #0x17
 *   0x08202a46  bpl #0x8202a60
 *   0x08202a48  ldr r1, [pc, #0x1f0]
 *   0x08202a4a  ldr r0, [pc, #0x1d8]
 *   0x08202a4c  movs r2, #0
 *   0x08202a4e  bl #0x8309260
 *   0x08202a52  movs r0, #2
 *   0x08202a54  bl #0x821f59c
 *   0x08202a58  mov r1, r0
 *   0x08202a5a  movs r0, #1
 *   0x08202a5c  bl #0x81fed7c
 *   0x08202a60  ldr r2, [r0, #0x20]
 *   0x08202a62  ldr r3, [r0, #0x2c]
 *   0x08202a64  ldr r7, [pc, #0x1d8]
 *   0x08202a66  orrs r3, r2
 *   0x08202a68  ldr r2, [r0, #0x18]
 *   0x08202a6a  orrs r3, r2
 *   0x08202a6c  add.w r1, r0, #0xc
 *   0x08202a70  str r3, [r7, #0x10]
 *   0x08202a72  movs r2, #6
 *   0x08202a74  add.w r0, r7, #8
 *   0x08202a78  str r1, [sp, #0xc]
 *   0x08202a7a  bl #0x820c1e6
 *   0x08202a7e  ldr r1, [sp, #0xc]
 *   0x08202a80  movs r2, #6
 *   0x08202a82  add r0, sp, #0x1c
 *   0x08202a84  bl #0x820c1e6
 *   0x08202a88  mov.w r3, #-1
 *   0x08202a8c  str r3, [sp, #0x24]
 *   0x08202a8e  ldrb r3, [r4]
 *   0x08202a90  ldr r0, [pc, #0x190]
 *   0x08202a92  ldr r1, [pc, #0x1b0]
 *   0x08202a94  orr r3, r3, #0x10
 *   0x08202a98  movs r2, #1
 *   0x08202a9a  strb r3, [r4]
 *   0x08202a9c  bl #0x8309260
 *   0x08202aa0  add r0, sp, #0x1c
 *   0x08202aa2  bl #0x81ff3cc
 *   0x08202aa6  ldrb r3, [r4]
 *   0x08202aa8  cbnz r3, #0x8202ab8
 *   0x08202aaa  bl #0x81fa5c8
 *   0x08202aae  cmp r0, #1
 *   0x08202ab0  bne #0x8202ab8
 *   0x08202ab2  movs r0, #2
 *   0x08202ab4  bl #0x81fa67c
 *   0x08202ab8  ldrb r3, [r4]
 *   0x08202aba  ldr r1, [pc, #0x18c]
 *   0x08202abc  ldr r0, [pc, #0x164]
 *   0x08202abe  movs r2, #1
 *   0x08202ac0  bl #0x8309260
 *   0x08202ac4  ldr r0, [pc, #0x184]
 *   0x08202ac6  movs r2, #8
 *   0x08202ac8  add r1, sp, #0x1c
 *   0x08202aca  strd r6, r5, [sp, #0x1c]
 *   0x08202ace  bl #0x81ff7fc
 *   0x08202ad2  add sp, #0x28
 *   0x08202ad4  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x08202ad8  movs r0, #1
 *   0x08202ada  bl #0x81fed7c
 *   0x08202ade  cmp r0, #0
 *   0x08202ae0  bne #0x8202a42
 *   0x08202ae2  b #0x8202a3c
 *   0x08202ae4  ldr r2, [pc, #0x168]
 *   0x08202ae6  ldr r0, [r2]
 *   0x08202ae8  ldr r1, [r2, #4]
 *   0x08202aea  add r3, sp, #0x1c
 *   0x08202aec  stm r3!, {r0, r1}
 *   0x08202aee  ldr r0, [r2, #8]
 *   0x08202af0  str r0, [r3]
 *   0x08202af2  movs r2, #2
 *   0x08202af4  add r1, sp, #0x1c
 *   0x08202af6  mvn r0, #0x100
 *   0x08202afa  bl #0x81ff740
 *   0x08202afe  mov r8, r0
 *   0x08202b00  cmp r0, #0
 *   0x08202b02  beq #0x8202aa6
 *   0x08202b04  ldrb r3, [r4]
 *   0x08202b06  ldr r7, [pc, #0x138]
 *   0x08202b08  ldr r1, [pc, #0x148]
 *   0x08202b0a  ldr r0, [pc, #0x118]
 *   0x08202b0c  orr r3, r3, #8
 *   0x08202b10  movs r2, #1
 *   0x08202b12  strb r3, [r4]
 *   0x08202b14  bl #0x8309260
 *   0x08202b18  movs r2, #6
 *   0x08202b1a  add r1, sp, #0x1c
 *   0x08202b1c  add.w r0, r7, #8
 *   0x08202b20  bl #0x820c1e6
 *   0x08202b24  add.w r1, r7, #8
 *   0x08202b28  movs r0, #1
 *   0x08202b2a  bl #0x81fed7c
 *   0x08202b2e  ldr r2, [r0, #0x20]
 *   0x08202b30  ldr r3, [r0, #0x2c]
 *   0x08202b32  orrs r3, r2
 *   0x08202b34  ldr r2, [r0, #0x18]
 *   0x08202b36  orrs r3, r2
 *   0x08202b38  str r3, [r7, #0x10]
 *   0x08202b3a  add.w r0, r7, #8
 *   0x08202b3e  bl #0x81ff6d4
 *   0x08202b42  cmp.w r8, #1
 *   0x08202b46  bls #0x8202aa6
 *   0x08202b48  movs r2, #6
 *   0x08202b4a  add.w r1, sp, #0x22
 *   0x08202b4e  add.w r0, r7, #0x14
 *   0x08202b52  bl #0x820c1e6
 *   0x08202b56  add.w r1, r7, #0x14
 *   0x08202b5a  movs r0, #1
 *   0x08202b5c  bl #0x81fed7c
 *   0x08202b60  ldr r2, [r0, #0x20]
 *   0x08202b62  ldr r3, [r0, #0x2c]
 *   0x08202b64  orrs r3, r2
 *   0x08202b66  ldr r2, [r0, #0x18]
 *   0x08202b68  orrs r3, r2
 *   0x08202b6a  str r3, [r7, #0x1c]
 *   0x08202b6c  add.w r0, r7, #0x14
 *   0x08202b70  bl #0x81ff6d4
 *   0x08202b74  b #0x8202aa6
 *   0x08202b76  cmp r6, #2
 *   0x08202b78  bne #0x8202ac4
 *   0x08202b7a  cmp r0, #0
 *   0x08202b7c  beq #0x8202ac4
 *   0x08202b7e  cbnz r5, #0x8202bdc
 *   0x08202b80  bl #0x8221b9c
 *   0x08202b84  movs r1, #0xff
 *   0x08202b86  mov r0, r5
 *   0x08202b88  bl #0x81ff084
 *   0x08202b8c  bl #0x8221b84
 *   0x08202b90  cmp r0, #0x40
 *   0x08202b92  bne #0x8202bbe
 *   0x08202b94  movs r3, #0
 *   0x08202b96  add r1, sp, #0x10
 *   0x08202b98  ldr r0, [r7, #8]
 *   0x08202b9a  strb.w r3, [sp, #0x10]
 *   0x08202b9e  bl #0x82754a0
 *   0x08202ba2  add r1, sp, #0x10
 *   0x08202ba4  ldr r0, [r7, #8]
 *   0x08202ba6  bl #0x82754a0
 *   0x08202baa  ldr r1, [pc, #0xac]
 *   0x08202bac  mov r3, r0
 *   0x08202bae  movs r2, #1
 *   0x08202bb0  ldr r0, [pc, #0x70]
 *   0x08202bb2  bl #0x8309260
 *   0x08202bb6  movs r1, #0xff
 *   0x08202bb8  mov r0, r1
 *   0x08202bba  bl #0x81ff084
 *   0x08202bbe  ldr r3, [pc, #0x74]
 *   0x08202bc0  ldr r2, [r3]
 *   0x08202bc2  movs r1, #0
 *   0x08202bc4  strb r1, [r2, #2]
 *   0x08202bc6  ldr r2, [r3]
 *   0x08202bc8  ldr r2, [r2, #0xc]
 *   0x08202bca  cmp r2, #0
 *   0x08202bcc  beq.w #0x8202ac4
 *   0x08202bd0  ldr r0, [r3]
 *   0x08202bd2  ldrb r1, [r0, #2]
 *   0x08202bd4  adds r1, #1
 *   0x08202bd6  strb r1, [r0, #2]
 *   0x08202bd8  ldr r2, [r2, #4]
 *   0x08202bda  b #0x8202bca
 *   0x08202bdc  ldr r4, [pc, #0x60]
 *   0x08202bde  ldr r1, [pc, #0x7c]
 *   0x08202be0  ldr r0, [pc, #0x40]
 *   0x08202be2  movs r2, #0
 *   0x08202be4  bl #0x8309260
 *   0x08202be8  bl #0x81fe83c
 *   0x08202bec  ldr r3, [r4, #0x10]
 *   0x08202bee  cbz r3, #0x8202c02
 *   0x08202bf0  ldr r0, [pc, #0x30]
 *   0x08202bf2  ldr r1, [pc, #0x6c]
 *   0x08202bf4  movs r2, #0
 *   0x08202bf6  bl #0x8309260
 *   0x08202bfa  add.w r0, r4, #8
 *   0x08202bfe  bl #0x81ff8f0
 *   0x08202c02  ldr r3, [r4, #0x1c]
 *   0x08202c04  cbz r3, #0x8202c16
 *   0x08202c06  ldr r0, [pc, #0x1c]
 *   0x08202c08  ldr r1, [pc, #0x58]
 *   0x08202c0a  movs r2, #0
 *   0x08202c0c  bl #0x8309260
 *   0x08202c10  ldr r0, [pc, #0x54]
 *   0x08202c12  bl #0x81ff8f0
 *   0x08202c16  movs r2, #0x20
 *   0x08202c18  movs r1, #0
 *   0x08202c1a  ldr r0, [pc, #0x24]
 *   0x08202c1c  bl #0x820c1fc
 *   0x08202c20  b #0x8202b8c
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa5c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa67c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fe83c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081feca4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fed7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff084(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff2dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff3cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff6d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff740(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff8f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f59c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08248e14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082753e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082754a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08202988(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08202988;
L08202988:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(volatile uint32_t *)((_frame + 960)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r3;
    r0 = 0x08338C50u;
    r6 = r2;
    r5 = r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r1;
    r1 = 0x06062261u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000014u;
    r0 = 0x00000100u;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08202ad2;
L082029b4:
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000014u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    if (!fZ) goto L08202b76;
L082029c4:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08202ac4;
L082029c8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r4 = 0x14232024u;
    if (r3 == 0) goto L082029e4;
L082029ce:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r0 = ext_082753e4(r0, r1, r2, r3);
    r3 = 0x03FFFFF9u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082029dc;
L082029da:
    if (r0 != 0) goto L082029e4;
L082029dc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 | 0x00000004u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
L082029e4:
    r3 = 0x14231F50u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L08202a00;
L082029ea:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    if (r3 == 0) goto L08202a00;
L082029ee:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    r0 = ext_081ff084(r0, r1, r2, r3);
    if (r0 != 0) goto L08202a00;
L082029f8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 | 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
L08202a00:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint8_t *)((_frame + 976)) = (uint8_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    r0 = ext_082754a0(r0, r1, r2, r3);
    if (r0 != 0) goto L08202a18;
L08202a10:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 | 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
L08202a18:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    r0 = ~0x00000100u;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08202ae4;
L08202a28:
    r1 = 0x060622C1u;
    r0 = 0x08338C50u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_08248e14(r0, r1, r2, r3);
    r1 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08202ad8;
L08202a3c:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081feca4(r0, r1, r2, r3);
L08202a42:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 32));
    r3 = sh_lsl(r3, 0x00000017u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08202a60;
L08202a48:
    r1 = 0x06062310u;
    r0 = 0x08338C50u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0821f59c(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
L08202a60:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 32));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 44));
    r7 = 0x14232004u;
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0 + 0x0000000Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 16)) = (uint32_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7 + 0x00000008u;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r1;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 972));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000001Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0xFFFFFFFFu;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = 0x08338C50u;
    r1 = 0x06062373u;
    r3 = (r3 | 0x00000010u);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000001Cu;
    r0 = ext_081ff3cc(r0, r1, r2, r3);
L08202aa6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    if (r3 != 0) goto L08202ab8;
L08202aaa:
    r0 = ext_081fa5c8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08202ab8;
L08202ab2:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fa67c(r0, r1, r2, r3);
L08202ab8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x06062438u;
    r0 = 0x08338C50u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L08202ac4:
    r0 = 0xF8210004u;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000001Cu;
    *(volatile uint32_t *)((_frame + 988)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 988)) + 4) = r5;
    r0 = ext_081ff7fc(r0, r1, r2, r3);
L08202ad2:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08202ad8:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08202a42;
L08202ae2:
    goto L08202a3c;
L08202ae4:
    r2 = 0x0830A5FCu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r3 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000001Cu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4) = r1;
    r3 += 8;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000001Cu;
    r0 = ~0x00000100u;
    r0 = ext_081ff740(r0, r1, r2, r3);
    r8 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08202aa6;
L08202b04:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r7 = 0x14232004u;
    r1 = 0x060623D5u;
    r0 = 0x08338C50u;
    r3 = (r3 | 0x00000008u);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000001Cu;
    r0 = r7 + 0x00000008u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r1 = r7 + 0x00000008u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 32));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 44));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 16)) = (uint32_t)r3;
    r0 = r7 + 0x00000008u;
    r0 = ext_081ff6d4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r8) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000001u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08202aa6;
L08202b48:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000022u;
    r0 = r7 + 0x00000014u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r1 = r7 + 0x00000014u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 32));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 44));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 28)) = (uint32_t)r3;
    r0 = r7 + 0x00000014u;
    r0 = ext_081ff6d4(r0, r1, r2, r3);
    goto L08202aa6;
L08202b76:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08202ac4;
L08202b7a:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08202ac4;
L08202b7e:
    if (r5 != 0) goto L08202bdc;
L08202b80:
    r0 = ext_08221b9c(r0, r1, r2, r3);
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_081ff084(r0, r1, r2, r3);
L08202b8c:
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08202bbe;
L08202b94:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint8_t *)((_frame + 976)) = (uint8_t)r3;
    r0 = ext_082754a0(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = ext_082754a0(r0, r1, r2, r3);
    r1 = 0x0606256Au;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    r0 = ext_081ff084(r0, r1, r2, r3);
L08202bbe:
    r3 = 0x14231F50u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2)) = (uint8_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 12));
L08202bca:
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08202ac4;
L08202bd0:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    goto L08202bca;
L08202bdc:
    r4 = 0x14232004u;
    r1 = 0x0606249Cu;
    r0 = 0x08338C50u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081fe83c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    if (r3 == 0) goto L08202c02;
L08202bf0:
    r0 = 0x08338C50u;
    r1 = 0x060624CEu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4 + 0x00000008u;
    r0 = ext_081ff8f0(r0, r1, r2, r3);
L08202c02:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    if (r3 == 0) goto L08202c16;
L08202c06:
    r0 = 0x08338C50u;
    r1 = 0x0606251Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x14232018u;
    r0 = ext_081ff8f0(r0, r1, r2, r3);
L08202c16:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x14232004u;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    goto L08202b8c;
    return r0;
}
