/*
 * boot_08005984 — boot region, flash 0x08005984, entry of shared-body
 * unit span [0x08005984, 0x08005CE8).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08005984  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08005988  ldr r7, [pc, #0x2d0]
 *   0x0800598a  sub sp, #0x134
 *   0x0800598c  add r2, sp, #0x28
 *   0x0800598e  addw r1, r7, #0x71c
 *   0x08005992  add.w r0, sp, #0x25
 *   0x08005996  bl #0x80048c0
 *   0x0800599a  mov r4, r0
 *   0x0800599c  cmp r0, #0
 *   0x0800599e  bne.w #0x8005aae
 *   0x080059a2  ldrb.w r3, [sp, #0x25]
 *   0x080059a6  cmp r3, #1
 *   0x080059a8  bne #0x80059b8
 *   0x080059aa  ldr r1, [pc, #0x2b4]
 *   0x080059ac  bl #0x80045e0
 *   0x080059b0  mov r0, r4
 *   0x080059b2  add sp, #0x134
 *   0x080059b4  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x080059b8  ldr.w r2, [r7, #0x71c]
 *   0x080059bc  ldr r1, [pc, #0x2a4]
 *   0x080059be  ldr.w fp, [pc, #0x2ac]
 *   0x080059c2  bl #0x80045e0
 *   0x080059c6  ldr r3, [sp, #0x28]
 *   0x080059c8  ldr.w r6, [r7, #0x71c]
 *   0x080059cc  str r4, [sp, #0x10]
 *   0x080059ce  sub.w r3, r3, #0x1000
 *   0x080059d2  add.w r6, r6, #0x100
 *   0x080059d6  str r3, [sp, #0x28]
 *   0x080059d8  str r4, [sp, #0x14]
 *   0x080059da  mov r8, r4
 *   0x080059dc  ldr r5, [sp, #0x28]
 *   0x080059de  cmp r5, #3
 *   0x080059e0  bhi.w #0x8005bd0
 *   0x080059e4  ldr r1, [pc, #0x280]
 *   0x080059e6  movs r0, #0
 *   0x080059e8  bl #0x80045e0
 *   0x080059ec  ldr r3, [pc, #0x27c]
 *   0x080059ee  ldr r1, [pc, #0x280]
 *   0x080059f0  ldrb.w r5, [r3, #0x52c]
 *   0x080059f4  ldr r3, [sp, #0x10]
 *   0x080059f6  str r3, [sp, #8]
 *   0x080059f8  ldr r3, [sp, #0x14]
 *   0x080059fa  mov r2, r8
 *   0x080059fc  strd r5, r3, [sp]
 *   0x08005a00  movs r0, #0
 *   0x08005a02  mov r3, r4
 *   0x08005a04  bl #0x80045e0
 *   0x08005a08  cmp.w r8, #0
 *   0x08005a0c  beq.w #0x8005c56
 *   0x08005a10  cbz r4, #0x8005a1a
 *   0x08005a12  cmp r5, #0
 *   0x08005a14  ldr r4, [sp, #0x14]
 *   0x08005a16  it eq
 *   0x08005a18  movs r4, #0
 *   0x08005a1a  and r4, r4, #1
 *   0x08005a1e  b #0x80059b0
 *   0x08005a20  cmp r5, #0xa
 *   0x08005a22  beq #0x8005a32
 *   0x08005a24  ldr r1, [pc, #0x24c]
 *   0x08005a26  movs r3, #0xa
 *   0x08005a28  mov r2, r5
 *   0x08005a2a  mov r0, r8
 *   0x08005a2c  bl #0x80045e0
 *   0x08005a30  b #0x8005aae
 *   0x08005a32  mov r2, r5
 *   0x08005a34  add r1, sp, #0x30
 *   0x08005a36  mov r0, sl
 *   0x08005a38  bl #0x80040a4
 *   0x08005a3c  cbz r0, #0x8005a42
 *   0x08005a3e  ldr r1, [pc, #0x238]
 *   0x08005a40  b #0x8005c4e
 *   0x08005a42  ldrb.w r3, [sp, #0x30]
 *   0x08005a46  ldr.w r2, [r7, #0x71c]
 *   0x08005a4a  strb.w r3, [r7, #0x720]
 *   0x08005a4e  ldr.w r3, [sp, #0x32]
 *   0x08005a52  add r2, r3
 *   0x08005a54  ldr.w r3, [sp, #0x36]
 *   0x08005a58  str.w r2, [r7, #0x724]
 *   0x08005a5c  mov r1, r3
 *   0x08005a5e  mov r0, r2
 *   0x08005a60  str.w r3, [r7, #0x728]
 *   0x08005a64  str r3, [sp, #0x1c]
 *   0x08005a66  str r2, [sp, #0x18]
 *   0x08005a68  bl #0x8004a3e
 *   0x08005a6c  ldrd r2, r3, [sp, #0x18]
 *   0x08005a70  cmp r0, #0
 *   0x08005a72  bne.w #0x8005bc6
 *   0x08005a76  ldr r1, [pc, #0x204]
 *   0x08005a78  b #0x8005a2c
 *   0x08005a7a  cmp r3, #0x12
 *   0x08005a7c  bne #0x8005ad4
 *   0x08005a7e  ldr r1, [pc, #0x200]
 *   0x08005a80  bl #0x80045e0
 *   0x08005a84  cbz r4, #0x8005a8a
 *   0x08005a86  ldr r1, [pc, #0x1fc]
 *   0x08005a88  b #0x8005c4e
 *   0x08005a8a  movs r2, #4
 *   0x08005a8c  add r1, sp, #0x30
 *   0x08005a8e  mov r0, sl
 *   0x08005a90  bl #0x80040a4
 *   0x08005a94  cbz r0, #0x8005a9c
 *   0x08005a96  ldr r1, [pc, #0x1f0]
 *   0x08005a98  mov r0, r4
 *   0x08005a9a  b #0x80059ac
 *   0x08005a9c  ldr r2, [sp, #0x30]
 *   0x08005a9e  str.w r2, [r7, #0x72c]
 *   0x08005aa2  cmp.w r2, #0x140
 *   0x08005aa6  blo #0x8005ab2
 *   0x08005aa8  ldr r1, [pc, #0x1e0]
 *   0x08005aaa  bl #0x80045e0
 *   0x08005aae  movs r4, #0
 *   0x08005ab0  b #0x80059b0
 *   0x08005ab2  movs r3, #0xc
 *   0x08005ab4  muls r2, r3, r2
 *   0x08005ab6  adds r3, r2, #4
 *   0x08005ab8  cmp r5, r3
 *   0x08005aba  beq #0x8005ac2
 *   0x08005abc  ldr r1, [pc, #0x1b4]
 *   0x08005abe  mov r2, r5
 *   0x08005ac0  b #0x8005a2c
 *   0x08005ac2  ldr r1, [pc, #0x1cc]
 *   0x08005ac4  add.w r0, r6, #8
 *   0x08005ac8  bl #0x80040a4
 *   0x08005acc  cmp r0, #0
 *   0x08005ace  beq #0x8005bcc
 *   0x08005ad0  ldr r1, [pc, #0x1c0]
 *   0x08005ad2  b #0x8005c4e
 *   0x08005ad4  cmp r3, #0x14
 *   0x08005ad6  bne #0x8005b28
 *   0x08005ad8  ldr r1, [pc, #0x1bc]
 *   0x08005ada  bl #0x80045e0
 *   0x08005ade  ldrb.w r3, [fp, #0x52c]
 *   0x08005ae2  cbz r3, #0x8005ae8
 *   0x08005ae4  ldr r1, [pc, #0x1b4]
 *   0x08005ae6  b #0x8005c4e
 *   0x08005ae8  movs r2, #4
 *   0x08005aea  add r1, sp, #0x2c
 *   0x08005aec  mov r0, sl
 *   0x08005aee  bl #0x80040a4
 *   0x08005af2  cbz r0, #0x8005af8
 *   0x08005af4  ldr r1, [pc, #0x1a8]
 *   0x08005af6  b #0x8005c4e
 *   0x08005af8  ldr.w r2, [r7, #0x72c]
 *   0x08005afc  ldr r3, [sp, #0x2c]
 *   0x08005afe  cmp r2, r3
 *   0x08005b00  beq #0x8005b06
 *   0x08005b02  ldr r1, [pc, #0x1a0]
 *   0x08005b04  b #0x8005a2c
 *   0x08005b06  lsls r2, r2, #5
 *   0x08005b08  adds r3, r2, #4
 *   0x08005b0a  cmp r5, r3
 *   0x08005b0c  bne #0x8005abc
 *   0x08005b0e  add.w r2, r6, #8
 *   0x08005b12  ldr r1, [pc, #0x194]
 *   0x08005b14  str.w r2, [fp, #0x530]
 *   0x08005b18  bl #0x80045e0
 *   0x08005b1c  movs r3, #1
 *   0x08005b1e  strb.w r3, [fp, #0x52c]
 *   0x08005b22  add.w r6, r5, sl
 *   0x08005b26  b #0x80059dc
 *   0x08005b28  cmp r3, #0x13
 *   0x08005b2a  bne #0x8005b7a
 *   0x08005b2c  ldr r1, [pc, #0x17c]
 *   0x08005b2e  bl #0x80045e0
 *   0x08005b32  ldr r3, [sp, #0x14]
 *   0x08005b34  cbz r3, #0x8005b3a
 *   0x08005b36  ldr r1, [pc, #0x178]
 *   0x08005b38  b #0x8005c4e
 *   0x08005b3a  cmp r5, #0x1c
 *   0x08005b3c  bls #0x8005b5a
 *   0x08005b3e  ldr r1, [pc, #0x174]
 *   0x08005b40  mov r2, r5
 *   0x08005b42  movs r0, #0
 *   0x08005b44  bl #0x80045e0
 *   0x08005b48  movs r6, #0x1b
 *   0x08005b4a  ldr r1, [pc, #0x16c]
 *   0x08005b4c  mov r2, r6
 *   0x08005b4e  mov r0, sl
 *   0x08005b50  bl #0x80040a4
 *   0x08005b54  cbz r0, #0x8005b5e
 *   0x08005b56  ldr r1, [pc, #0x164]
 *   0x08005b58  b #0x8005c4e
 *   0x08005b5a  mov r6, r5
 *   0x08005b5c  b #0x8005b4a
 *   0x08005b5e  add.w r2, fp, r6
 *   0x08005b62  mov r3, r6
 *   0x08005b64  strb.w r0, [r2, #0x533]
 *   0x08005b68  ldr r1, [pc, #0x154]
 *   0x08005b6a  ldr r2, [pc, #0x14c]
 *   0x08005b6c  str.w r6, [fp, #0x550]
 *   0x08005b70  bl #0x80045e0
 *   0x08005b74  movs r3, #1
 *   0x08005b76  str r3, [sp, #0x14]
 *   0x08005b78  b #0x8005b22
 *   0x08005b7a  cmp r3, #0xf0
 *   0x08005b7c  bne #0x8005bba
 *   0x08005b7e  movs r6, #0
 *   0x08005b80  ldr r1, [pc, #0x140]
 *   0x08005b82  str r6, [sp, #0x2c]
 *   0x08005b84  mov r2, r5
 *   0x08005b86  mov r0, r6
 *   0x08005b88  bl #0x80045e0
 *   0x08005b8c  mov r2, r5
 *   0x08005b8e  add r1, sp, #0x2c
 *   0x08005b90  mov r0, sl
 *   0x08005b92  bl #0x80040a4
 *   0x08005b96  cbz r0, #0x8005ba2
 *   0x08005b98  ldr r1, [pc, #0x12c]
 *   0x08005b9a  mov r0, r6
 *   0x08005b9c  bl #0x80045e0
 *   0x08005ba0  b #0x8005b22
 *   0x08005ba2  ldr r2, [sp, #0x2c]
 *   0x08005ba4  ldr r1, [pc, #0x124]
 *   0x08005ba6  bl #0x80045e0
 *   0x08005baa  ldr r3, [sp, #0x2c]
 *   0x08005bac  cmp r3, #1
 *   0x08005bae  bne #0x8005bb4
 *   0x08005bb0  bl #0x8005954
 *   0x08005bb4  movs r3, #1
 *   0x08005bb6  str r3, [sp, #0x10]
 *   0x08005bb8  b #0x8005b22
 *   0x08005bba  ldr r1, [pc, #0x114]
 *   0x08005bbc  mov r2, r3
 *   0x08005bbe  movs r0, #0
 *   0x08005bc0  bl #0x80045e0
 *   0x08005bc4  b #0x8005b22
 *   0x08005bc6  mov.w r8, #1
 *   0x08005bca  b #0x8005b22
 *   0x08005bcc  movs r4, #1
 *   0x08005bce  b #0x8005b22
 *   0x08005bd0  movs r2, #2
 *   0x08005bd2  add.w r1, sp, #0x26
 *   0x08005bd6  mov r0, r6
 *   0x08005bd8  bl #0x80040a4
 *   0x08005bdc  cbz r0, #0x8005bea
 *   0x08005bde  ldr r1, [pc, #0xf4]
 *   0x08005be0  mov r2, r6
 *   0x08005be2  movs r0, #0
 *   0x08005be4  bl #0x80045e0
 *   0x08005be8  b #0x80059ec
 *   0x08005bea  ldrh.w r1, [sp, #0x26]
 *   0x08005bee  str r0, [sp, #0x18]
 *   0x08005bf0  movw r2, #0xffff
 *   0x08005bf4  cmp r1, r2
 *   0x08005bf6  beq.w #0x80059ec
 *   0x08005bfa  add.w sl, r6, #2
 *   0x08005bfe  movs r2, #2
 *   0x08005c00  add r1, sp, #0x2c
 *   0x08005c02  mov r0, sl
 *   0x08005c04  bl #0x80040a4
 *   0x08005c08  cbz r0, #0x8005c10
 *   0x08005c0a  ldr r1, [pc, #0xcc]
 *   0x08005c0c  mov r2, sl
 *   0x08005c0e  b #0x8005be2
 *   0x08005c10  subs r2, r5, #4
 *   0x08005c12  ldrh.w r5, [sp, #0x2c]
 *   0x08005c16  ldrh.w r3, [sp, #0x26]
 *   0x08005c1a  cmp r2, r5
 *   0x08005c1c  bhs #0x8005c2c
 *   0x08005c1e  strd r5, r2, [sp]
 *   0x08005c22  ldr r1, [pc, #0xb8]
 *   0x08005c24  mov r2, sl
 *   0x08005c26  bl #0x80045e0
 *   0x08005c2a  b #0x80059ec
 *   0x08005c2c  ldr r2, [sp, #0x28]
 *   0x08005c2e  subs r2, #4
 *   0x08005c30  subs r2, r2, r5
 *   0x08005c32  cmp r3, #0x11
 *   0x08005c34  add.w sl, r6, #4
 *   0x08005c38  str r2, [sp, #0x28]
 *   0x08005c3a  bne.w #0x8005a7a
 *   0x08005c3e  ldr r1, [pc, #0xa0]
 *   0x08005c40  bl #0x80045e0
 *   0x08005c44  cmp.w r8, #0
 *   0x08005c48  beq.w #0x8005a20
 *   0x08005c4c  ldr r1, [pc, #0x94]
 *   0x08005c4e  movs r0, #0
 *   0x08005c50  bl #0x80045e0
 *   0x08005c54  b #0x8005aae
 *   0x08005c56  mov r4, r8
 *   0x08005c58  b #0x8005a1a
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080040a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080045e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080048c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004a3e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005954(uint32_t, uint32_t, uint32_t, uint32_t);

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
__attribute__((section(".text.func_08005984"), used))
uint32_t boot_08005984(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08005984;
L08005984:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = 0x04015000u;
    r2 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000028u;
    r1 = r7 + 0x0000071Cu;
    r0 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000025u;
    r0 = ext_080048c0(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08005aae;
L080059a2:
    r3 = *(volatile uint8_t *)((_frame + 717));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080059b8;
L080059aa:
    r1 = 0x040063A4u;
L080059ac:
    r0 = ext_080045e0(r0, r1, r2, r3);
L080059b0:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L080059b8:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1820));
    r1 = 0x040063C7u;
    r11 = 0x040160F8u;
    r0 = ext_080045e0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 720));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1820));
    *(volatile uint32_t *)((_frame + 696)) = (uint32_t)r4;
    r3 = r3 - 0x00001000u;
    r6 = r6 + 0x00000100u;
    *(volatile uint32_t *)((_frame + 720)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 700)) = (uint32_t)r4;
    r8 = r4;
L080059dc:
    r5 = *(volatile uint32_t *)((_frame + 720));
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08005bd0;
L080059e4:
    r1 = 0x0400672Au;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
L080059ec:
    r3 = 0x040160F8u;
    r1 = 0x040067FAu;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1324));
    r3 = *(volatile uint32_t *)((_frame + 696));
    *(volatile uint32_t *)((_frame + 688)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 700));
    r2 = r8;
    *(volatile uint32_t *)((_frame + 680)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 680)) + 4) = r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4;
    r0 = ext_080045e0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08005c56;
L08005a10:
    if (r4 == 0) goto L08005a1a;
L08005a12:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint32_t *)((_frame + 700));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = 0x00000000u;
    }
L08005a1a:
    r4 = (r4 & 0x00000001u);
    goto L080059b0;
L08005a20:
    { int64_t _d = (int64_t)(r5) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000000Au)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08005a32;
L08005a24:
    r1 = 0x04006433u;
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r5;
    r0 = r8;
L08005a2c:
    r0 = ext_080045e0(r0, r1, r2, r3);
    goto L08005aae;
L08005a32:
    r2 = r5;
    r1 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000030u;
    r0 = r10;
    r0 = ext_080040a4(r0, r1, r2, r3);
    if (r0 == 0) goto L08005a42;
L08005a3e:
    r1 = 0x04006457u;
    goto L08005c4e;
L08005a42:
    r3 = *(volatile uint8_t *)((_frame + 728));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1820));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1824)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 730));
    r2 = r2 + r3;
    r3 = *(volatile uint32_t *)((_frame + 734));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1828)) = (uint32_t)r2;
    r1 = r3;
    r0 = r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1832)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 708)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 704)) = (uint32_t)r2;
    r0 = ext_08004a3e(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 704));
    r3 = *(volatile uint32_t *)((uint8_t *)((_frame + 704)) + 4);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08005bc6;
L08005a76:
    r1 = 0x04006477u;
    goto L08005a2c;
L08005a7a:
    { int64_t _d = (int64_t)(r3) - (0x00000012u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000012u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08005ad4;
L08005a7e:
    r1 = 0x040064A1u;
    r0 = ext_080045e0(r0, r1, r2, r3);
    if (r4 == 0) goto L08005a8a;
L08005a86:
    r1 = 0x040064BAu;
    goto L08005c4e;
L08005a8a:
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000030u;
    r0 = r10;
    r0 = ext_080040a4(r0, r1, r2, r3);
    if (r0 == 0) goto L08005a9c;
L08005a96:
    r1 = 0x040064E3u;
    r0 = r4;
    goto L080059ac;
L08005a9c:
    r2 = *(volatile uint32_t *)((_frame + 728));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1836)) = (uint32_t)r2;
    { int64_t _d = (int64_t)(r2) - (0x00000140u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000140u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08005ab2;
L08005aa8:
    r1 = 0x04006503u;
    r0 = ext_080045e0(r0, r1, r2, r3);
L08005aae:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080059b0;
L08005ab2:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r2) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08005ac2;
L08005abc:
    r1 = 0x04006433u;
    r2 = r5;
    goto L08005a2c;
L08005ac2:
    r1 = 0x04015730u;
    r0 = r6 + 0x00000008u;
    r0 = ext_080040a4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08005bcc;
L08005ad0:
    r1 = 0x04006518u;
    goto L08005c4e;
L08005ad4:
    { int64_t _d = (int64_t)(r3) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000014u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08005b28;
L08005ad8:
    r1 = 0x04006533u;
    r0 = ext_080045e0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 1324));
    if (r3 == 0) goto L08005ae8;
L08005ae4:
    r1 = 0x04006546u;
    goto L08005c4e;
L08005ae8:
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 680) + 0x0000002Cu;
    r0 = r10;
    r0 = ext_080040a4(r0, r1, r2, r3);
    if (r0 == 0) goto L08005af8;
L08005af4:
    r1 = 0x04006572u;
    goto L08005c4e;
L08005af8:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1836));
    r3 = *(volatile uint32_t *)((_frame + 724));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08005b06;
L08005b02:
    r1 = 0x04006590u;
    goto L08005a2c;
L08005b06:
    r2 = sh_lsl(r2, 0x00000005u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r2) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08005abc;
L08005b0e:
    r2 = r6 + 0x00000008u;
    r1 = 0x040065B7u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 1328)) = (uint32_t)r2;
    r0 = ext_080045e0(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 1324)) = (uint8_t)r3;
L08005b22:
    r6 = r5 + r10;
    goto L080059dc;
L08005b28:
    { int64_t _d = (int64_t)(r3) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000013u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08005b7a;
L08005b2c:
    r1 = 0x040065D5u;
    r0 = ext_080045e0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 700));
    if (r3 == 0) goto L08005b3a;
L08005b36:
    r1 = 0x040065ECu;
    goto L08005c4e;
L08005b3a:
    { int64_t _d = (int64_t)(r5) - (0x0000001Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000001Cu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08005b5a;
L08005b3e:
    r1 = 0x0400661Cu;
    r2 = r5;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r6 = 0x0000001Bu;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08005b4a:
    r1 = 0x0401662Cu;
    r2 = r6;
    r0 = r10;
    r0 = ext_080040a4(r0, r1, r2, r3);
    if (r0 == 0) goto L08005b5e;
L08005b56:
    r1 = 0x0400664Cu;
    goto L08005c4e;
L08005b5a:
    r6 = r5;
    goto L08005b4a;
L08005b5e:
    r2 = r11 + r6;
    r3 = r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1331)) = (uint8_t)r0;
    r1 = 0x04006668u;
    r2 = 0x0401662Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 1360)) = (uint32_t)r6;
    r0 = ext_080045e0(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 700)) = (uint32_t)r3;
    goto L08005b22;
L08005b7a:
    { int64_t _d = (int64_t)(r3) - (0x000000F0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000F0u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08005bba;
L08005b7e:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0400668Cu;
    *(volatile uint32_t *)((_frame + 724)) = (uint32_t)r6;
    r2 = r5;
    r0 = r6;
    r0 = ext_080045e0(r0, r1, r2, r3);
    r2 = r5;
    r1 = (uint32_t)(uintptr_t)(_frame + 680) + 0x0000002Cu;
    r0 = r10;
    r0 = ext_080040a4(r0, r1, r2, r3);
    if (r0 == 0) goto L08005ba2;
L08005b98:
    r1 = 0x040066BFu;
    r0 = r6;
    r0 = ext_080045e0(r0, r1, r2, r3);
    goto L08005b22;
L08005ba2:
    r2 = *(volatile uint32_t *)((_frame + 724));
    r1 = 0x040066E5u;
    r0 = ext_080045e0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 724));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08005bb4;
L08005bb0:
    r0 = ext_08005954(r0, r1, r2, r3);
L08005bb4:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 696)) = (uint32_t)r3;
    goto L08005b22;
L08005bba:
    r1 = 0x04006708u;
    r2 = r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    goto L08005b22;
L08005bc6:
    r8 = 0x00000001u;
    goto L08005b22;
L08005bcc:
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08005b22;
L08005bd0:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000026u;
    r0 = r6;
    r0 = ext_080040a4(r0, r1, r2, r3);
    if (r0 == 0) goto L08005bea;
L08005bde:
    r1 = 0x0400674Fu;
    r2 = r6;
L08005be2:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    goto L080059ec;
L08005bea:
    r1 = *(volatile uint16_t *)((_frame + 718));
    *(volatile uint32_t *)((_frame + 704)) = (uint32_t)r0;
    r2 = 0xFFFFu;
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080059ec;
L08005bfa:
    r10 = r6 + 0x00000002u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 680) + 0x0000002Cu;
    r0 = r10;
    r0 = ext_080040a4(r0, r1, r2, r3);
    if (r0 == 0) goto L08005c10;
L08005c0a:
    r1 = 0x0400677Cu;
    r2 = r10;
    goto L08005be2;
L08005c10:
    { int64_t _d = (int64_t)(r5) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000004u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r5 = *(volatile uint16_t *)((_frame + 724));
    r3 = *(volatile uint16_t *)((_frame + 718));
    { int64_t _d = (int64_t)(r2) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r5)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08005c2c;
L08005c1e:
    *(volatile uint32_t *)((_frame + 680)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 680)) + 4) = r2;
    r1 = 0x040067ABu;
    r2 = r10;
    r0 = ext_080045e0(r0, r1, r2, r3);
    goto L080059ec;
L08005c2c:
    r2 = *(volatile uint32_t *)((_frame + 720));
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r5)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000011u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000011u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r6 + 0x00000004u;
    *(volatile uint32_t *)((_frame + 720)) = (uint32_t)r2;
    if (!fZ) goto L08005a7a;
L08005c3e:
    r1 = 0x040063ECu;
    r0 = ext_080045e0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08005a20;
L08005c4c:
    r1 = 0x04006405u;
L08005c4e:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    goto L08005aae;
L08005c56:
    r4 = r8;
    goto L08005a1a;
    return r0;
}
