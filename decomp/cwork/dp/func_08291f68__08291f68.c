/*
 * func_08291f68 — S865 CM4 image, flash 0x08291F68, 666 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08291f68  push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x08291f6c  mov sl, r3
 *   0x08291f6e  ldr r3, [r1, #4]
 *   0x08291f70  str r3, [sp]
 *   0x08291f72  mov r5, r1
 *   0x08291f74  ldrb r3, [r1]
 *   0x08291f76  ldr r1, [pc, #0x28c]
 *   0x08291f78  mov r4, r0
 *   0x08291f7a  mov sb, r2
 *   0x08291f7c  ldr r0, [pc, #0x288]
 *   0x08291f7e  movs r2, #2
 *   0x08291f80  bl #0x81fc2e4
 *   0x08291f84  ldrb r2, [r5]
 *   0x08291f86  subs r3, r2, #1
 *   0x08291f88  cmp r3, #7
 *   0x08291f8a  bhi #0x8291fe6
 *   0x08291f8c  tbb [pc, r3]
 *   0x08291f98  ldr r3, [r5, #4]
 *   0x08291f9a  cbnz r3, #0x8291fee
 *   0x08291f9c  ldrb.w r3, [r4, #0x40]
 *   0x08291fa0  movs r2, #2
 *   0x08291fa2  bfi r3, r2, #0, #3
 *   0x08291fa6  strb.w r3, [r4, #0x40]
 *   0x08291faa  ldrb.w r3, [r4, #0x40]
 *   0x08291fae  ubfx r2, r3, #3, #5
 *   0x08291fb2  and r2, r2, #0x1b
 *   0x08291fb6  bfi r3, r2, #3, #5
 *   0x08291fba  add.w r6, r4, #0x48
 *   0x08291fbe  strb.w r3, [r4, #0x40]
 *   0x08291fc2  mov r0, r6
 *   0x08291fc4  bl #0x82917a8
 *   0x08291fc8  str r4, [sp, #8]
 *   0x08291fca  cmp r0, #0
 *   0x08291fcc  beq #0x8292062
 *   0x08291fce  ldrb.w r3, [r4, #0xa4]
 *   0x08291fd2  bfc r3, #0, #3
 *   0x08291fd6  strb.w r3, [r4, #0xa4]
 *   0x08291fda  ldr r1, [r5, #4]
 *   0x08291fdc  cbz r1, #0x8292010
 *   0x08291fde  add r2, sp, #8
 *   0x08291fe0  ldr r0, [pc, #0x228]
 *   0x08291fe2  bl #0x81fd558
 *   0x08291fe6  movs r0, #0
 *   0x08291fe8  add sp, #0x10
 *   0x08291fea  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x08291fee  cmp r3, #4
 *   0x08291ff0  bne #0x8291faa
 *   0x08291ff2  mov r0, r4
 *   0x08291ff4  bl #0x827a028
 *   0x08291ff8  ldr r1, [pc, #0x214]
 *   0x08291ffa  bl #0x8283d60
 *   0x08291ffe  mov r3, r0
 *   0x08292000  cmp r0, #0
 *   0x08292002  beq #0x8291faa
 *   0x08292004  ldr r1, [pc, #0x20c]
 *   0x08292006  ldr r0, [pc, #0x200]
 *   0x08292008  movs r2, #1
 *   0x0829200a  bl #0x81fc2e4
 *   0x0829200e  b #0x8291faa
 *   0x08292010  mov r0, r4
 *   0x08292012  bl #0x827a028
 *   0x08292016  ldr r1, [r5, #4]
 *   0x08292018  mov r7, r0
 *   0x0829201a  add r2, sp, #8
 *   0x0829201c  ldr r0, [pc, #0x1f8]
 *   0x0829201e  bl #0x81fd558
 *   0x08292022  movs r2, #1
 *   0x08292024  mov r1, r7
 *   0x08292026  mov r0, r6
 *   0x08292028  bl #0x82914b8
 *   0x0829202c  mov r5, r0
 *   0x0829202e  cbz r0, #0x8292044
 *   0x08292030  ldr r2, [pc, #0x1e8]
 *   0x08292032  mov r1, r4
 *   0x08292034  mov.w r3, #0x250
 *   0x08292038  movs r0, #0xf
 *   0x0829203a  bl #0x828298c
 *   0x0829203e  add r2, sp, #8
 *   0x08292040  mov r1, r5
 *   0x08292042  b #0x8291fe0
 *   0x08292044  mov r0, r6
 *   0x08292046  bl #0x82914a8
 *   0x0829204a  mov r4, r0
 *   0x0829204c  cmp r0, #0
 *   0x0829204e  beq #0x8291fe6
 *   0x08292050  ldr r3, [pc, #0x1cc]
 *   0x08292052  cmp r0, r3
 *   0x08292054  beq #0x8291fe6
 *   0x08292056  mov r0, r6
 *   0x08292058  bl #0x8279ea2
 *   0x0829205c  add r2, sp, #8
 *   0x0829205e  mov r1, r4
 *   0x08292060  b #0x8291fe0
 *   0x08292062  ldr r1, [r5, #4]
 *   0x08292064  add r2, sp, #8
 *   0x08292066  mov.w r0, #0x38000000
 *   0x0829206a  b #0x8291fe2
 *   0x0829206c  cbnz r4, #0x8292076
 *   0x0829206e  movs r1, #4
 *   0x08292070  mov r0, r4
 *   0x08292072  bl #0x8279f18
 *   0x08292076  mov r0, r4
 *   0x08292078  str r4, [sp, #8]
 *   0x0829207a  bl #0x827a028
 *   0x0829207e  add r2, sp, #8
 *   0x08292080  str r0, [sp, #0xc]
 *   0x08292082  movs r1, #0
 *   0x08292084  ldr r0, [pc, #0x19c]
 *   0x08292086  b #0x8291fe2
 *   0x08292088  ldrb.w r3, [r4, #0x40]
 *   0x0829208c  ldr r1, [pc, #0x174]
 *   0x0829208e  str r2, [sp]
 *   0x08292090  lsrs r3, r3, #3
 *   0x08292092  movs r2, #2
 *   0x08292094  ldr r0, [pc, #0x170]
 *   0x08292096  str r4, [sp, #8]
 *   0x08292098  bl #0x81fc2e4
 *   0x0829209c  ldrb.w r3, [r4, #0x40]
 *   0x082920a0  lsls r1, r3, #0x1a
 *   0x082920a2  lsr.w r2, r3, #3
 *   0x082920a6  bpl #0x82920c2
 *   0x082920a8  ldrb.w r1, [r4, #0x42]
 *   0x082920ac  and r2, r2, #0x1b
 *   0x082920b0  bfi r3, r2, #3, #5
 *   0x082920b4  strb.w r3, [r4, #0x40]
 *   0x082920b8  and r1, r1, #0xf
 *   0x082920bc  mov r0, r4
 *   0x082920be  bl #0x8291984
 *   0x082920c2  ldr r1, [r5, #4]
 *   0x082920c4  ldr r0, [pc, #0x160]
 *   0x082920c6  add r2, sp, #8
 *   0x082920c8  b #0x8291fe2
 *   0x082920ca  ldrb.w r3, [r4, #0x40]
 *   0x082920ce  lsls r3, r3, #0x1b
 *   0x082920d0  bpl #0x8291fe6
 *   0x082920d2  add.w r0, r4, #0x38
 *   0x082920d6  bl #0x8281c04
 *   0x082920da  ldrb.w r3, [r4, #0x40]
 *   0x082920de  ubfx r2, r3, #3, #5
 *   0x082920e2  and r2, r2, #0x1d
 *   0x082920e6  bfi r3, r2, #3, #5
 *   0x082920ea  strb.w r3, [r4, #0x40]
 *   0x082920ee  mov r0, r4
 *   0x082920f0  bl #0x8279ea2
 *   0x082920f4  b #0x8291fe6
 *   0x082920f6  ldr r7, [r5, #8]
 *   0x082920f8  ldrh.w r8, [r7, #6]
 *   0x082920fc  add.w r6, r7, r8
 *   0x08292100  cmp.w sb, #1
 *   0x08292104  ldrb r1, [r6, #2]
 *   0x08292106  mov r2, sb
 *   0x08292108  mov r0, r5
 *   0x0829210a  bne #0x829219a
 *   0x0829210c  bl #0x82917ec
 *   0x08292110  mov r2, r0
 *   0x08292112  cbnz r0, #0x829211e
 *   0x08292114  ldr r1, [pc, #0x114]
 *   0x08292116  ldr r0, [pc, #0xf0]
 *   0x08292118  bl #0x81fc33c
 *   0x0829211c  b #0x8291fe6
 *   0x0829211e  ldrb r3, [r6, #2]
 *   0x08292120  cmp r3, #0x7c
 *   0x08292122  bne #0x8292188
 *   0x08292124  mov r1, sl
 *   0x08292126  mov r0, r4
 *   0x08292128  bl #0x8291984
 *   0x0829212c  ldrb.w r0, [r7, r8]
 *   0x08292130  bl #0x82917d0
 *   0x08292134  str r4, [sp, #8]
 *   0x08292136  ldrb r3, [r6, #3]
 *   0x08292138  ubfx r3, r3, #0, #7
 *   0x0829213c  strb.w r3, [sp, #0xc]
 *   0x08292140  ldrb r3, [r6, #3]
 *   0x08292142  mov r5, r0
 *   0x08292144  ubfx r3, r3, #7, #1
 *   0x08292148  mov r0, r4
 *   0x0829214a  strb.w r3, [sp, #0xd]
 *   0x0829214e  bl #0x827a060
 *   0x08292152  lsls r4, r0, #0x10
 *   0x08292154  ldrb r0, [r6, #3]
 *   0x08292156  and r4, r4, #0xff0000
 *   0x0829215a  and r0, r0, #0x7f
 *   0x0829215e  orr.w r4, r4, r0, lsl #8
 *   0x08292162  orr r4, r4, #0x39000000
 *   0x08292166  orr r4, r4, #0x7c
 *   0x0829216a  mov r0, r4
 *   0x0829216c  bl #0x8282b50
 *   0x08292170  ldrb.w r3, [r7, r8]
 *   0x08292174  ldr r1, [pc, #0xb8]
 *   0x08292176  ldr r0, [pc, #0x90]
 *   0x08292178  str r4, [sp]
 *   0x0829217a  movs r2, #2
 *   0x0829217c  bl #0x81fc2e4
 *   0x08292180  ldr r0, [pc, #0xb0]
 *   0x08292182  add r2, sp, #8
 *   0x08292184  mov r1, r5
 *   0x08292186  b #0x8291fe2
 *   0x08292188  cmp r3, #0
 *   0x0829218a  bne.w #0x8291fe6
 *   0x0829218e  mov r2, sl
 *   0x08292190  mov r1, r6
 *   0x08292192  mov r0, r4
 *   0x08292194  bl #0x8292a30
 *   0x08292198  b #0x8291fe6
 *   0x0829219a  bl #0x82917ec
 *   0x0829219e  mov r2, r0
 *   0x082921a0  cbnz r0, #0x82921a6
 *   0x082921a2  ldr r1, [pc, #0x94]
 *   0x082921a4  b #0x8292116
 *   0x082921a6  ldrb r3, [r6, #2]
 *   0x082921a8  cmp r3, #0x7c
 *   0x082921aa  bne #0x82921d8
 *   0x082921ac  str r4, [sp, #8]
 *   0x082921ae  ldrb r3, [r6, #3]
 *   0x082921b0  ldr r1, [pc, #0x88]
 *   0x082921b2  ldr r0, [pc, #0x54]
 *   0x082921b4  ubfx r2, r3, #0, #7
 *   0x082921b8  strb.w r2, [sp, #0xc]
 *   0x082921bc  ldrb r2, [r6, #3]
 *   0x082921be  ubfx r2, r2, #7, #1
 *   0x082921c2  strb.w r2, [sp, #0xd]
 *   0x082921c6  and r3, r3, #0x7f
 *   0x082921ca  movs r2, #1
 *   0x082921cc  bl #0x81fc2e4
 *   0x082921d0  ldr r0, [pc, #0x6c]
 *   0x082921d2  add r2, sp, #8
 *   0x082921d4  movs r1, #0
 *   0x082921d6  b #0x8291fe2
 *   0x082921d8  cbnz r3, #0x82921e4
 *   0x082921da  mov r1, r6
 *   0x082921dc  mov r0, r4
 *   0x082921de  bl #0x82934ac
 *   0x082921e2  b #0x8291fe6
 *   0x082921e4  cmp r3, #0x30
 *   0x082921e6  bne #0x82921f2
 *   0x082921e8  mov r1, r6
 *   0x082921ea  mov r0, r4
 *   0x082921ec  bl #0x8291e18
 *   0x082921f0  b #0x8291fe6
 *   0x082921f2  cmp r3, #0x31
 *   0x082921f4  bne.w #0x8291fe6
 *   0x082921f8  mov r1, r6
 *   0x082921fa  mov r0, r4
 *   0x082921fc  bl #0x8291ed0
 *   0x08292200  b #0x8291fe6
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08279ea2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08279f18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a028(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a060(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281c04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828298c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283d60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082914a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082914b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082917a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082917d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082917ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08291984(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08291e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08291ed0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08292a30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082934ac(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08291f68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08291f68;
L08291f68:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r3;
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r10 = r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r5 = r1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 = 0x0603275Bu;
    r4 = r0;
    r9 = r2;
    r0 = 0x0830F7E3u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08291fe6;
L08291f8c:
    switch (r3) {
    case 0: goto L0829206c;
    case 1: goto L08291f98;
    case 2: goto L08292088;
    case 3: goto L082920f6;
    case 4: goto L08291fe6;
    case 5: goto L08291fe6;
    case 6: goto L08291fe6;
    case 7: goto L082920ca;
    default: return r0; }
L08291f98:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    if (r3 != 0) goto L08291fee;
L08291f9c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x00000007u) | ((r2 << 0) & 0x00000007u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint8_t)r3;
L08291faa:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r2 = (r3 >> 3) & 0x0000001Fu;
    r2 = (r2 & 0x0000001Bu);
    r3 = (r3 & ~0x000000F8u) | ((r2 << 3) & 0x000000F8u);
    r6 = r4 + 0x00000048u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint8_t)r3;
    r0 = r6;
    r0 = ext_082917a8(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08292062;
L08291fce:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r3 &= ~0x00000007u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 164)) = (uint8_t)r3;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    if (r1 == 0) goto L08292010;
L08291fde:
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
L08291fe0:
    r0 = 0x38000020u;
L08291fe2:
    r0 = ext_081fd558(r0, r1, r2, r3);
L08291fe6:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L08291fee:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08291faa;
L08291ff2:
    r0 = r4;
    r0 = ext_0827a028(r0, r1, r2, r3);
    r1 = 0x08292341u;
    r0 = ext_08283d60(r0, r1, r2, r3);
    r3 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08291faa;
L08292004:
    r1 = 0x060339E1u;
    r0 = 0x0830F7E3u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    goto L08291faa;
L08292010:
    r0 = r4;
    r0 = ext_0827a028(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r7 = r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r0 = 0x38000003u;
    r0 = ext_081fd558(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = r6;
    r0 = ext_082914b8(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L08292044;
L08292030:
    r2 = 0x0832DFC7u;
    r1 = r4;
    r3 = 0x00000250u;
    r0 = 0x0000000Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828298c(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r1 = r5;
    goto L08291fe0;
L08292044:
    r0 = r6;
    r0 = ext_082914a8(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08291fe6;
L08292050:
    r3 = 0x03FFFFF9u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08291fe6;
L08292056:
    r0 = r6;
    r0 = ext_08279ea2(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r1 = r4;
    goto L08291fe0;
L08292062:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r0 = 0x38000000u;
    goto L08291fe2;
L0829206c:
    if (r4 != 0) goto L08292076;
L0829206e:
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08279f18(r0, r1, r2, r3);
L08292076:
    r0 = r4;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    r0 = ext_0827a028(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x38000001u;
    goto L08291fe2;
L08292088:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r1 = 0x0603275Bu;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r3 = sh_lsr(r3, 0x00000003u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0830F7E3u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r1 = sh_lsl(r3, 0x0000001Au);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r3 >> (0x00000003u & 0xFFu);
    if (!fN) goto L082920c2;
L082920a8:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 66));
    r2 = (r2 & 0x0000001Bu);
    r3 = (r3 & ~0x000000F8u) | ((r2 << 3) & 0x000000F8u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint8_t)r3;
    r1 = (r1 & 0x0000000Fu);
    r0 = r4;
    r0 = ext_08291984(r0, r1, r2, r3);
L082920c2:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = 0x38000002u;
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    goto L08291fe2;
L082920ca:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r3 = sh_lsl(r3, 0x0000001Bu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08291fe6;
L082920d2:
    r0 = r4 + 0x00000038u;
    r0 = ext_08281c04(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r2 = (r3 >> 3) & 0x0000001Fu;
    r2 = (r2 & 0x0000001Du);
    r3 = (r3 & ~0x000000F8u) | ((r2 << 3) & 0x000000F8u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint8_t)r3;
    r0 = r4;
    r0 = ext_08279ea2(r0, r1, r2, r3);
    goto L08291fe6;
L082920f6:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 6));
    r6 = r7 + r8;
    { int64_t _d = (int64_t)(r9) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000001u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    r2 = r9;
    r0 = r5;
    if (!fZ) goto L0829219a;
L0829210c:
    r0 = ext_082917ec(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L0829211e;
L08292114:
    r1 = 0x0603399Du;
L08292116:
    r0 = 0x0830F7E3u;
    r0 = ext_081fc33c(r0, r1, r2, r3);
    goto L08291fe6;
L0829211e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    { int64_t _d = (int64_t)(r3) - (0x0000007Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000007Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08292188;
L08292124:
    r1 = r10;
    r0 = r4;
    r0 = ext_08291984(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r8));
    r0 = ext_082917d0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    r3 = (r3 >> 0) & 0x0000007Fu;
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    r5 = r0;
    r3 = (r3 >> 7) & 0x00000001u;
    r0 = r4;
    *(volatile uint8_t *)((_frame + 989)) = (uint8_t)r3;
    r0 = ext_0827a060(r0, r1, r2, r3);
    r4 = sh_lsl(r0, 0x00000010u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    r4 = (r4 & 0x00FF0000u);
    r0 = (r0 & 0x0000007Fu);
    r4 = (r4 | sh_lsl(r0, 8u));
    r4 = (r4 | 0x39000000u);
    r4 = (r4 | 0x0000007Cu);
    r0 = r4;
    r0 = ext_08282b50(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r8));
    r1 = 0x06033BD4u;
    r0 = 0x0830F7E3u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = 0x38000004u;
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r1 = r5;
    goto L08291fe2;
L08292188:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08291fe6;
L0829218e:
    r2 = r10;
    r1 = r6;
    r0 = r4;
    r0 = ext_08292a30(r0, r1, r2, r3);
    goto L08291fe6;
L0829219a:
    r0 = ext_082917ec(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L082921a6;
L082921a2:
    r1 = 0x06033959u;
    goto L08292116;
L082921a6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    { int64_t _d = (int64_t)(r3) - (0x0000007Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000007Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082921d8;
L082921ac:
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    r1 = 0x06033B89u;
    r0 = 0x0830F7E3u;
    r2 = (r3 >> 0) & 0x0000007Fu;
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    r2 = (r2 >> 7) & 0x00000001u;
    *(volatile uint8_t *)((_frame + 989)) = (uint8_t)r2;
    r3 = (r3 & 0x0000007Fu);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = 0x38000010u;
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08291fe2;
L082921d8:
    if (r3 != 0) goto L082921e4;
L082921da:
    r1 = r6;
    r0 = r4;
    r0 = ext_082934ac(r0, r1, r2, r3);
    goto L08291fe6;
L082921e4:
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082921f2;
L082921e8:
    r1 = r6;
    r0 = r4;
    r0 = ext_08291e18(r0, r1, r2, r3);
    goto L08291fe6;
L082921f2:
    { int64_t _d = (int64_t)(r3) - (0x00000031u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000031u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08291fe6;
L082921f8:
    r1 = r6;
    r0 = r4;
    r0 = ext_08291ed0(r0, r1, r2, r3);
    goto L08291fe6;
    return r0;
}
