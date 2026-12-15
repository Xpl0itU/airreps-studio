/*
 * func_0827590c — S865 CM4 image, flash 0x0827590C, 728 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0827590c  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x08275910  sub sp, #0x28
 *   0x08275912  movs r3, #0
 *   0x08275914  ldr r2, [pc, #0x2cc]
 *   0x08275916  str.w r3, [sp, #0x17]
 *   0x0827591a  ldrb r3, [r0, #0x19]
 *   0x0827591c  ldrh.w r1, [r2, r3, lsl #2]
 *   0x08275920  strh.w r1, [sp, #0x14]
 *   0x08275924  add.w r3, r2, r3, lsl #2
 *   0x08275928  mov r4, r0
 *   0x0827592a  ldrb r5, [r3, #2]
 *   0x0827592c  strb.w r5, [sp, #0x16]
 *   0x08275930  mov sb, r2
 *   0x08275932  cbnz r0, #0x8275942
 *   0x08275934  ldr r2, [pc, #0x2b0]
 *   0x08275936  movw r3, #0x4bb
 *   0x0827593a  add.w r1, r2, #0x51
 *   0x0827593e  bl #0x81fc7fc
 *   0x08275942  ldrb r0, [r4, #0x19]
 *   0x08275944  cbnz r0, #0x8275954
 *   0x08275946  ldr r2, [pc, #0x2a4]
 *   0x08275948  movw r3, #0x4bc
 *   0x0827594c  add.w r1, r2, #0x51
 *   0x08275950  bl #0x81fc7fc
 *   0x08275954  ldr.w r8, [pc, #0x2d8]
 *   0x08275958  ldr.w r6, [r8, #0x1bc]
 *   0x0827595c  str.w r4, [r8, #0x1b4]
 *   0x08275960  cmp r6, #0
 *   0x08275962  bne #0x8275a52
 *   0x08275964  adds r1, r5, #4
 *   0x08275966  mov r0, r6
 *   0x08275968  bl #0x8281af0
 *   0x0827596c  mov r5, r0
 *   0x0827596e  cmp r0, #0
 *   0x08275970  beq #0x8275a40
 *   0x08275972  str.w r0, [r8, #0x1bc]
 *   0x08275976  ldrb r3, [r4, #0x19]
 *   0x08275978  ldr r1, [pc, #0x274]
 *   0x0827597a  strd r0, r3, [sp]
 *   0x0827597e  movs r2, #3
 *   0x08275980  ldrh r3, [r4, #0x16]
 *   0x08275982  ldr r0, [pc, #0x270]
 *   0x08275984  bl #0x81fc2e4
 *   0x08275988  movs r2, #3
 *   0x0827598a  add r1, sp, #0x14
 *   0x0827598c  adds r0, r5, #1
 *   0x0827598e  bl #0x8283798
 *   0x08275992  ldrb r3, [r4, #0x19]
 *   0x08275994  add.w r3, sb, r3, lsl #2
 *   0x08275998  adds r7, r5, #4
 *   0x0827599a  ldrb r2, [r3, #2]
 *   0x0827599c  mov r1, r6
 *   0x0827599e  mov r0, r7
 *   0x082759a0  bl #0x828380c
 *   0x082759a4  ldrh.w r3, [sp, #0x14]
 *   0x082759a8  str r3, [sp]
 *   0x082759aa  ldrh r3, [r4, #0x16]
 *   0x082759ac  ldr r1, [pc, #0x248]
 *   0x082759ae  ldr r0, [pc, #0x244]
 *   0x082759b0  movs r2, #2
 *   0x082759b2  bl #0x81fc2e4
 *   0x082759b6  ldrh.w r1, [sp, #0x14]
 *   0x082759ba  movw r3, #0x429
 *   0x082759be  cmp r1, r3
 *   0x082759c0  beq.w #0x8275b90
 *   0x082759c4  bhi #0x8275a16
 *   0x082759c6  movw r3, #0x409
 *   0x082759ca  cmp r1, r3
 *   0x082759cc  beq.w #0x8275b50
 *   0x082759d0  bhi #0x82759f0
 *   0x082759d2  movw r3, #0x405
 *   0x082759d6  cmp r1, r3
 *   0x082759d8  beq #0x8275a66
 *   0x082759da  movw r3, #0x406
 *   0x082759de  cmp r1, r3
 *   0x082759e0  beq.w #0x8275b62
 *   0x082759e4  mov r2, r7
 *   0x082759e6  mov r0, r4
 *   0x082759e8  bl #0x82786f4
 *   0x082759ec  movs r0, #0
 *   0x082759ee  b #0x8275a4c
 *   0x082759f0  cmp.w r1, #0x428
 *   0x082759f4  bne #0x82759e4
 *   0x082759f6  mov r0, r4
 *   0x082759f8  bl #0x82757dc
 *   0x082759fc  cbz r0, #0x8275a0e
 *   0x082759fe  add.w r3, r4, #0x23
 *   0x08275a02  str r3, [sp, #0x1c]
 *   0x08275a04  strh.w r6, [sp, #0x20]
 *   0x08275a08  ldrb r3, [r0, #6]
 *   0x08275a0a  strb.w r3, [sp, #0x22]
 *   0x08275a0e  ldrh r3, [r4, #0x16]
 *   0x08275a10  strh r3, [r5, #4]
 *   0x08275a12  adds r4, r5, #6
 *   0x08275a14  b #0x8275bbe
 *   0x08275a16  movw r3, #0x803
 *   0x08275a1a  cmp r1, r3
 *   0x08275a1c  beq #0x8275aee
 *   0x08275a1e  movw r3, #0x811
 *   0x08275a22  cmp r1, r3
 *   0x08275a24  beq.w #0x8275b36
 *   0x08275a28  movw r3, #0x42a
 *   0x08275a2c  cmp r1, r3
 *   0x08275a2e  bne #0x82759e4
 *   0x08275a30  movs r2, #6
 *   0x08275a32  add.w r1, r4, #0x23
 *   0x08275a36  mov r0, r7
 *   0x08275a38  bl #0x8283798
 *   0x08275a3c  movs r3, #0xd
 *   0x08275a3e  b #0x8275b5e
 *   0x08275a40  mov r2, r0
 *   0x08275a42  ldr r1, [pc, #0x1b8]
 *   0x08275a44  ldr r0, [pc, #0x1ac]
 *   0x08275a46  bl #0x81fc310
 *   0x08275a4a  movs r0, #1
 *   0x08275a4c  add sp, #0x28
 *   0x08275a4e  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x08275a52  ldrb r3, [r4, #0x19]
 *   0x08275a54  ldr r1, [pc, #0x1a8]
 *   0x08275a56  ldr r0, [pc, #0x19c]
 *   0x08275a58  strd r6, r3, [sp]
 *   0x08275a5c  movs r2, #3
 *   0x08275a5e  ldrh r3, [r4, #0x16]
 *   0x08275a60  bl #0x81fc2e4
 *   0x08275a64  b #0x8275a4a
 *   0x08275a66  movs r2, #0xd
 *   0x08275a68  ldr r1, [pc, #0x198]
 *   0x08275a6a  mov r0, r7
 *   0x08275a6c  bl #0x8283798
 *   0x08275a70  ldrb.w r2, [r8, #0x1c2]
 *   0x08275a74  ldrb r3, [r5, #0x10]
 *   0x08275a76  orrs r3, r2
 *   0x08275a78  strb r3, [r5, #0x10]
 *   0x08275a7a  ldr.w sb, [r8, #0x170]
 *   0x08275a7e  mov sl, r6
 *   0x08275a80  add.w r8, r8, #0x14
 *   0x08275a84  cmp.w sb, #0
 *   0x08275a88  bne #0x8275aba
 *   0x08275a8a  cmp.w sl, #0
 *   0x08275a8e  beq #0x8275aa8
 *   0x08275a90  cmp r6, #1
 *   0x08275a92  bls #0x8275aa8
 *   0x08275a94  ldrb r3, [r5, #0x10]
 *   0x08275a96  orr r3, r3, #0x10
 *   0x08275a9a  strb r3, [r5, #0x10]
 *   0x08275a9c  ldrb.w r3, [r4, #0x6d]
 *   0x08275aa0  orr r3, r3, #0x20
 *   0x08275aa4  strb.w r3, [r4, #0x6d]
 *   0x08275aa8  movs r2, #6
 *   0x08275aaa  add.w r1, r4, #0x23
 *   0x08275aae  mov r0, r7
 *   0x08275ab0  bl #0x8283798
 *   0x08275ab4  bl #0x827512c
 *   0x08275ab8  b #0x82759ec
 *   0x08275aba  movs r2, #6
 *   0x08275abc  mov r1, r8
 *   0x08275abe  add.w r0, sb, #0x23
 *   0x08275ac2  bl #0x8283808
 *   0x08275ac6  cbnz r0, #0x8275ada
 *   0x08275ac8  ldrb.w r3, [sb, #0x18]
 *   0x08275acc  cmp r3, #0x61
 *   0x08275ace  it eq
 *   0x08275ad0  mov.w sl, #1
 *   0x08275ad4  ldr.w sb, [sb]
 *   0x08275ad8  b #0x8275a84
 *   0x08275ada  ldrh.w r3, [sb, #0x14]
 *   0x08275ade  cmp r3, #1
 *   0x08275ae0  bne #0x8275ad4
 *   0x08275ae2  ldrb.w r3, [sb, #0x6d]
 *   0x08275ae6  lsls r3, r3, #0x1a
 *   0x08275ae8  it pl
 *   0x08275aea  adds r6, #1
 *   0x08275aec  b #0x8275ad4
 *   0x08275aee  ldr r3, [pc, #0x118]
 *   0x08275af0  ldr r3, [r3]
 *   0x08275af2  cmp r3, r4
 *   0x08275af4  beq #0x8275b32
 *   0x08275af6  mov r0, r4
 *   0x08275af8  bl #0x82757dc
 *   0x08275afc  ldr r6, [pc, #0x10c]
 *   0x08275afe  ldr r3, [pc, #0x110]
 *   0x08275b00  cmp r0, #0
 *   0x08275b02  it eq
 *   0x08275b04  mov r6, r3
 *   0x08275b06  ldrh r3, [r6, #8]
 *   0x08275b08  str r3, [sp, #0xc]
 *   0x08275b0a  ldrh r3, [r6, #6]
 *   0x08275b0c  str r3, [sp, #8]
 *   0x08275b0e  ldrh r3, [r6, #2]
 *   0x08275b10  str r3, [sp, #4]
 *   0x08275b12  ldrh r3, [r6, #4]
 *   0x08275b14  str r3, [sp]
 *   0x08275b16  ldrh r3, [r4, #0x16]
 *   0x08275b18  ldr r1, [pc, #0xf8]
 *   0x08275b1a  ldr r0, [pc, #0xd8]
 *   0x08275b1c  movs r2, #5
 *   0x08275b1e  bl #0x81fc2e4
 *   0x08275b22  movs r2, #0xa
 *   0x08275b24  mov r1, r6
 *   0x08275b26  mov r0, r7
 *   0x08275b28  bl #0x8283798
 *   0x08275b2c  ldrh r3, [r4, #0x16]
 *   0x08275b2e  strh r3, [r5, #4]
 *   0x08275b30  b #0x8275ab4
 *   0x08275b32  ldr r6, [pc, #0xe4]
 *   0x08275b34  b #0x8275b06
 *   0x08275b36  ldr r3, [pc, #0xd0]
 *   0x08275b38  ldr r3, [r3]
 *   0x08275b3a  cmp r3, r4
 *   0x08275b3c  ite eq
 *   0x08275b3e  ldr r1, [pc, #0xdc]
 *   0x08275b40  ldr r1, [pc, #0xdc]
 *   0x08275b42  movs r2, #8
 *   0x08275b44  mov r0, r7
 *   0x08275b46  bl #0x8283798
 *   0x08275b4a  ldrh r3, [r4, #0x16]
 *   0x08275b4c  strh r3, [r5, #4]
 *   0x08275b4e  b #0x8275ab4
 *   0x08275b50  movs r2, #6
 *   0x08275b52  add.w r1, r4, #0x23
 *   0x08275b56  mov r0, r7
 *   0x08275b58  bl #0x8283798
 *   0x08275b5c  ldrb r3, [r4, #0x18]
 *   0x08275b5e  strb r3, [r5, #0xa]
 *   0x08275b60  b #0x8275ab4
 *   0x08275b62  ldrb r3, [r4, #0x19]
 *   0x08275b64  cmp r3, #4
 *   0x08275b66  bne #0x8275b72
 *   0x08275b68  ldrh r3, [r4, #0x16]
 *   0x08275b6a  strh r3, [r5, #4]
 *   0x08275b6c  ldrb r3, [r4, #0x1a]
 *   0x08275b6e  strb r3, [r5, #6]
 *   0x08275b70  b #0x8275ab4
 *   0x08275b72  mov r0, r4
 *   0x08275b74  bl #0x82757dc
 *   0x08275b78  mov r6, r0
 *   0x08275b7a  cbnz r0, #0x8275b8c
 *   0x08275b7c  ldr r2, [pc, #0xa4]
 *   0x08275b7e  movw r3, #0x506
 *   0x08275b82  add.w r1, r2, #0x51
 *   0x08275b86  movs r0, #0
 *   0x08275b88  bl #0x81fc7fc
 *   0x08275b8c  ldrh r3, [r6, #4]
 *   0x08275b8e  b #0x8275b6a
 *   0x08275b90  mov r0, r4
 *   0x08275b92  bl #0x82757dc
 *   0x08275b96  cbnz r0, #0x8275b9c
 *   0x08275b98  ldr r0, [pc, #0x8c]
 *   0x08275b9a  b #0x8275a4c
 *   0x08275b9c  add.w r1, r4, #0x23
 *   0x08275ba0  str r1, [sp, #0x1c]
 *   0x08275ba2  strh.w r6, [sp, #0x20]
 *   0x08275ba6  ldrb r3, [r0, #6]
 *   0x08275ba8  strb.w r3, [sp, #0x22]
 *   0x08275bac  ldrb r3, [r0, #8]
 *   0x08275bae  strb.w r3, [sp, #0x23]
 *   0x08275bb2  movs r2, #6
 *   0x08275bb4  mov r0, r7
 *   0x08275bb6  bl #0x8283798
 *   0x08275bba  add.w r4, r5, #0xa
 *   0x08275bbe  ldr r1, [pc, #0x6c]
 *   0x08275bc0  movs r2, #0x19
 *   0x08275bc2  mov r0, r4
 *   0x08275bc4  bl #0x8283798
 *   0x08275bc8  mov r2, r4
 *   0x08275bca  add r1, sp, #0x1c
 *   0x08275bcc  movs r0, #2
 *   0x08275bce  bl #0x828d0dc
 *   0x08275bd2  mov r2, r4
 *   0x08275bd4  add r1, sp, #0x1c
 *   0x08275bd6  movs r0, #2
 *   0x08275bd8  bl #0x828aed0
 *   0x08275bdc  ldrb r3, [r5, #3]
 *   0x08275bde  subs r3, #0xa
 *   0x08275be0  strb r3, [r5, #3]
 *   0x08275be2  b #0x8275ab4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827512c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082757dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082786f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281af0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828aed0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828d0dc(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0827590c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827590c;
L0827590c:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0832C6A4u;
    *(volatile uint32_t *)((_frame + 975)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 25));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + (r3 << 2)));
    *(volatile uint16_t *)((_frame + 972)) = (uint16_t)r1;
    r3 = r2 + sh_lsl(r3, 2u);
    r4 = r0;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    *(volatile uint8_t *)((_frame + 974)) = (uint8_t)r5;
    r9 = r2;
    if (r0 != 0) goto L08275942;
L08275934:
    r2 = 0x060D7842u;
    r3 = 0x04BBu;
    r1 = r2 + 0x00000051u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08275942:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    if (r0 != 0) goto L08275954;
L08275946:
    r2 = 0x060D78B6u;
    r3 = 0x04BCu;
    r1 = r2 + 0x00000051u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08275954:
    r8 = 0x14241518u;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 444));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 436)) = (uint32_t)r4;
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08275a52;
L08275964:
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r6;
    r0 = ext_08281af0(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08275a40;
L08275972:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 444)) = (uint32_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    r1 = 0x0604B9E1u;
    *(volatile uint32_t *)((_frame + 952)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r0 = 0x0830F803u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    r3 = r9 + sh_lsl(r3, 2u);
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r1 = r6;
    r0 = r7;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r1 = 0x0604B8E0u;
    r0 = 0x0830F803u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)((_frame + 972));
    r3 = 0x0429u;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08275b90;
L082759c4:
    if ((fC && !fZ)) goto L08275a16;
L082759c6:
    r3 = 0x0409u;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08275b50;
L082759d0:
    if ((fC && !fZ)) goto L082759f0;
L082759d2:
    r3 = 0x0405u;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08275a66;
L082759da:
    r3 = 0x0406u;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08275b62;
L082759e4:
    r2 = r7;
    r0 = r4;
    r0 = ext_082786f4(r0, r1, r2, r3);
L082759ec:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08275a4c;
L082759f0:
    { int64_t _d = (int64_t)(r1) - (0x00000428u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000428u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082759e4;
L082759f6:
    r0 = r4;
    r0 = ext_082757dc(r0, r1, r2, r3);
    if (r0 == 0) goto L08275a0e;
L082759fe:
    r3 = r4 + 0x00000023u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    *(volatile uint16_t *)((_frame + 984)) = (uint16_t)r6;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 6));
    *(volatile uint8_t *)((_frame + 986)) = (uint8_t)r3;
L08275a0e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint16_t)r3;
    { uint64_t _s = (uint64_t)(r5) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L08275bbe;
L08275a16:
    r3 = 0x0803u;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08275aee;
L08275a1e:
    r3 = 0x0811u;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08275b36;
L08275a28:
    r3 = 0x042Au;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082759e4;
L08275a30:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x00000023u;
    r0 = r7;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = 0x0000000Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08275b5e;
L08275a40:
    r2 = r0;
    r1 = 0x0604B9A4u;
    r0 = 0x0830F803u;
    r0 = ext_081fc310(r0, r1, r2, r3);
L08275a4a:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08275a4c:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L08275a52:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    r1 = 0x0604B936u;
    r0 = 0x0830F803u;
    *(volatile uint32_t *)((_frame + 952)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    goto L08275a4a;
L08275a66:
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0832C610u;
    r0 = r7;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 450));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint8_t)r3;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 368));
    r10 = r6;
    r8 = r8 + 0x00000014u;
L08275a84:
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08275aba;
L08275a8a:
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08275aa8;
L08275a90:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08275aa8;
L08275a94:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r3 = (r3 | 0x00000010u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 109));
    r3 = (r3 | 0x00000020u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 109)) = (uint8_t)r3;
L08275aa8:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x00000023u;
    r0 = r7;
    r0 = ext_08283798(r0, r1, r2, r3);
L08275ab4:
    r0 = ext_0827512c(r0, r1, r2, r3);
    goto L082759ec;
L08275aba:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = r9 + 0x00000023u;
    r0 = ext_08283808(r0, r1, r2, r3);
    if (r0 != 0) goto L08275ada;
L08275ac8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 24));
    { int64_t _d = (int64_t)(r3) - (0x00000061u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000061u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r10 = 0x00000001u;
    }
L08275ad4:
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    goto L08275a84;
L08275ada:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 20));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08275ad4;
L08275ae2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 109));
    r3 = sh_lsl(r3, 0x0000001Au);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fN) {
        r6 = r6 + 0x00000001u;
    }
    goto L08275ad4;
L08275aee:
    r3 = 0x1424143Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08275b32;
L08275af6:
    r0 = r4;
    r0 = ext_082757dc(r0, r1, r2, r3);
    r6 = 0x0832C640u;
    r3 = 0x142086B4u;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r6 = r3;
    }
L08275b06:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 6));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r1 = 0x0604B87Du;
    r0 = 0x0830F803u;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = r7;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint16_t)r3;
    goto L08275ab4;
L08275b32:
    r6 = 0x0832C636u;
    goto L08275b06;
L08275b36:
    r3 = 0x1424143Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x142086C6u;
    }
    if (!fZ) {
        r1 = 0x142086BEu;
    }
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint16_t)r3;
    goto L08275ab4;
L08275b50:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x00000023u;
    r0 = r7;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
L08275b5e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10)) = (uint8_t)r3;
    goto L08275ab4;
L08275b62:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08275b72;
L08275b68:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
L08275b6a:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 26));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6)) = (uint8_t)r3;
    goto L08275ab4;
L08275b72:
    r0 = r4;
    r0 = ext_082757dc(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L08275b8c;
L08275b7c:
    r2 = 0x060D793Du;
    r3 = 0x0506u;
    r1 = r2 + 0x00000051u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08275b8c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    goto L08275b6a;
L08275b90:
    r0 = r4;
    r0 = ext_082757dc(r0, r1, r2, r3);
    if (r0 != 0) goto L08275b9c;
L08275b98:
    r0 = 0x03FFFFF1u;
    goto L08275a4c;
L08275b9c:
    r1 = r4 + 0x00000023u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r1;
    *(volatile uint16_t *)((_frame + 984)) = (uint16_t)r6;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 6));
    *(volatile uint8_t *)((_frame + 986)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    *(volatile uint8_t *)((_frame + 987)) = (uint8_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_08283798(r0, r1, r2, r3);
    r4 = r5 + 0x0000000Au;
L08275bbe:
    r1 = 0x0832C61Du;
    r2 = 0x00000019u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = r4;
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828d0dc(r0, r1, r2, r3);
    r2 = r4;
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828aed0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    { int64_t _d = (int64_t)(r3) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3)) = (uint8_t)r3;
    goto L08275ab4;
    return r0;
}
