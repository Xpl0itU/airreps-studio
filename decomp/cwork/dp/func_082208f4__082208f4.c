/*
 * func_082208f4 — S865 CM4 image, flash 0x082208F4, 738 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082208f4  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082208f8  sub sp, #0x6c
 *   0x082208fa  mov r6, r3
 *   0x082208fc  ldrb r3, [r3]
 *   0x082208fe  str r3, [sp, #4]
 *   0x08220900  ldrb r3, [r1]
 *   0x08220902  str r3, [sp]
 *   0x08220904  mov r5, r0
 *   0x08220906  ldrh r3, [r1, #4]
 *   0x08220908  ldr r0, [pc, #0x2cc]
 *   0x0822090a  mov r4, r1
 *   0x0822090c  mov r7, r2
 *   0x0822090e  ldr r1, [pc, #0x2cc]
 *   0x08220910  movs r2, #3
 *   0x08220912  bl #0x8309260
 *   0x08220916  ldrb r3, [r5]
 *   0x08220918  str r3, [sp, #0x10]
 *   0x0822091a  ldrb r3, [r5, #1]
 *   0x0822091c  str r3, [sp, #0xc]
 *   0x0822091e  ldrb r3, [r5, #2]
 *   0x08220920  str r3, [sp, #8]
 *   0x08220922  ldrb r3, [r5, #3]
 *   0x08220924  str r3, [sp, #4]
 *   0x08220926  ldrb r3, [r5, #4]
 *   0x08220928  str r3, [sp]
 *   0x0822092a  ldrb r3, [r5, #5]
 *   0x0822092c  ldr r1, [pc, #0x2b0]
 *   0x0822092e  ldr r0, [pc, #0x2a8]
 *   0x08220930  movs r2, #6
 *   0x08220932  bl #0x8309260
 *   0x08220936  bl #0x821ec18
 *   0x0822093a  ldrb r3, [r6]
 *   0x0822093c  str r3, [sp, #0x44]
 *   0x0822093e  mov r0, r5
 *   0x08220940  bl #0x8220054
 *   0x08220944  mov r6, r0
 *   0x08220946  cbnz r0, #0x8220954
 *   0x08220948  bl #0x821ec48
 *   0x0822094c  movs r0, #3
 *   0x0822094e  add sp, #0x6c
 *   0x08220950  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08220954  movw r0, #0x404
 *   0x08220958  bl #0x8309830
 *   0x0822095c  mov r5, r0
 *   0x0822095e  cbnz r0, #0x8220972
 *   0x08220960  mov r2, r0
 *   0x08220962  ldr r1, [pc, #0x280]
 *   0x08220964  ldr r0, [pc, #0x270]
 *   0x08220966  bl #0x8309260
 *   0x0822096a  bl #0x821ec48
 *   0x0822096e  movs r0, #1
 *   0x08220970  b #0x822094e
 *   0x08220972  movw r2, #0x404
 *   0x08220976  movs r1, #0
 *   0x08220978  bl #0x82665c0
 *   0x0822097c  mov r0, r6
 *   0x0822097e  mov.w r2, #0x3e8
 *   0x08220982  mov r1, r5
 *   0x08220984  bl #0x82207cc
 *   0x08220988  mov r6, r0
 *   0x0822098a  cbz r0, #0x822099e
 *   0x0822098c  ldr r1, [pc, #0x258]
 *   0x0822098e  ldr r0, [pc, #0x248]
 *   0x08220990  movs r2, #0
 *   0x08220992  bl #0x8309260
 *   0x08220996  mov r0, r5
 *   0x08220998  bl #0x8309e90
 *   0x0822099c  b #0x8220948
 *   0x0822099e  ldrh r2, [r5, #6]
 *   0x082209a0  ldrb r3, [r5, #8]
 *   0x082209a2  ldr r1, [pc, #0x248]
 *   0x082209a4  str r2, [sp]
 *   0x082209a6  ldr r0, [pc, #0x230]
 *   0x082209a8  movs r2, #2
 *   0x082209aa  bl #0x8309260
 *   0x082209ae  ldrb r2, [r5, #8]
 *   0x082209b0  ldr r3, [sp, #0x44]
 *   0x082209b2  cmp r2, r3
 *   0x082209b4  bhs #0x82209cc
 *   0x082209b6  ldr r1, [pc, #0x238]
 *   0x082209b8  mov r2, r6
 *   0x082209ba  ldr r0, [pc, #0x21c]
 *   0x082209bc  bl #0x8309260
 *   0x082209c0  bl #0x821ec48
 *   0x082209c4  mov r0, r5
 *   0x082209c6  bl #0x8309e90
 *   0x082209ca  b #0x822096e
 *   0x082209cc  cbnz r2, #0x82209d2
 *   0x082209ce  ldr r1, [pc, #0x224]
 *   0x082209d0  b #0x82209ba
 *   0x082209d2  ldr.w sl, [pc, #0x204]
 *   0x082209d6  add.w sb, r5, #0x14
 *   0x082209da  mov r8, r6
 *   0x082209dc  ldrb r3, [r5, #8]
 *   0x082209de  ldr r2, [sp, #0x44]
 *   0x082209e0  cmp r3, r2
 *   0x082209e2  bls #0x8220ad8
 *   0x082209e4  ldr r3, [sp, #0x44]
 *   0x082209e6  ldr r1, [pc, #0x210]
 *   0x082209e8  movs r2, #1
 *   0x082209ea  mov r0, sl
 *   0x082209ec  bl #0x8309260
 *   0x082209f0  bl #0x821ec18
 *   0x082209f4  ldrb r3, [r4]
 *   0x082209f6  ldr r1, [pc, #0x204]
 *   0x082209f8  movs r2, #1
 *   0x082209fa  mov r0, sl
 *   0x082209fc  bl #0x8309260
 *   0x08220a00  ldrb.w fp, [r4]
 *   0x08220a04  cmp.w fp, #3
 *   0x08220a08  add.w r6, sb, #1
 *   0x08220a0c  bne #0x8220a8a
 *   0x08220a0e  movs r2, #0x10
 *   0x08220a10  adds r1, r4, #4
 *   0x08220a12  mov r0, r6
 *   0x08220a14  bl #0x83056a8
 *   0x08220a18  ldrb r3, [r4, #0x13]
 *   0x08220a1a  str r3, [sp, #0x38]
 *   0x08220a1c  ldrb r3, [r4, #0x12]
 *   0x08220a1e  str r3, [sp, #0x34]
 *   0x08220a20  ldrb r3, [r4, #0x11]
 *   0x08220a22  str r3, [sp, #0x30]
 *   0x08220a24  ldrb r3, [r4, #0x10]
 *   0x08220a26  str r3, [sp, #0x2c]
 *   0x08220a28  ldrb r3, [r4, #0xf]
 *   0x08220a2a  str r3, [sp, #0x28]
 *   0x08220a2c  ldrb r3, [r4, #0xe]
 *   0x08220a2e  str r3, [sp, #0x24]
 *   0x08220a30  ldrb r3, [r4, #0xd]
 *   0x08220a32  str r3, [sp, #0x20]
 *   0x08220a34  ldrb r3, [r4, #0xc]
 *   0x08220a36  str r3, [sp, #0x1c]
 *   0x08220a38  ldrb r3, [r4, #0xb]
 *   0x08220a3a  str r3, [sp, #0x18]
 *   0x08220a3c  ldrb r3, [r4, #0xa]
 *   0x08220a3e  str r3, [sp, #0x14]
 *   0x08220a40  ldrb r3, [r4, #9]
 *   0x08220a42  str r3, [sp, #0x10]
 *   0x08220a44  ldrb r3, [r4, #8]
 *   0x08220a46  str r3, [sp, #0xc]
 *   0x08220a48  ldrb r3, [r4, #7]
 *   0x08220a4a  str r3, [sp, #8]
 *   0x08220a4c  ldrb r3, [r4, #6]
 *   0x08220a4e  str r3, [sp, #4]
 *   0x08220a50  ldrb r3, [r4, #5]
 *   0x08220a52  str r3, [sp]
 *   0x08220a54  clz r6, r0
 *   0x08220a58  ldrb r3, [r4, #4]
 *   0x08220a5a  ldr r1, [pc, #0x1a4]
 *   0x08220a5c  movs r2, #0x10
 *   0x08220a5e  mov r0, sl
 *   0x08220a60  lsrs r6, r6, #5
 *   0x08220a62  bl #0x8309260
 *   0x08220a66  bl #0x821ec48
 *   0x08220a6a  cbz r6, #0x8220ab8
 *   0x08220a6c  cmp.w r8, #0
 *   0x08220a70  beq #0x8220afe
 *   0x08220a72  bl #0x821ec48
 *   0x08220a76  ldr r1, [pc, #0x18c]
 *   0x08220a78  ldr r0, [pc, #0x15c]
 *   0x08220a7a  movs r2, #0
 *   0x08220a7c  bl #0x8309260
 *   0x08220a80  mov r0, r5
 *   0x08220a82  bl #0x8309e90
 *   0x08220a86  movs r0, #2
 *   0x08220a88  b #0x822094e
 *   0x08220a8a  cmp.w fp, #2
 *   0x08220a8e  bne #0x8220aae
 *   0x08220a90  movs r2, #4
 *   0x08220a92  adds r1, r4, r2
 *   0x08220a94  mov r0, r6
 *   0x08220a96  bl #0x83056a8
 *   0x08220a9a  ldr r3, [r4, #4]
 *   0x08220a9c  ldr r1, [pc, #0x168]
 *   0x08220a9e  clz r6, r0
 *   0x08220aa2  lsrs r6, r6, #5
 *   0x08220aa4  movs r2, #1
 *   0x08220aa6  mov r0, sl
 *   0x08220aa8  bl #0x8309260
 *   0x08220aac  b #0x8220a66
 *   0x08220aae  cmp.w fp, #1
 *   0x08220ab2  beq #0x8220ae6
 *   0x08220ab4  bl #0x821ec48
 *   0x08220ab8  ldr r3, [sp, #0x44]
 *   0x08220aba  ldrb r2, [r5, #8]
 *   0x08220abc  adds r3, #1
 *   0x08220abe  cmp r3, r2
 *   0x08220ac0  bne.w #0x8220bc6
 *   0x08220ac4  bl #0x821ec48
 *   0x08220ac8  cmp.w r8, #0
 *   0x08220acc  beq #0x8220bae
 *   0x08220ace  ldr r1, [pc, #0x13c]
 *   0x08220ad0  ldr r0, [pc, #0x104]
 *   0x08220ad2  movs r2, #0
 *   0x08220ad4  bl #0x8309260
 *   0x08220ad8  mov r0, r5
 *   0x08220ada  bl #0x8309e90
 *   0x08220ade  bl #0x821ec48
 *   0x08220ae2  movs r0, #0
 *   0x08220ae4  b #0x822094e
 *   0x08220ae6  movs r2, #2
 *   0x08220ae8  adds r1, r4, #4
 *   0x08220aea  mov r0, r6
 *   0x08220aec  bl #0x83056a8
 *   0x08220af0  clz r6, r0
 *   0x08220af4  ldrh r3, [r4, #4]
 *   0x08220af6  ldr r1, [pc, #0x118]
 *   0x08220af8  lsrs r6, r6, #5
 *   0x08220afa  mov r2, fp
 *   0x08220afc  b #0x8220aa6
 *   0x08220afe  mov r1, r4
 *   0x08220b00  mov r0, sb
 *   0x08220b02  bl #0x8220334
 *   0x08220b06  ldrb r2, [r0, #4]
 *   0x08220b08  ldrb r3, [r0, #5]
 *   0x08220b0a  ldr r1, [pc, #0x108]
 *   0x08220b0c  str r2, [sp]
 *   0x08220b0e  mov r6, r0
 *   0x08220b10  movs r2, #2
 *   0x08220b12  mov r0, sl
 *   0x08220b14  bl #0x8309260
 *   0x08220b18  ldrb r2, [r6, #5]
 *   0x08220b1a  ldrb r3, [r7, #0x1b]
 *   0x08220b1c  cmp r2, r3
 *   0x08220b1e  blo.w #0x82209c0
 *   0x08220b22  mov r1, r4
 *   0x08220b24  mov r0, r7
 *   0x08220b26  bl #0x8220260
 *   0x08220b2a  ldrh r3, [r6]
 *   0x08220b2c  strh r3, [r7, #0x14]
 *   0x08220b2e  ldrh r3, [r6, #2]
 *   0x08220b30  strh r3, [r7, #0x16]
 *   0x08220b32  ldrb r3, [r6, #4]
 *   0x08220b34  strb r3, [r7, #0x19]
 *   0x08220b36  ldrb r1, [r6, #5]
 *   0x08220b38  ldr r2, [r7, #0x20]
 *   0x08220b3a  strb r1, [r7, #0x1b]
 *   0x08220b3c  add.w r0, r6, #0xe
 *   0x08220b40  bl #0x8220424
 *   0x08220b44  ldrb r2, [r7, #0x19]
 *   0x08220b46  ldr r3, [r7, #0x1c]
 *   0x08220b48  mov fp, r0
 *   0x08220b4a  cbz r2, #0x8220b4e
 *   0x08220b4c  cbz r3, #0x8220b6c
 *   0x08220b4e  mov r8, r3
 *   0x08220b50  movs r3, #0
 *   0x08220b52  ldrb r2, [r7, #0x19]
 *   0x08220b54  cmp r2, r3
 *   0x08220b56  bhi #0x8220b72
 *   0x08220b58  ldrh.w r3, [r6, #7]
 *   0x08220b5c  mov.w r8, #1
 *   0x08220b60  add sb, r3
 *   0x08220b62  ldr r3, [sp, #0x44]
 *   0x08220b64  adds r3, #1
 *   0x08220b66  uxtb r3, r3
 *   0x08220b68  str r3, [sp, #0x44]
 *   0x08220b6a  b #0x82209dc
 *   0x08220b6c  ldr r1, [pc, #0xa8]
 *   0x08220b6e  mov r2, r8
 *   0x08220b70  b #0x82209ba
 *   0x08220b72  ldr.w r2, [r8, #0x1c]
 *   0x08220b76  str r3, [sp, #0x4c]
 *   0x08220b78  add r1, sp, #0x54
 *   0x08220b7a  mov r0, fp
 *   0x08220b7c  str r2, [sp, #0x48]
 *   0x08220b7e  bl #0x8220334
 *   0x08220b82  mov fp, r0
 *   0x08220b84  add r1, sp, #0x54
 *   0x08220b86  mov r0, r8
 *   0x08220b88  bl #0x82200bc
 *   0x08220b8c  ldrb.w r1, [fp, #1]
 *   0x08220b90  strb.w r1, [r8, #0x18]
 *   0x08220b94  mov r0, fp
 *   0x08220b96  ldr r2, [sp, #0x48]
 *   0x08220b98  ldrb r1, [r0], #2
 *   0x08220b9c  strb.w r1, [r8, #0x1a]
 *   0x08220ba0  bl #0x8220424
 *   0x08220ba4  ldr r3, [sp, #0x4c]
 *   0x08220ba6  add.w r8, r8, #0x20
 *   0x08220baa  adds r3, #1
 *   0x08220bac  b #0x8220b52
 *   0x08220bae  ldr r1, [pc, #0x6c]
 *   0x08220bb0  ldr r0, [pc, #0x24]
 *   0x08220bb2  mov r2, r8
 *   0x08220bb4  bl #0x8309260
 *   0x08220bb8  bl #0x821ec48
 *   0x08220bbc  mov r0, r5
 *   0x08220bbe  bl #0x8309e90
 *   0x08220bc2  movs r0, #4
 *   0x08220bc4  b #0x822094e
 *   0x08220bc6  mov r0, sb
 *   0x08220bc8  add r1, sp, #0x54
 *   0x08220bca  bl #0x8220334
 *   0x08220bce  ldrh.w r3, [r0, #7]
 *   0x08220bd2  add sb, r3
 *   0x08220bd4  b #0x8220b62
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821ec18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ec48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08220054(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082200bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08220260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08220334(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08220424(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082207cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e90(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082208f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082208f4;
L082208f4:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 884)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r5 = r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r0 = 0x08338C88u;
    r4 = r1;
    r7 = r2;
    r1 = 0x0608400Cu;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    *(volatile uint32_t *)((_frame + 884)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r1 = 0x0608406Fu;
    r0 = 0x08338C88u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0821ec18(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r0 = r5;
    r0 = ext_08220054(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L08220954;
L08220948:
    r0 = ext_0821ec48(r0, r1, r2, r3);
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0822094e:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08220954:
    r0 = 0x0404u;
    r0 = ext_08309830(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L08220972;
L08220960:
    r2 = r0;
    r1 = 0x060840C6u;
    r0 = 0x08338C88u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0821ec48(r0, r1, r2, r3);
L0822096e:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0822094e;
L08220972:
    r2 = 0x0404u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = r6;
    r2 = 0x000003E8u;
    r1 = r5;
    r0 = ext_082207cc(r0, r1, r2, r3);
    r6 = r0;
    if (r0 == 0) goto L0822099e;
L0822098c:
    r1 = 0x0608410Fu;
    r0 = 0x08338C88u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08309e90(r0, r1, r2, r3);
    goto L08220948;
L0822099e:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r1 = 0x06084158u;
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r2;
    r0 = 0x08338C88u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r3 = *(volatile uint32_t *)((_frame + 948));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L082209cc;
L082209b6:
    r1 = 0x060841B4u;
    r2 = r6;
L082209ba:
    r0 = 0x08338C88u;
    r0 = ext_08309260(r0, r1, r2, r3);
L082209c0:
    r0 = ext_0821ec48(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08309e90(r0, r1, r2, r3);
    goto L0822096e;
L082209cc:
    if (r2 != 0) goto L082209d2;
L082209ce:
    r1 = 0x060841FCu;
    goto L082209ba;
L082209d2:
    r10 = 0x08338C88u;
    r9 = r5 + 0x00000014u;
    r8 = r6;
L082209dc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r2 = *(volatile uint32_t *)((_frame + 948));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08220ad8;
L082209e4:
    r3 = *(volatile uint32_t *)((_frame + 948));
    r1 = 0x0608424Eu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0821ec18(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x06084293u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10;
    r0 = ext_08309260(r0, r1, r2, r3);
    r11 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r11) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000003u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r9 + 0x00000001u;
    if (!fZ) goto L08220a8a;
L08220a0e:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r6;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 15));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint32_t *)((_frame + 884)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r6 = r0 ? (uint32_t)__builtin_clz(r0) : 32u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = 0x060842DBu;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10;
    r6 = sh_lsr(r6, 0x00000005u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_08309260(r0, r1, r2, r3);
L08220a66:
    r0 = ext_0821ec48(r0, r1, r2, r3);
    if (r6 == 0) goto L08220ab8;
L08220a6c:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08220afe;
L08220a72:
    r0 = ext_0821ec48(r0, r1, r2, r3);
    r1 = 0x060843D1u;
    r0 = 0x08338C88u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08309e90(r0, r1, r2, r3);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0822094e;
L08220a8a:
    { int64_t _d = (int64_t)(r11) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000002u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08220aae;
L08220a90:
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r6;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = 0x06084341u;
    r6 = r0 ? (uint32_t)__builtin_clz(r0) : 32u;
    r6 = sh_lsr(r6, 0x00000005u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08220aa6:
    r0 = r10;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08220a66;
L08220aae:
    { int64_t _d = (int64_t)(r11) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000001u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08220ae6;
L08220ab4:
    r0 = ext_0821ec48(r0, r1, r2, r3);
L08220ab8:
    r3 = *(volatile uint32_t *)((_frame + 948));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08220bc6;
L08220ac4:
    r0 = ext_0821ec48(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08220bae;
L08220ace:
    r1 = 0x060844E6u;
    r0 = 0x08338C88u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L08220ad8:
    r0 = r5;
    r0 = ext_08309e90(r0, r1, r2, r3);
    r0 = ext_0821ec48(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0822094e;
L08220ae6:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r6;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r6 = r0 ? (uint32_t)__builtin_clz(r0) : 32u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = 0x06084389u;
    r6 = sh_lsr(r6, 0x00000005u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r11;
    goto L08220aa6;
L08220afe:
    r1 = r4;
    r0 = r9;
    r0 = ext_08220334(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 5));
    r1 = 0x06084431u;
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r2;
    r6 = r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 27));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L082209c0;
L08220b22:
    r1 = r4;
    r0 = r7;
    r0 = ext_08220260(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 20)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 22)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 25)) = (uint8_t)r3;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 32));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 27)) = (uint8_t)r1;
    r0 = r6 + 0x0000000Eu;
    r0 = ext_08220424(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 25));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 28));
    r11 = r0;
    if (r2 == 0) goto L08220b4e;
L08220b4c:
    if (r3 == 0) goto L08220b6c;
L08220b4e:
    r8 = r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08220b52:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 25));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08220b72;
L08220b58:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 7));
    r8 = 0x00000001u;
    r9 = r9 + r3;
L08220b62:
    r3 = *(volatile uint32_t *)((_frame + 948));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    goto L082209dc;
L08220b6c:
    r1 = 0x06084492u;
    r2 = r8;
    goto L082209ba;
L08220b72:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 28));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000054u;
    r0 = r11;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r0 = ext_08220334(r0, r1, r2, r3);
    r11 = r0;
    r1 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000054u;
    r0 = r8;
    r0 = ext_082200bc(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 24)) = (uint8_t)r1;
    r0 = r11;
    r2 = *(volatile uint32_t *)((_frame + 952));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r0 += 2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 26)) = (uint8_t)r1;
    r0 = ext_08220424(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 956));
    r8 = r8 + 0x00000020u;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L08220b52;
L08220bae:
    r1 = 0x06084529u;
    r0 = 0x08338C88u;
    r2 = r8;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0821ec48(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08309e90(r0, r1, r2, r3);
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0822094e;
L08220bc6:
    r0 = r9;
    r1 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000054u;
    r0 = ext_08220334(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 7));
    r9 = r9 + r3;
    goto L08220b62;
    return r0;
}
