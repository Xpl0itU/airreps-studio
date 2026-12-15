/*
 * func_082df6c8 — S865 CM4 image, flash 0x082DF6C8, 664 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082df6c8  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082df6cc  ldr r6, [pc, #0x290]
 *   0x082df6ce  ldrh r5, [r0]
 *   0x082df6d0  ldr r3, [pc, #0x290]
 *   0x082df6d2  ldr.w sb, [pc, #0x2c0]
 *   0x082df6d6  ldr.w r4, [r6, #0x22c]
 *   0x082df6da  mov.w fp, #0
 *   0x082df6de  mov.w r2, #-1
 *   0x082df6e2  sub sp, #0x14
 *   0x082df6e4  add r5, r0
 *   0x082df6e6  str r2, [r3]
 *   0x082df6e8  sub.w sl, sb, #0x450
 *   0x082df6ec  mov r8, fp
 *   0x082df6ee  mov r7, fp
 *   0x082df6f0  cmp sl, sb
 *   0x082df6f2  bne #0x82df772
 *   0x082df6f4  ldr.w sb, [pc, #0x268]
 *   0x082df6f8  ldr.w fp, [pc, #0x280]
 *   0x082df6fc  mov.w sl, #0
 *   0x082df700  cmp.w sl, #5
 *   0x082df704  bne.w #0x82df846
 *   0x082df708  movs r2, #0
 *   0x082df70a  ldrb.w r3, [r6, #0x297]
 *   0x082df70e  cmp r3, #0
 *   0x082df710  beq.w #0x82df8b0
 *   0x082df714  bl #0x82d5d0c
 *   0x082df718  movs r1, #2
 *   0x082df71a  mov r0, r4
 *   0x082df71c  bl #0x82dabb8
 *   0x082df720  ldr r0, [r5, #4]
 *   0x082df722  bl #0x8309150
 *   0x082df726  ldr.w r3, [r4, #0x11c]
 *   0x082df72a  cbz r3, #0x82df754
 *   0x082df72c  movs r2, #0
 *   0x082df72e  ldr r1, [pc, #0x238]
 *   0x082df730  mov r0, r2
 *   0x082df732  bl #0x81fd344
 *   0x082df736  ldr r2, [pc, #0x234]
 *   0x082df738  ldr.w r0, [r4, #0x11c]
 *   0x082df73c  ldr r3, [r2]
 *   0x082df73e  subs r3, #1
 *   0x082df740  str r3, [r2]
 *   0x082df742  bl #0x830a070
 *   0x082df746  ldr.w r0, [r4, #0x11c]
 *   0x082df74a  bl #0x8309150
 *   0x082df74e  movs r3, #0
 *   0x082df750  str.w r3, [r4, #0x11c]
 *   0x082df754  ldr.w r0, [r4, #0x138]
 *   0x082df758  cbz r0, #0x82df76c
 *   0x082df75a  bl #0x830a070
 *   0x082df75e  ldr.w r0, [r4, #0x138]
 *   0x082df762  bl #0x8309150
 *   0x082df766  movs r3, #0
 *   0x082df768  str.w r3, [r4, #0x138]
 *   0x082df76c  add sp, #0x14
 *   0x082df76e  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082df772  ldrb.w r2, [sl, #9]
 *   0x082df776  cmp r2, #8
 *   0x082df778  beq #0x82df77e
 *   0x082df77a  cmp r2, #1
 *   0x082df77c  bne #0x82df83a
 *   0x082df77e  ldrb.w r0, [sl, #8]
 *   0x082df782  ldrb r2, [r5, #0xe]
 *   0x082df784  cmp r2, r0
 *   0x082df786  beq #0x82df83a
 *   0x082df788  ldrb r2, [r5, #0xf]
 *   0x082df78a  cmp r2, r0
 *   0x082df78c  beq #0x82df83a
 *   0x082df78e  ldrb r2, [r5, #0x10]
 *   0x082df790  cmp r2, r0
 *   0x082df792  beq #0x82df83a
 *   0x082df794  add.w r1, fp, #1
 *   0x082df798  uxtb.w fp, r1
 *   0x082df79c  cmp.w fp, #1
 *   0x082df7a0  bls #0x82df806
 *   0x082df7a2  movs r1, #2
 *   0x082df7a4  mov r0, r4
 *   0x082df7a6  bl #0x82dabb8
 *   0x082df7aa  ldr r0, [r5, #4]
 *   0x082df7ac  bl #0x8309150
 *   0x082df7b0  ldr.w r3, [r4, #0x11c]
 *   0x082df7b4  cbz r3, #0x82df7de
 *   0x082df7b6  movs r2, #0
 *   0x082df7b8  ldr r1, [pc, #0x1b4]
 *   0x082df7ba  mov r0, r2
 *   0x082df7bc  bl #0x81fd344
 *   0x082df7c0  ldr r2, [pc, #0x1a8]
 *   0x082df7c2  ldr.w r0, [r4, #0x11c]
 *   0x082df7c6  ldr r3, [r2]
 *   0x082df7c8  subs r3, #1
 *   0x082df7ca  str r3, [r2]
 *   0x082df7cc  bl #0x830a070
 *   0x082df7d0  ldr.w r0, [r4, #0x11c]
 *   0x082df7d4  bl #0x8309150
 *   0x082df7d8  movs r3, #0
 *   0x082df7da  str.w r3, [r4, #0x11c]
 *   0x082df7de  ldr.w r0, [r4, #0x138]
 *   0x082df7e2  cbz r0, #0x82df7f6
 *   0x082df7e4  bl #0x830a070
 *   0x082df7e8  ldr.w r0, [r4, #0x138]
 *   0x082df7ec  bl #0x8309150
 *   0x082df7f0  movs r3, #0
 *   0x082df7f2  str.w r3, [r4, #0x138]
 *   0x082df7f6  ldr r1, [pc, #0x17c]
 *   0x082df7f8  movs r2, #0
 *   0x082df7fa  movs r0, #1
 *   0x082df7fc  add sp, #0x14
 *   0x082df7fe  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082df802  b.w #0x81fd344
 *   0x082df806  ldrb.w r7, [sl, #0xb7]
 *   0x082df80a  ldr r3, [pc, #0x16c]
 *   0x082df80c  add.w r0, r0, r0, lsl #1
 *   0x082df810  clz r7, r7
 *   0x082df814  add.w r0, r3, r0, lsl #2
 *   0x082df818  lsrs r7, r7, #5
 *   0x082df81a  bl #0x8309530
 *   0x082df81e  cbnz r0, #0x82df840
 *   0x082df820  ldrb.w r0, [sl, #8]
 *   0x082df824  ldr r3, [pc, #0x154]
 *   0x082df826  add.w r0, r0, r0, lsl #1
 *   0x082df82a  add.w r0, r3, r0, lsl #2
 *   0x082df82e  bl #0x8309530
 *   0x082df832  cmp r0, #0
 *   0x082df834  it ne
 *   0x082df836  mov.w r8, #1
 *   0x082df83a  add.w sl, sl, #0x170
 *   0x082df83e  b #0x82df6f0
 *   0x082df840  mov.w r8, #1
 *   0x082df844  b #0x82df83a
 *   0x082df846  ldrb.w r2, [sb, #0x57b]
 *   0x082df84a  tst.w r2, #5
 *   0x082df84e  beq #0x82df896
 *   0x082df850  ldr.w r2, [sb, #0x674]
 *   0x082df854  ldrb.w r0, [sb, #0x578]
 *   0x082df858  cbz r2, #0x82df870
 *   0x082df85a  mov.w r2, #0x1b4
 *   0x082df85e  mla r3, r2, sl, r6
 *   0x082df862  ldrb r2, [r4]
 *   0x082df864  ldrb.w r3, [r3, #0x578]
 *   0x082df868  cmp r2, r3
 *   0x082df86a  bne #0x82df8a0
 *   0x082df86c  movs r2, #1
 *   0x082df86e  b #0x82df70a
 *   0x082df870  ldr r3, [pc, #0x104]
 *   0x082df872  add.w r0, r0, r0, lsl #1
 *   0x082df876  add.w r0, r3, r0, lsl #2
 *   0x082df87a  bl #0x8309530
 *   0x082df87e  cmp r0, #0
 *   0x082df880  bne #0x82df85a
 *   0x082df882  ldrb.w r0, [sb, #0x578]
 *   0x082df886  add.w r0, r0, r0, lsl #1
 *   0x082df88a  add.w r0, fp, r0, lsl #2
 *   0x082df88e  bl #0x8309530
 *   0x082df892  cmp r0, #0
 *   0x082df894  bne #0x82df85a
 *   0x082df896  add.w sl, sl, #1
 *   0x082df89a  add.w sb, sb, #0x1b4
 *   0x082df89e  b #0x82df700
 *   0x082df8a0  movw r3, #0x100e
 *   0x082df8a4  ldrb r3, [r6, r3]
 *   0x082df8a6  cmp r3, #0
 *   0x082df8a8  beq #0x82df86c
 *   0x082df8aa  bl #0x82d5cdc
 *   0x082df8ae  b #0x82df86c
 *   0x082df8b0  ldr r3, [pc, #0xcc]
 *   0x082df8b2  orr.w r7, r7, r8
 *   0x082df8b6  ldrb.w r8, [r3]
 *   0x082df8ba  orr.w r7, r8, r7
 *   0x082df8be  orrs r2, r7
 *   0x082df8c0  ands r7, r2, #0xff
 *   0x082df8c4  beq #0x82df8ca
 *   0x082df8c6  movs r1, #1
 *   0x082df8c8  b #0x82df71a
 *   0x082df8ca  bl #0x82d5d0c
 *   0x082df8ce  ldr.w r3, [r4, #0x11c]
 *   0x082df8d2  cbz r3, #0x82df8fa
 *   0x082df8d4  ldr r1, [pc, #0xac]
 *   0x082df8d6  mov r2, r7
 *   0x082df8d8  mov r0, r7
 *   0x082df8da  bl #0x81fd344
 *   0x082df8de  ldr r2, [pc, #0x8c]
 *   0x082df8e0  ldr.w r0, [r4, #0x11c]
 *   0x082df8e4  ldr r3, [r2]
 *   0x082df8e6  subs r3, #1
 *   0x082df8e8  str r3, [r2]
 *   0x082df8ea  bl #0x830a070
 *   0x082df8ee  ldr.w r0, [r4, #0x11c]
 *   0x082df8f2  bl #0x8309150
 *   0x082df8f6  str.w r7, [r4, #0x11c]
 *   0x082df8fa  ldr.w r3, [r4, #0x138]
 *   0x082df8fe  cbz r3, #0x82df934
 *   0x082df900  ldr r1, [pc, #0x84]
 *   0x082df902  str r3, [sp, #0xc]
 *   0x082df904  ldrb r2, [r1]
 *   0x082df906  mov r0, r3
 *   0x082df908  subs r2, #1
 *   0x082df90a  strb r2, [r1]
 *   0x082df90c  bl #0x8309170
 *   0x082df910  ldr r3, [sp, #0xc]
 *   0x082df912  ldr r1, [pc, #0x78]
 *   0x082df914  str r0, [sp]
 *   0x082df916  movs r2, #2
 *   0x082df918  movs r0, #1
 *   0x082df91a  bl #0x81fd344
 *   0x082df91e  ldr.w r0, [r4, #0x138]
 *   0x082df922  bl #0x830a070
 *   0x082df926  ldr.w r0, [r4, #0x138]
 *   0x082df92a  bl #0x8309150
 *   0x082df92e  movs r3, #0
 *   0x082df930  str.w r3, [r4, #0x138]
 *   0x082df934  ldr r3, [r5, #4]
 *   0x082df936  str.w r3, [r6, #0x2f8]
 *   0x082df93a  ldr r0, [pc, #0x54]
 *   0x082df93c  movs r3, #1
 *   0x082df93e  movs r2, #6
 *   0x082df940  add.w r1, r5, #8
 *   0x082df944  strb.w r3, [r6, #0x304]
 *   0x082df948  bl #0x8309de0
 *   0x082df94c  ldrb r3, [r5, #0xe]
 *   0x082df94e  strb.w r3, [r6, #0x319]
 *   0x082df952  ldrb r3, [r5, #0xf]
 *   0x082df954  strb.w r3, [r6, #0x31a]
 *   0x082df958  ldrb r3, [r5, #0x10]
 *   0x082df95a  strb.w r3, [r6, #0x31b]
 *   0x082df95e  b #0x82df726
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d5cdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d5d0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082dabb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309170(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309530(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a070(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082df6c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082df6c8;
L082df6c8:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x04025B98u;
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = 0x14208B84u;
    r9 = 0x0402864Cu;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 556));
    r11 = 0x00000000u;
    r2 = 0xFFFFFFFFu;
    r5 = r5 + r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r10 = r9 - 0x00000450u;
    r8 = r11;
    r7 = r11;
L082df6f0:
    { int64_t _d = (int64_t)(r10) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r9)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082df772;
L082df6f4:
    r9 = 0x04025B98u;
    r11 = 0x14245DACu;
    r10 = 0x00000000u;
L082df700:
    { int64_t _d = (int64_t)(r10) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000005u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082df846;
L082df708:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082df70a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 663));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082df8b0;
L082df714:
    r0 = ext_082d5d0c(r0, r1, r2, r3);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082df71a:
    r0 = r4;
    r0 = ext_082dabb8(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_08309150(r0, r1, r2, r3);
L082df726:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    if (r3 == 0) goto L082df754;
L082df72c:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060D0F22u;
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = 0x14242F4Cu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r0 = ext_0830a070(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284)) = (uint32_t)r3;
L082df754:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 312));
    if (r0 == 0) goto L082df76c;
L082df75a:
    r0 = ext_0830a070(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 312));
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 312)) = (uint32_t)r3;
L082df76c:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082df772:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 9));
    { int64_t _d = (int64_t)(r2) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000008u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082df77e;
L082df77a:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082df83a;
L082df77e:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 8));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082df83a;
L082df788:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15));
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082df83a;
L082df78e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082df83a;
L082df794:
    r1 = r11 + 0x00000001u;
    r11 = r1 & 0xFFu;
    { int64_t _d = (int64_t)(r11) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000001u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082df806;
L082df7a2:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_082dabb8(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    if (r3 == 0) goto L082df7de;
L082df7b6:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060D0DD6u;
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = 0x14242F4Cu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r0 = ext_0830a070(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284)) = (uint32_t)r3;
L082df7de:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 312));
    if (r0 == 0) goto L082df7f6;
L082df7e4:
    r0 = ext_0830a070(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 312));
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 312)) = (uint32_t)r3;
L082df7f6:
    r1 = 0x060D0E27u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_081fd344(r0, r1, r2, r3);
L082df806:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 183));
    r3 = 0x14245D34u;
    r0 = r0 + sh_lsl(r0, 1u);
    r7 = r7 ? (uint32_t)__builtin_clz(r7) : 32u;
    r0 = r3 + sh_lsl(r0, 2u);
    r7 = sh_lsr(r7, 0x00000005u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_08309530(r0, r1, r2, r3);
    if (r0 != 0) goto L082df840;
L082df820:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 8));
    r3 = 0x14245DACu;
    r0 = r0 + sh_lsl(r0, 1u);
    r0 = r3 + sh_lsl(r0, 2u);
    r0 = ext_08309530(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r8 = 0x00000001u;
    }
L082df83a:
    r10 = r10 + 0x00000170u;
    goto L082df6f0;
L082df840:
    r8 = 0x00000001u;
    goto L082df83a;
L082df846:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1403));
    _res = (r2 & 0x00000005u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082df896;
L082df850:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 1652));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1400));
    if (r2 == 0) goto L082df870;
L082df85a:
    r2 = 0x000001B4u;
    r3 = r2 * r10 + r6;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1400));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082df8a0;
L082df86c:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082df70a;
L082df870:
    r3 = 0x14245D34u;
    r0 = r0 + sh_lsl(r0, 1u);
    r0 = r3 + sh_lsl(r0, 2u);
    r0 = ext_08309530(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082df85a;
L082df882:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1400));
    r0 = r0 + sh_lsl(r0, 1u);
    r0 = r11 + sh_lsl(r0, 2u);
    r0 = ext_08309530(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082df85a;
L082df896:
    r10 = r10 + 0x00000001u;
    r9 = r9 + 0x000001B4u;
    goto L082df700;
L082df8a0:
    r3 = 0x100Eu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r3));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082df86c;
L082df8aa:
    r0 = ext_082d5cdc(r0, r1, r2, r3);
    goto L082df86c;
L082df8b0:
    r3 = 0x14246011u;
    r7 = (r7 | r8);
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r7 = (r8 | r7);
    r2 = (r2 | r7);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = (r2 & 0x000000FFu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082df8ca;
L082df8c6:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082df71a;
L082df8ca:
    r0 = ext_082d5d0c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    if (r3 == 0) goto L082df8fa;
L082df8d4:
    r1 = 0x060D0E7Cu;
    r2 = r7;
    r0 = r7;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = 0x14242F4Cu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r0 = ext_0830a070(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r0 = ext_08309150(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284)) = (uint32_t)r7;
L082df8fa:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 312));
    if (r3 == 0) goto L082df934;
L082df900:
    r1 = 0x14246012u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r0 = r3;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r2;
    r0 = ext_08309170(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
    r1 = 0x060D0ECEu;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 312));
    r0 = ext_0830a070(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 312));
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 312)) = (uint32_t)r3;
L082df934:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 760)) = (uint32_t)r3;
    r0 = 0x04025E9Du;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x00000008u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 772)) = (uint8_t)r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 793)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 794)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 795)) = (uint8_t)r3;
    goto L082df726;
    return r0;
}
