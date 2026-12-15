/*
 * func_081fab14 — S865 CM4 image, flash 0x081FAB14, 672 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081fab14  push {r4, r5, r6, r7, lr}
 *   0x081fab16  mov r7, r2
 *   0x081fab18  add.w r2, r0, #-0x50000000
 *   0x081fab1c  subs r2, #1
 *   0x081fab1e  cmp r2, #1
 *   0x081fab20  sub sp, #0x1c
 *   0x081fab22  mov r3, r0
 *   0x081fab24  mov r6, r1
 *   0x081fab26  add.w r4, r0, #-0x50000000
 *   0x081fab2a  bls #0x81fab34
 *   0x081fab2c  subs r2, r4, #6
 *   0x081fab2e  cmp r2, #3
 *   0x081fab30  bhi.w #0x81fadb0
 *   0x081fab34  ldr r5, [pc, #0x27c]
 *   0x081fab36  ldr r1, [pc, #0x280]
 *   0x081fab38  ldrb r2, [r5, #7]
 *   0x081fab3a  ldr r0, [pc, #0x280]
 *   0x081fab3c  strd r6, r2, [sp]
 *   0x081fab40  movs r2, #3
 *   0x081fab42  bl #0x8309260
 *   0x081fab46  ldr r3, [r5, #0xc]
 *   0x081fab48  lsls r2, r3, #0x1d
 *   0x081fab4a  bpl #0x81fab64
 *   0x081fab4c  ldr r0, [pc, #0x26c]
 *   0x081fab4e  ldr r1, [pc, #0x270]
 *   0x081fab50  movs r2, #1
 *   0x081fab52  bl #0x8309260
 *   0x081fab56  ldr r3, [r5, #0xc]
 *   0x081fab58  movs r0, #0
 *   0x081fab5a  bic r3, r3, #4
 *   0x081fab5e  str r3, [r5, #0xc]
 *   0x081fab60  bl #0x81fa448
 *   0x081fab64  subs r4, #1
 *   0x081fab66  cmp r4, #8
 *   0x081fab68  bhi #0x81fab86
 *   0x081fab6a  tbh [pc, r4, lsl #1]
 *   0x081fab80  ldr r4, [r5, #8]
 *   0x081fab82  orrs r4, r6
 *   0x081fab84  beq #0x81fab8a
 *   0x081fab86  movs r4, #0
 *   0x081fab88  b #0x81fab92
 *   0x081fab8a  ldr r0, [r7]
 *   0x081fab8c  mov r1, r4
 *   0x081fab8e  bl #0x81fa2c4
 *   0x081fab92  mov r0, r4
 *   0x081fab94  add sp, #0x1c
 *   0x081fab96  pop {r4, r5, r6, r7, pc}
 *   0x081fab98  ldrb r3, [r5, #7]
 *   0x081fab9a  cmp r3, #1
 *   0x081fab9c  bne #0x81fabb2
 *   0x081fab9e  ldr r2, [r5, #8]
 *   0x081faba0  ldr r3, [r7]
 *   0x081faba2  cmp r2, r3
 *   0x081faba4  bne #0x81fabb2
 *   0x081faba6  ldrb r3, [r5, #6]
 *   0x081faba8  ldr r0, [r7, #4]
 *   0x081fabaa  cmp r3, #0x40
 *   0x081fabac  bne #0x81fabd6
 *   0x081fabae  bl #0x81fa404
 *   0x081fabb2  ldr r3, [r7]
 *   0x081fabb4  ldr r2, [r5, #8]
 *   0x081fabb6  cmp r3, r2
 *   0x081fabb8  bne #0x81fabdc
 *   0x081fabba  movs r4, #0
 *   0x081fabbc  ldr r1, [pc, #0x204]
 *   0x081fabbe  ldr r0, [pc, #0x1fc]
 *   0x081fabc0  movs r2, #0
 *   0x081fabc2  bl #0x8309260
 *   0x081fabc6  movs r2, #6
 *   0x081fabc8  mov r1, r4
 *   0x081fabca  ldr r0, [pc, #0x1e8]
 *   0x081fabcc  str r4, [r5, #8]
 *   0x081fabce  strb r4, [r5, #0x14]
 *   0x081fabd0  bl #0x82665c0
 *   0x081fabd4  b #0x81fab92
 *   0x081fabd6  bl #0x81fa1a8
 *   0x081fabda  b #0x81fabb2
 *   0x081fabdc  ldr r1, [pc, #0x1e8]
 *   0x081fabde  str r2, [sp]
 *   0x081fabe0  movs r2, #2
 *   0x081fabe2  ldr r0, [pc, #0x1d8]
 *   0x081fabe4  bl #0x8309260
 *   0x081fabe8  b #0x81fab86
 *   0x081fabea  ldr r3, [r7]
 *   0x081fabec  ldr r2, [r5, #8]
 *   0x081fabee  ldrb r1, [r7, #4]
 *   0x081fabf0  cmp r3, r2
 *   0x081fabf2  bne #0x81fac38
 *   0x081fabf4  ldrb r3, [r5, #7]
 *   0x081fabf6  ldrb r2, [r5, #0x14]
 *   0x081fabf8  strb r1, [r5, #0x14]
 *   0x081fabfa  cmp r3, #1
 *   0x081fabfc  bne #0x81fac52
 *   0x081fabfe  ldrb r3, [r5, #6]
 *   0x081fac00  cmp r3, #0x40
 *   0x081fac02  bne #0x81fac5e
 *   0x081fac04  cmp r2, #0x60
 *   0x081fac06  bne #0x81fac68
 *   0x081fac08  cbnz r1, #0x81fac68
 *   0x081fac0a  cmp r6, #0
 *   0x081fac0c  bne #0x81fac8a
 *   0x081fac0e  cmp r3, #0x40
 *   0x081fac10  bne #0x81fac7e
 *   0x081fac12  ldr r0, [pc, #0x1a0]
 *   0x081fac14  bl #0x81fb0e8
 *   0x081fac18  bl #0x81fa298
 *   0x081fac1c  add r0, sp, #0x14
 *   0x081fac1e  bl #0x81fc7c0
 *   0x081fac22  ldr r3, [r5, #0xc]
 *   0x081fac24  ldr r0, [sp, #0x14]
 *   0x081fac26  orr r3, r3, #4
 *   0x081fac2a  str r3, [r5, #0xc]
 *   0x081fac2c  bl #0x81fc7c4
 *   0x081fac30  movs r0, #0
 *   0x081fac32  bl #0x81fca18
 *   0x081fac36  b #0x81fab86
 *   0x081fac38  cmp r1, #0x60
 *   0x081fac3a  bne #0x81fac4a
 *   0x081fac3c  ldrb r0, [r5, #0x14]
 *   0x081fac3e  cmp r0, #0x60
 *   0x081fac40  beq #0x81fac4a
 *   0x081fac42  mov r0, r3
 *   0x081fac44  bl #0x81fa2c4
 *   0x081fac48  b #0x81fab86
 *   0x081fac4a  str r2, [sp]
 *   0x081fac4c  ldr r1, [pc, #0x17c]
 *   0x081fac4e  movs r2, #2
 *   0x081fac50  b #0x81fabe2
 *   0x081fac52  ldr r1, [pc, #0x17c]
 *   0x081fac54  ldr r0, [pc, #0x164]
 *   0x081fac56  movs r2, #0
 *   0x081fac58  bl #0x8309260
 *   0x081fac5c  b #0x81fab86
 *   0x081fac5e  cmp r3, #0x20
 *   0x081fac60  bne #0x81fac68
 *   0x081fac62  cbnz r2, #0x81fac68
 *   0x081fac64  cmp r1, #0x60
 *   0x081fac66  beq #0x81fac0a
 *   0x081fac68  strd r2, r1, [sp]
 *   0x081fac6c  ldr r0, [pc, #0x14c]
 *   0x081fac6e  ldr r1, [pc, #0x164]
 *   0x081fac70  movs r2, #3
 *   0x081fac72  bl #0x8309e10
 *   0x081fac76  cmp r6, #0
 *   0x081fac78  beq #0x81fab86
 *   0x081fac7a  mov r0, r6
 *   0x081fac7c  b #0x81facc6
 *   0x081fac7e  ldrh r2, [r5, #0x34]
 *   0x081fac80  ldr r1, [r5, #0x30]
 *   0x081fac82  ldr r0, [pc, #0x130]
 *   0x081fac84  bl #0x81fb0ec
 *   0x081fac88  b #0x81fac18
 *   0x081fac8a  mov r0, r6
 *   0x081fac8c  bl #0x81fa448
 *   0x081fac90  b #0x81fab86
 *   0x081fac92  ldrb r4, [r5, #7]
 *   0x081fac94  cbnz r4, #0x81faca2
 *   0x081fac96  ldr r1, [pc, #0x140]
 *   0x081fac98  ldr r0, [pc, #0x120]
 *   0x081fac9a  mov r2, r4
 *   0x081fac9c  bl #0x8309260
 *   0x081faca0  b #0x81fab92
 *   0x081faca2  cbnz r6, #0x81facf2
 *   0x081faca4  ldr r1, [pc, #0x134]
 *   0x081faca6  sub.w r0, r1, #0x36
 *   0x081facaa  bl #0x81faff0
 *   0x081facae  str r0, [sp, #0xc]
 *   0x081facb0  bl #0x8265430
 *   0x081facb4  ldr r3, [sp, #0xc]
 *   0x081facb6  cmp r3, r0
 *   0x081facb8  bls #0x81faccc
 *   0x081facba  ldr r0, [pc, #0x100]
 *   0x081facbc  ldr r1, [pc, #0x120]
 *   0x081facbe  movs r2, #1
 *   0x081facc0  bl #0x8309260
 *   0x081facc4  ldr r0, [pc, #0x11c]
 *   0x081facc6  bl #0x81fa404
 *   0x081facca  b #0x81fab86
 *   0x081faccc  mov r0, r3
 *   0x081facce  str r3, [sp, #0xc]
 *   0x081facd0  bl #0x81fa204
 *   0x081facd4  ldr r3, [sp, #0xc]
 *   0x081facd6  str r0, [r5, #0x30]
 *   0x081facd8  mov r1, r0
 *   0x081facda  cbz r0, #0x81fad1e
 *   0x081facdc  ldr r2, [pc, #0xfc]
 *   0x081facde  sub.w r0, r2, #0x36
 *   0x081face2  bl #0x81fb03c
 *   0x081face6  ldr r1, [r5, #0x30]
 *   0x081face8  mov r2, r0
 *   0x081facea  ldr r0, [r5, #8]
 *   0x081facec  bl #0x8295df8
 *   0x081facf0  mov r6, r0
 *   0x081facf2  ldr r0, [r5, #0x30]
 *   0x081facf4  cbz r0, #0x81facfe
 *   0x081facf6  bl #0x81fa184
 *   0x081facfa  movs r3, #0
 *   0x081facfc  str r3, [r5, #0x30]
 *   0x081facfe  cmp r6, #0
 *   0x081fad00  beq.w #0x81fab86
 *   0x081fad04  ldr r3, [pc, #0xe0]
 *   0x081fad06  cmp r6, r3
 *   0x081fad08  bne #0x81fac7a
 *   0x081fad0a  ldr r4, [r5, #0x2c]
 *   0x081fad0c  subs r3, r4, #1
 *   0x081fad0e  str r3, [r5, #0x2c]
 *   0x081fad10  cbz r4, #0x81fad2c
 *   0x081fad12  ldr r1, [pc, #0xd8]
 *   0x081fad14  ldr r0, [pc, #0xd8]
 *   0x081fad16  movs r2, #0x64
 *   0x081fad18  bl #0x81fa320
 *   0x081fad1c  b #0x81fab86
 *   0x081fad1e  ldr r0, [pc, #0x9c]
 *   0x081fad20  ldr r1, [pc, #0xd0]
 *   0x081fad22  movs r2, #1
 *   0x081fad24  bl #0x8309260
 *   0x081fad28  ldr r0, [pc, #0xcc]
 *   0x081fad2a  b #0x81facc6
 *   0x081fad2c  mov r0, r6
 *   0x081fad2e  bl #0x81fa404
 *   0x081fad32  b #0x81fab92
 *   0x081fad34  cmp r6, #0
 *   0x081fad36  beq.w #0x81fab86
 *   0x081fad3a  ldr r3, [pc, #0xac]
 *   0x081fad3c  cmp r6, r3
 *   0x081fad3e  bne #0x81fac7a
 *   0x081fad40  ldr r1, [pc, #0xa8]
 *   0x081fad42  ldr r0, [pc, #0xb8]
 *   0x081fad44  movs r2, #0x64
 *   0x081fad46  b #0x81fad18
 *   0x081fad48  bl #0x81fdb00
 *   0x081fad4c  strb r0, [r5, #6]
 *   0x081fad4e  cmp r6, #0
 *   0x081fad50  bne.w #0x81fab86
 *   0x081fad54  ldr r0, [r5, #8]
 *   0x081fad56  bl #0x8295e70
 *   0x081fad5a  mov r1, r0
 *   0x081fad5c  cmp r0, #0
 *   0x081fad5e  beq.w #0x81fab86
 *   0x081fad62  movs r2, #6
 *   0x081fad64  ldr r0, [pc, #0x4c]
 *   0x081fad66  movs r4, #1
 *   0x081fad68  strb r4, [r5, #7]
 *   0x081fad6a  bl #0x8309de0
 *   0x081fad6e  mov r1, r6
 *   0x081fad70  mov r0, r6
 *   0x081fad72  bl #0x81fa0c8
 *   0x081fad76  ldr r6, [r7, #0x28]
 *   0x081fad78  cbz r6, #0x81fad96
 *   0x081fad7a  ldrh r3, [r7, #0x24]
 *   0x081fad7c  cbz r3, #0x81fad96
 *   0x081fad7e  mov r0, r3
 *   0x081fad80  str r3, [sp, #0xc]
 *   0x081fad82  bl #0x81fa204
 *   0x081fad86  ldr r3, [sp, #0xc]
 *   0x081fad88  str r0, [r5, #0x30]
 *   0x081fad8a  cbz r0, #0x81fad9e
 *   0x081fad8c  mov r2, r3
 *   0x081fad8e  mov r1, r6
 *   0x081fad90  strh r3, [r5, #0x34]
 *   0x081fad92  bl #0x8309de0
 *   0x081fad96  adds r0, r7, #4
 *   0x081fad98  bl #0x81faa8c
 *   0x081fad9c  b #0x81fab86
 *   0x081fad9e  ldr r1, [pc, #0x60]
 *   0x081fada0  ldr r0, [pc, #0x18]
 *   0x081fada2  mov r2, r4
 *   0x081fada4  bl #0x8309260
 *   0x081fada8  ldr r0, [pc, #0x4c]
 *   0x081fadaa  bl #0x81fa1a8
 *   0x081fadae  b #0x81fad96
 *   0x081fadb0  ldr r4, [pc, #0x50]
 *   0x081fadb2  b #0x81fab92
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa0c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa1a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa204(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa298(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa2c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa320(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa404(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa448(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081faa8c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081faff0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb03c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb0e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb0ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fca18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08265430(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295df8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295e70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_081fab14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fab14;
L081fab14:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r2;
    r2 = r0 + 0xB0000000u;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
    r6 = r1;
    r4 = r0 + 0xB0000000u;
    if ((!fC || fZ)) goto L081fab34;
L081fab2c:
    { int64_t _d = (int64_t)(r4) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000006u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081fadb0;
L081fab34:
    r5 = 0x142318B0u;
    r1 = 0x06027697u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    r0 = 0x08338D4Cu;
    *(volatile uint32_t *)((_frame + 976)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r2;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r2 = sh_lsl(r3, 0x0000001Du);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081fab64;
L081fab4c:
    r0 = 0x08338D4Cu;
    r1 = 0x060276E6u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x00000004u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint32_t)r3;
    r0 = ext_081fa448(r0, r1, r2, r3);
L081fab64:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r4) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000008u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081fab86;
L081fab6a:
    switch (r4) {
    case 0: goto L081fab80;
    case 1: goto L081fab98;
    case 2: goto L081fab86;
    case 3: goto L081fab86;
    case 4: goto L081fab86;
    case 5: goto L081fabea;
    case 6: goto L081fac92;
    case 7: goto L081fad34;
    case 8: goto L081fad48;
    default: return r0; }
L081fab80:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r4 = (r4 | r6);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fab8a;
L081fab86:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081fab92;
L081fab8a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r1 = r4;
    r0 = ext_081fa2c4(r0, r1, r2, r3);
L081fab92:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L081fab98:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fabb2;
L081fab9e:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fabb2;
L081faba6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fabd6;
L081fabae:
    r0 = ext_081fa404(r0, r1, r2, r3);
L081fabb2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fabdc;
L081fabba:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x06027735u;
    r0 = 0x08338D4Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = 0x142318B0u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint32_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint8_t)r4;
    r0 = ext_082665c0(r0, r1, r2, r3);
    goto L081fab92;
L081fabd6:
    r0 = ext_081fa1a8(r0, r1, r2, r3);
    goto L081fabb2;
L081fabdc:
    r1 = 0x06027777u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081fabe2:
    r0 = 0x08338D4Cu;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081fab86;
L081fabea:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fac38;
L081fabf4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint8_t)r1;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fac52;
L081fabfe:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fac5e;
L081fac04:
    { int64_t _d = (int64_t)(r2) - (0x00000060u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000060u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fac68;
L081fac08:
    if (r1 != 0) goto L081fac68;
L081fac0a:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fac8a;
L081fac0e:
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fac7e;
L081fac12:
    r0 = 0x142318B0u;
    r0 = ext_081fb0e8(r0, r1, r2, r3);
L081fac18:
    r0 = ext_081fa298(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000014u;
    r0 = ext_081fc7c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r0 = *(volatile uint32_t *)((_frame + 996));
    r3 = (r3 | 0x00000004u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint32_t)r3;
    r0 = ext_081fc7c4(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fca18(r0, r1, r2, r3);
    goto L081fab86;
L081fac38:
    { int64_t _d = (int64_t)(r1) - (0x00000060u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000060u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fac4a;
L081fac3c:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    { int64_t _d = (int64_t)(r0) - (0x00000060u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000060u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fac4a;
L081fac42:
    r0 = r3;
    r0 = ext_081fa2c4(r0, r1, r2, r3);
    goto L081fab86;
L081fac4a:
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r1 = 0x060277C8u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081fabe2;
L081fac52:
    r1 = 0x0602781Bu;
    r0 = 0x08338D4Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081fab86;
L081fac5e:
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fac68;
L081fac62:
    if (r2 != 0) goto L081fac68;
L081fac64:
    { int64_t _d = (int64_t)(r1) - (0x00000060u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000060u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fac0a;
L081fac68:
    *(volatile uint32_t *)((_frame + 976)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r1;
    r0 = 0x08338D4Cu;
    r1 = 0x0602785Eu;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fab86;
L081fac7a:
    r0 = r6;
    goto L081facc6;
L081fac7e:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    r0 = 0x142318B0u;
    r0 = ext_081fb0ec(r0, r1, r2, r3);
    goto L081fac18;
L081fac8a:
    r0 = r6;
    r0 = ext_081fa448(r0, r1, r2, r3);
    goto L081fab86;
L081fac92:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    if (r4 != 0) goto L081faca2;
L081fac96:
    r1 = 0x060278D0u;
    r0 = 0x08338D4Cu;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081fab92;
L081faca2:
    if (r6 != 0) goto L081facf2;
L081faca4:
    r1 = 0x142318E6u;
    r0 = r1 - 0x00000036u;
    r0 = ext_081faff0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    r0 = ext_08265430(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 988));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081faccc;
L081facba:
    r0 = 0x08338D4Cu;
    r1 = 0x06027912u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x03FFFFF5u;
L081facc6:
    r0 = ext_081fa404(r0, r1, r2, r3);
    goto L081fab86;
L081faccc:
    r0 = r3;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r0 = ext_081fa204(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 988));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48)) = (uint32_t)r0;
    r1 = r0;
    if (r0 == 0) goto L081fad1e;
L081facdc:
    r2 = 0x142318E6u;
    r0 = r2 - 0x00000036u;
    r0 = ext_081fb03c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    r2 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r0 = ext_08295df8(r0, r1, r2, r3);
    r6 = r0;
L081facf2:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    if (r0 == 0) goto L081facfe;
L081facf6:
    r0 = ext_081fa184(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48)) = (uint32_t)r3;
L081facfe:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fab86;
L081fad04:
    r3 = 0x03FFFFFAu;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fac7a;
L081fad0a:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 44));
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 44)) = (uint32_t)r3;
    if (r4 == 0) goto L081fad2c;
L081fad12:
    r1 = 0x142318D8u;
    r0 = 0x0830F632u;
    r2 = 0x00000064u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081fad18:
    r0 = ext_081fa320(r0, r1, r2, r3);
    goto L081fab86;
L081fad1e:
    r0 = 0x08338D4Cu;
    r1 = 0x06027958u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x03FFFFF2u;
    goto L081facc6;
L081fad2c:
    r0 = r6;
    r0 = ext_081fa404(r0, r1, r2, r3);
    goto L081fab92;
L081fad34:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fab86;
L081fad3a:
    r3 = 0x03FFFFFAu;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fac7a;
L081fad40:
    r1 = 0x142318D8u;
    r0 = 0x0830F61Au;
    r2 = 0x00000064u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081fad18;
L081fad48:
    r0 = ext_081fdb00(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6)) = (uint8_t)r0;
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fab86;
L081fad54:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r0 = ext_08295e70(r0, r1, r2, r3);
    r1 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fab86;
L081fad62:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x142318B0u;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7)) = (uint8_t)r4;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = r6;
    r0 = r6;
    r0 = ext_081fa0c8(r0, r1, r2, r3);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 40));
    if (r6 == 0) goto L081fad96;
L081fad7a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 36));
    if (r3 == 0) goto L081fad96;
L081fad7e:
    r0 = r3;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r0 = ext_081fa204(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 988));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48)) = (uint32_t)r0;
    if (r0 == 0) goto L081fad9e;
L081fad8c:
    r2 = r3;
    r1 = r6;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = (uint16_t)r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
L081fad96:
    { uint64_t _s = (uint64_t)(r7) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_081faa8c(r0, r1, r2, r3);
    goto L081fab86;
L081fad9e:
    r1 = 0x0602799Fu;
    r0 = 0x08338D4Cu;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x03FFFFF2u;
    r0 = ext_081fa1a8(r0, r1, r2, r3);
    goto L081fad96;
L081fadb0:
    r4 = 0x03FFFFF1u;
    goto L081fab92;
    return r0;
}
