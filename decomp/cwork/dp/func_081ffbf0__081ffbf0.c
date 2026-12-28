/*
 * func_081ffbf0 — S865 CM4 image, flash 0x081FFBF0, 744 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081ffbf0  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x081ffbf4  sub sp, #0x40
 *   0x081ffbf6  mov sb, r3
 *   0x081ffbf8  ldrb r3, [r1]
 *   0x081ffbfa  str r3, [sp, #0x1c]
 *   0x081ffbfc  ldrb r3, [r1, #1]
 *   0x081ffbfe  str r3, [sp, #0x18]
 *   0x081ffc00  ldrb r3, [r1, #2]
 *   0x081ffc02  str r3, [sp, #0x14]
 *   0x081ffc04  ldrb r3, [r1, #3]
 *   0x081ffc06  str r3, [sp, #0x10]
 *   0x081ffc08  ldrb r3, [r1, #4]
 *   0x081ffc0a  str r3, [sp, #0xc]
 *   0x081ffc0c  ldrb r3, [r1, #5]
 *   0x081ffc0e  str r2, [sp]
 *   0x081ffc10  strd sb, r3, [sp, #4]
 *   0x081ffc14  mov r6, r1
 *   0x081ffc16  mov r3, r0
 *   0x081ffc18  ldr r1, [pc, #0x2bc]
 *   0x081ffc1a  mov r5, r0
 *   0x081ffc1c  mov r7, r2
 *   0x081ffc1e  ldr r0, [pc, #0x2bc]
 *   0x081ffc20  movs r2, #9
 *   0x081ffc22  bl #0x8309260
 *   0x081ffc26  mov r1, r6
 *   0x081ffc28  movs r0, #1
 *   0x081ffc2a  bl #0x81fed7c
 *   0x081ffc2e  mov r4, r0
 *   0x081ffc30  cbnz r0, #0x81ffc42
 *   0x081ffc32  mov r2, r0
 *   0x081ffc34  ldr r1, [pc, #0x2a8]
 *   0x081ffc36  ldr r0, [pc, #0x2a4]
 *   0x081ffc38  bl #0x8309260
 *   0x081ffc3c  add sp, #0x40
 *   0x081ffc3e  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x081ffc42  movs r2, #0x14
 *   0x081ffc44  movs r1, #0
 *   0x081ffc46  add r0, sp, #0x2c
 *   0x081ffc48  bl #0x82665c0
 *   0x081ffc4c  add.w sl, r4, #0xc
 *   0x081ffc50  ldrb r3, [r4, #0x12]
 *   0x081ffc52  strb.w r3, [sp, #0x32]
 *   0x081ffc56  strb.w r3, [sp, #0x33]
 *   0x081ffc5a  ldr r1, [pc, #0x288]
 *   0x081ffc5c  ldr r3, [r4, #0x20]
 *   0x081ffc5e  str r3, [sp, #0x34]
 *   0x081ffc60  movs r2, #6
 *   0x081ffc62  mov r0, sl
 *   0x081ffc64  str.w sb, [sp, #0x3c]
 *   0x081ffc68  bl #0x820c214
 *   0x081ffc6c  cbnz r0, #0x81ffc74
 *   0x081ffc6e  ldr r0, [pc, #0x278]
 *   0x081ffc70  bl #0x82011a4
 *   0x081ffc74  bl #0x8221b84
 *   0x081ffc78  ldr r1, [pc, #0x270]
 *   0x081ffc7a  mov r3, r0
 *   0x081ffc7c  mov r8, r0
 *   0x081ffc7e  movs r2, #1
 *   0x081ffc80  ldr r0, [pc, #0x258]
 *   0x081ffc82  bl #0x8309260
 *   0x081ffc86  mov r0, r4
 *   0x081ffc88  bl #0x81febb0
 *   0x081ffc8c  cmp r5, #0
 *   0x081ffc8e  beq.w #0x81ffe18
 *   0x081ffc92  cmp r7, #3
 *   0x081ffc94  bne #0x81ffcda
 *   0x081ffc96  ldr r2, [r4, #0x20]
 *   0x081ffc98  movs r3, #1
 *   0x081ffc9a  lsls r3, r5
 *   0x081ffc9c  orrs r2, r3
 *   0x081ffc9e  str r2, [r4, #0x20]
 *   0x081ffca0  ldr r2, [r4, #0x18]
 *   0x081ffca2  bic.w r2, r2, r3
 *   0x081ffca6  str r2, [r4, #0x18]
 *   0x081ffca8  ldr r2, [r4, #0x1c]
 *   0x081ffcaa  bic.w r2, r2, r3
 *   0x081ffcae  str r2, [r4, #0x1c]
 *   0x081ffcb0  ldr r2, [r4, #0x2c]
 *   0x081ffcb2  bic.w r3, r2, r3
 *   0x081ffcb6  str r3, [r4, #0x2c]
 *   0x081ffcb8  bl #0x820204c
 *   0x081ffcbc  cmp r0, #2
 *   0x081ffcbe  bne #0x81ffcca
 *   0x081ffcc0  ldrb.w r3, [r4, #0x24]
 *   0x081ffcc4  lsls r2, r3, #0x1c
 *   0x081ffcc6  bpl.w #0x81ffe24
 *   0x081ffcca  cmp r5, #0
 *   0x081ffccc  beq #0x81ffd8c
 *   0x081ffcce  movs r3, #1
 *   0x081ffcd0  lsl.w r2, r3, r5
 *   0x081ffcd4  ldr r3, [r4, #0x30]
 *   0x081ffcd6  orrs r3, r2
 *   0x081ffcd8  b #0x81ffe0a
 *   0x081ffcda  cbnz r7, #0x81ffd3c
 *   0x081ffcdc  ldr r2, [r4, #0x20]
 *   0x081ffcde  movs r3, #1
 *   0x081ffce0  lsls r3, r5
 *   0x081ffce2  bic.w r2, r2, r3
 *   0x081ffce6  str r2, [r4, #0x20]
 *   0x081ffce8  ldr r2, [r4, #0x18]
 *   0x081ffcea  bic.w r2, r2, r3
 *   0x081ffcee  str r2, [r4, #0x18]
 *   0x081ffcf0  ldr r2, [r4, #0x1c]
 *   0x081ffcf2  bic.w r2, r2, r3
 *   0x081ffcf6  str r2, [r4, #0x1c]
 *   0x081ffcf8  ldr r2, [r4, #0x30]
 *   0x081ffcfa  bic.w r3, r2, r3
 *   0x081ffcfe  str r3, [r4, #0x30]
 *   0x081ffd00  cmp.w r8, #0x20
 *   0x081ffd04  beq #0x81ffd62
 *   0x081ffd06  cmp.w r8, #0x10
 *   0x081ffd0a  beq #0x81ffd62
 *   0x081ffd0c  mov r0, sl
 *   0x081ffd0e  bl #0x81fecdc
 *   0x081ffd12  cbnz r0, #0x81ffd62
 *   0x081ffd14  cmp r5, #0x10
 *   0x081ffd16  beq #0x81ffd64
 *   0x081ffd18  cmp r5, #8
 *   0x081ffd1a  beq #0x81ffd64
 *   0x081ffd1c  ldr r2, [r4, #0x18]
 *   0x081ffd1e  ldr r3, [r4, #0x20]
 *   0x081ffd20  orrs r3, r2
 *   0x081ffd22  ldr r2, [r4, #0x1c]
 *   0x081ffd24  orrs r3, r2
 *   0x081ffd26  bics r3, r3, #0x100
 *   0x081ffd2a  bne #0x81ffd62
 *   0x081ffd2c  ldr r2, [pc, #0x1c0]
 *   0x081ffd2e  ldr r0, [pc, #0x1c4]
 *   0x081ffd30  mov r3, r4
 *   0x081ffd32  movw r1, #0xbb8
 *   0x081ffd36  bl #0x82011d4
 *   0x081ffd3a  b #0x81ffd62
 *   0x081ffd3c  cmp r7, #2
 *   0x081ffd3e  bne #0x81ffdee
 *   0x081ffd40  ldr r2, [r4, #0x18]
 *   0x081ffd42  movs r3, #1
 *   0x081ffd44  lsls r3, r5
 *   0x081ffd46  orrs r2, r3
 *   0x081ffd48  str r2, [r4, #0x18]
 *   0x081ffd4a  ldr r2, [r4, #0x20]
 *   0x081ffd4c  bic.w r2, r2, r3
 *   0x081ffd50  str r2, [r4, #0x20]
 *   0x081ffd52  ldr r2, [r4, #0x1c]
 *   0x081ffd54  bic.w r2, r2, r3
 *   0x081ffd58  str r2, [r4, #0x1c]
 *   0x081ffd5a  ldr r2, [r4, #0x2c]
 *   0x081ffd5c  bic.w r3, r2, r3
 *   0x081ffd60  str r3, [r4, #0x2c]
 *   0x081ffd62  cbz r5, #0x81ffd8c
 *   0x081ffd64  ldr r3, [r4, #0x20]
 *   0x081ffd66  ldr r2, [sp, #0x34]
 *   0x081ffd68  cmp r3, r2
 *   0x081ffd6a  beq #0x81ffd8c
 *   0x081ffd6c  movs r2, #6
 *   0x081ffd6e  mov r1, r6
 *   0x081ffd70  add r0, sp, #0x2c
 *   0x081ffd72  str r3, [sp, #0x38]
 *   0x081ffd74  bl #0x820c1e6
 *   0x081ffd78  ldr r0, [pc, #0x17c]
 *   0x081ffd7a  movs r2, #0x14
 *   0x081ffd7c  add r1, sp, #0x2c
 *   0x081ffd7e  bl #0x8252344
 *   0x081ffd82  ldr r0, [pc, #0x174]
 *   0x081ffd84  movs r2, #0x14
 *   0x081ffd86  add r1, sp, #0x2c
 *   0x081ffd88  bl #0x81ff7fc
 *   0x081ffd8c  mov r0, r4
 *   0x081ffd8e  bl #0x81febb0
 *   0x081ffd92  ldr r3, [pc, #0x168]
 *   0x081ffd94  ldr r2, [pc, #0x168]
 *   0x081ffd96  cmp sb, r3
 *   0x081ffd98  mov.w r3, #0
 *   0x081ffd9c  bne.w #0x81ffed4
 *   0x081ffda0  cmp r5, #0x13
 *   0x081ffda2  bne.w #0x81ffed4
 *   0x081ffda6  mov.w r1, #0x258
 *   0x081ffdaa  ldr r0, [pc, #0x158]
 *   0x081ffdac  bl #0x82011d4
 *   0x081ffdb0  cmp.w sb, #0x44
 *   0x081ffdb4  bne #0x81ffdda
 *   0x081ffdb6  cbnz r7, #0x81ffdda
 *   0x081ffdb8  movs r2, #6
 *   0x081ffdba  mov r1, r6
 *   0x081ffdbc  ldr r0, [pc, #0x148]
 *   0x081ffdbe  bl #0x8201174
 *   0x081ffdc2  ldr r3, [pc, #0x148]
 *   0x081ffdc4  ldr r0, [pc, #0x148]
 *   0x081ffdc6  ldr r3, [r3]
 *   0x081ffdc8  ldr r2, [r3, #8]
 *   0x081ffdca  ldr r3, [pc, #0x148]
 *   0x081ffdcc  mov.w r1, #0x3e8
 *   0x081ffdd0  str r2, [r3]
 *   0x081ffdd2  ldr r2, [pc, #0x144]
 *   0x081ffdd4  mov r3, r7
 *   0x081ffdd6  bl #0x82011d4
 *   0x081ffdda  ldr r3, [r4, #0x18]
 *   0x081ffddc  ldr r0, [r4, #0x20]
 *   0x081ffdde  orrs r0, r3
 *   0x081ffde0  ldr r3, [r4, #0x1c]
 *   0x081ffde2  orrs r0, r3
 *   0x081ffde4  bne.w #0x81ffc3c
 *   0x081ffde8  bl #0x8201eec
 *   0x081ffdec  b #0x81ffc3c
 *   0x081ffdee  cmp r7, #1
 *   0x081ffdf0  bne #0x81ffe0e
 *   0x081ffdf2  ldr r2, [r4, #0x1c]
 *   0x081ffdf4  lsl.w r3, r7, r5
 *   0x081ffdf8  orrs r2, r3
 *   0x081ffdfa  str r2, [r4, #0x1c]
 *   0x081ffdfc  ldr r2, [r4, #0x18]
 *   0x081ffdfe  bic.w r2, r2, r3
 *   0x081ffe02  str r2, [r4, #0x18]
 *   0x081ffe04  ldr r2, [r4, #0x30]
 *   0x081ffe06  bic.w r3, r2, r3
 *   0x081ffe0a  str r3, [r4, #0x30]
 *   0x081ffe0c  b #0x81ffd62
 *   0x081ffe0e  ldr r1, [pc, #0x10c]
 *   0x081ffe10  ldr r0, [pc, #0xc8]
 *   0x081ffe12  movs r2, #0
 *   0x081ffe14  bl #0x8309260
 *   0x081ffe18  cmp r7, #3
 *   0x081ffe1a  beq.w #0x81ffcb8
 *   0x081ffe1e  cmp r7, #0
 *   0x081ffe20  bne #0x81ffd62
 *   0x081ffe22  b #0x81ffd00
 *   0x081ffe24  cmp r5, #8
 *   0x081ffe26  beq #0x81ffeb0
 *   0x081ffe28  cmp.w r8, #0x40
 *   0x081ffe2c  bne #0x81ffeb0
 *   0x081ffe2e  ldr r3, [pc, #0xf0]
 *   0x081ffe30  ldr r3, [r3]
 *   0x081ffe32  ldr r0, [r3, #0xc]
 *   0x081ffe34  cbnz r0, #0x81ffe76
 *   0x081ffe36  movs r2, #6
 *   0x081ffe38  mov r1, sl
 *   0x081ffe3a  add r0, sp, #0x20
 *   0x081ffe3c  bl #0x820c1e6
 *   0x081ffe40  mov.w r3, #0x100
 *   0x081ffe44  add r0, sp, #0x20
 *   0x081ffe46  str r3, [sp, #0x28]
 *   0x081ffe48  bl #0x81ff8f0
 *   0x081ffe4c  mov r0, r6
 *   0x081ffe4e  mov.w r8, #1
 *   0x081ffe52  bl #0x821f770
 *   0x081ffe56  lsl.w r8, r8, r5
 *   0x081ffe5a  cbz r5, #0x81ffe6c
 *   0x081ffe5c  tst.w r0, r8
 *   0x081ffe60  bne #0x81ffe6c
 *   0x081ffe62  orr.w r1, r0, r8
 *   0x081ffe66  mov r0, r6
 *   0x081ffe68  bl #0x821f768
 *   0x081ffe6c  ldr r3, [r4, #0x28]
 *   0x081ffe6e  orr.w r3, r3, r8
 *   0x081ffe72  str r3, [r4, #0x28]
 *   0x081ffe74  b #0x81ffd62
 *   0x081ffe76  ldr r2, [r0, #0x20]
 *   0x081ffe78  ldr r3, [r0, #0x18]
 *   0x081ffe7a  orrs r3, r2
 *   0x081ffe7c  ldr r2, [r0, #0x1c]
 *   0x081ffe7e  orrs r3, r2
 *   0x081ffe80  lsls r3, r3, #0x17
 *   0x081ffe82  bmi #0x81ffe88
 *   0x081ffe84  ldr r0, [r0, #4]
 *   0x081ffe86  b #0x81ffe34
 *   0x081ffe88  cmp r0, r4
 *   0x081ffe8a  bne #0x81ffea4
 *   0x081ffe8c  ldr r3, [pc, #0x7c]
 *   0x081ffe8e  ldr r3, [r3]
 *   0x081ffe90  ldrb r1, [r3, #2]
 *   0x081ffe92  ldrb r3, [r4, #0x13]
 *   0x081ffe94  cmp r3, r1
 *   0x081ffe96  beq #0x81ffe4c
 *   0x081ffe98  cmp r1, #0xff
 *   0x081ffe9a  beq #0x81ffe4c
 *   0x081ffe9c  mov r0, sl
 *   0x081ffe9e  bl #0x81fef84
 *   0x081ffea2  b #0x81ffe4c
 *   0x081ffea4  adds r0, #0xc
 *   0x081ffea6  bl #0x81fecdc
 *   0x081ffeaa  cmp r0, #0
 *   0x081ffeac  bne #0x81ffe36
 *   0x081ffeae  b #0x81ffe8c
 *   0x081ffeb0  cmp.w r8, #0
 *   0x081ffeb4  bne.w #0x81ffd62
 *   0x081ffeb8  ldr r3, [pc, #0x50]
 *   0x081ffeba  ldr r3, [r3]
 *   0x081ffebc  ldrb r1, [r3, #2]
 *   0x081ffebe  ldrb r3, [r4, #0x13]
 *   0x081ffec0  cmp r3, r1
 *   0x081ffec2  beq.w #0x81ffd62
 *   0x081ffec6  cmp r1, #0xff
 *   0x081ffec8  beq.w #0x81ffd62
 *   0x081ffecc  mov r0, sl
 *   0x081ffece  bl #0x81fef84
 *   0x081ffed2  b #0x81ffd62
 *   0x081ffed4  movs r1, #0x1e
 *   0x081ffed6  b #0x81ffdaa
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081febb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fecdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fed7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fef84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff8f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08201174(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082011a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082011d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08201eec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820204c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f768(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f770(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08252344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_081ffbf0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ffbf0;
L081ffbf0:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r9 = r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 3));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 5));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 932)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 932)) + 4) = r3;
    r6 = r1;
    r3 = r0;
    r1 = 0x06060472u;
    r5 = r0;
    r7 = r2;
    r0 = 0x08338C50u;
    r2 = 0x00000009u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = r6;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L081ffc42;
L081ffc32:
    r2 = r0;
    r1 = 0x06060501u;
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
L081ffc3c:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ffc42:
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r10 = r4 + 0x0000000Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    *(volatile uint8_t *)((_frame + 978)) = (uint8_t)r3;
    *(volatile uint8_t *)((_frame + 979)) = (uint8_t)r3;
    r1 = 0x14231F45u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r9;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 != 0) goto L081ffc74;
L081ffc6e:
    r0 = 0x88040005u;
    r0 = ext_082011a4(r0, r1, r2, r3);
L081ffc74:
    r0 = ext_08221b84(r0, r1, r2, r3);
    r1 = 0x0606054Au;
    r3 = r0;
    r8 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081febb0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffe18;
L081ffc92:
    { int64_t _d = (int64_t)(r7) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000003u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffcda;
L081ffc96:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsl(r3, r5);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 | r3);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r2 = (r2 & ~r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r2 = (r2 & ~r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r3 = (r2 & ~r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint32_t)r3;
L081ffcb8:
    r0 = ext_0820204c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffcca;
L081ffcc0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r2 = sh_lsl(r3, 0x0000001Cu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081ffe24;
L081ffcca:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffd8c;
L081ffcce:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3 << (r5 & 0xFFu);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ffe0a;
L081ffcda:
    if (r7 != 0) goto L081ffd3c;
L081ffcdc:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsl(r3, r5);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 & ~r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r2 = (r2 & ~r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r2 = (r2 & ~r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r3 = (r2 & ~r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r3;
L081ffd00:
    { int64_t _d = (int64_t)(r8) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000020u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffd62;
L081ffd06:
    { int64_t _d = (int64_t)(r8) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000010u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffd62;
L081ffd0c:
    r0 = r10;
    r0 = ext_081fecdc(r0, r1, r2, r3);
    if (r0 != 0) goto L081ffd62;
L081ffd14:
    { int64_t _d = (int64_t)(r5) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000010u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffd64;
L081ffd18:
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffd64;
L081ffd1c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x00000100u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffd62;
L081ffd2c:
    r2 = 0x081FED15u;
    r0 = 0x88040009u;
    r3 = r4;
    r1 = 0x0BB8u;
    r0 = ext_082011d4(r0, r1, r2, r3);
    goto L081ffd62;
L081ffd3c:
    { int64_t _d = (int64_t)(r7) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000002u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffdee;
L081ffd40:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsl(r3, r5);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 | r3);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r2 = (r2 & ~r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r2 = (r2 & ~r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r3 = (r2 & ~r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint32_t)r3;
L081ffd62:
    if (r5 == 0) goto L081ffd8c;
L081ffd64:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r2 = *(volatile uint32_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffd8c;
L081ffd6c:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r0 = 0xF8210002u;
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    r0 = ext_08252344(r0, r1, r2, r3);
    r0 = 0xF8210002u;
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    r0 = ext_081ff7fc(r0, r1, r2, r3);
L081ffd8c:
    r0 = r4;
    r0 = ext_081febb0(r0, r1, r2, r3);
    r3 = 0x03FFFFF1u;
    r2 = 0x08200391u;
    { int64_t _d = (int64_t)(r9) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r3)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    if (!fZ) goto L081ffed4;
L081ffda0:
    { int64_t _d = (int64_t)(r5) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000013u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffed4;
L081ffda6:
    r1 = 0x00000258u;
L081ffdaa:
    r0 = 0x88040001u;
    r0 = ext_082011d4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r9) - (0x00000044u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000044u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffdda;
L081ffdb6:
    if (r7 != 0) goto L081ffdda;
L081ffdb8:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = 0x14231F54u;
    r0 = ext_08201174(r0, r1, r2, r3);
    r3 = 0x14231F4Cu;
    r0 = 0x88040004u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r3 = 0x14231F5Cu;
    r1 = 0x000003E8u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = 0x081FFAADu;
    r3 = r7;
    r0 = ext_082011d4(r0, r1, r2, r3);
L081ffdda:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r0 = (r0 | r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r0 = (r0 | r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffc3c;
L081ffde8:
    r0 = ext_08201eec(r0, r1, r2, r3);
    goto L081ffc3c;
L081ffdee:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffe0e;
L081ffdf2:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r3 = r7 << (r5 & 0xFFu);
    r2 = (r2 | r3);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r2 = (r2 & ~r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r3 = (r2 & ~r3);
L081ffe0a:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r3;
    goto L081ffd62;
L081ffe0e:
    r1 = 0x06060590u;
    r0 = 0x08338C50u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081ffe18:
    { int64_t _d = (int64_t)(r7) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000003u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffcb8;
L081ffe1e:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffd62;
L081ffe22:
    goto L081ffd00;
L081ffe24:
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffeb0;
L081ffe28:
    { int64_t _d = (int64_t)(r8) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000040u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffeb0;
L081ffe2e:
    r3 = 0x14231F50u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
L081ffe34:
    if (r0 != 0) goto L081ffe76;
L081ffe36:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r10;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000020u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0x00000100u;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000020u;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r0 = ext_081ff8f0(r0, r1, r2, r3);
L081ffe4c:
    r0 = r6;
    r8 = 0x00000001u;
    r0 = ext_0821f770(r0, r1, r2, r3);
    r8 = r8 << (r5 & 0xFFu);
    if (r5 == 0) goto L081ffe6c;
L081ffe5c:
    _res = (r0 & r8);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffe6c;
L081ffe62:
    r1 = (r0 | r8);
    r0 = r6;
    r0 = ext_0821f768(r0, r1, r2, r3);
L081ffe6c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r3 = (r3 | r8);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r3;
    goto L081ffd62;
L081ffe76:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 32));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 28));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsl(r3, 0x00000017u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L081ffe88;
L081ffe84:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    goto L081ffe34;
L081ffe88:
    { int64_t _d = (int64_t)(r0) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r4)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffea4;
L081ffe8c:
    r3 = 0x14231F4Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19));
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffe4c;
L081ffe98:
    { int64_t _d = (int64_t)(r1) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x000000FFu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffe4c;
L081ffe9c:
    r0 = r10;
    r0 = ext_081fef84(r0, r1, r2, r3);
    goto L081ffe4c;
L081ffea4:
    { uint64_t _s = (uint64_t)(r0) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_081fecdc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffe36;
L081ffeae:
    goto L081ffe8c;
L081ffeb0:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffd62;
L081ffeb8:
    r3 = 0x14231F4Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19));
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffd62;
L081ffec6:
    { int64_t _d = (int64_t)(r1) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x000000FFu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffd62;
L081ffecc:
    r0 = r10;
    r0 = ext_081fef84(r0, r1, r2, r3);
    goto L081ffd62;
L081ffed4:
    r1 = 0x0000001Eu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ffdaa;
    return r0;
}
