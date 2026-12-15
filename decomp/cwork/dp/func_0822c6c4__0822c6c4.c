/*
 * func_0822c6c4 — S865 CM4 image, flash 0x0822C6C4, 624 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0822c6c4  push.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x0822c6c8  movs r5, #0
 *   0x0822c6ca  sub sp, #0x124
 *   0x0822c6cc  movs r2, #0xfc
 *   0x0822c6ce  mov r1, r5
 *   0x0822c6d0  mov r7, r0
 *   0x0822c6d2  add r0, sp, #0x24
 *   0x0822c6d4  str r5, [sp, #0x20]
 *   0x0822c6d6  bl #0x82665c0
 *   0x0822c6da  mov.w r0, #0x408
 *   0x0822c6de  bl #0x822adc0
 *   0x0822c6e2  ldr r1, [r7]
 *   0x0822c6e4  ldr r6, [pc, #0x24c]
 *   0x0822c6e6  mov r4, r0
 *   0x0822c6e8  movs r2, #0xff
 *   0x0822c6ea  add r0, sp, #0x20
 *   0x0822c6ec  bl #0x8306458
 *   0x0822c6f0  ldr r0, [r7]
 *   0x0822c6f2  bl #0x81cb184
 *   0x0822c6f6  uxtb r2, r5
 *   0x0822c6f8  cmp r0, r2
 *   0x0822c6fa  bhi #0x822c720
 *   0x0822c6fc  movs r6, #0
 *   0x0822c6fe  str.w r6, [r4, #0x404]
 *   0x0822c702  ldrb r5, [r7, #0x10]
 *   0x0822c704  cmp r5, #2
 *   0x0822c706  beq #0x822c738
 *   0x0822c708  cmp r5, #3
 *   0x0822c70a  bne.w #0x822c928
 *   0x0822c70e  ldr r0, [pc, #0x228]
 *   0x0822c710  bl #0x81cb184
 *   0x0822c714  ldr r1, [pc, #0x220]
 *   0x0822c716  adds r2, r0, #1
 *   0x0822c718  mov r0, r4
 *   0x0822c71a  bl #0x8306458
 *   0x0822c71e  b #0x822c814
 *   0x0822c720  add r3, sp, #0x20
 *   0x0822c722  adds r5, #1
 *   0x0822c724  ldrb r3, [r3, r2]
 *   0x0822c726  ldrb r1, [r3, r6]
 *   0x0822c728  and r1, r1, #3
 *   0x0822c72c  cmp r1, #2
 *   0x0822c72e  add r1, sp, #0x20
 *   0x0822c730  it eq
 *   0x0822c732  subs r3, #0x20
 *   0x0822c734  strb r3, [r1, r2]
 *   0x0822c736  b #0x822c6f0
 *   0x0822c738  ldr r0, [pc, #0x200]
 *   0x0822c73a  bl #0x81cb184
 *   0x0822c73e  ldr r1, [pc, #0x1fc]
 *   0x0822c740  mov r2, r0
 *   0x0822c742  add r0, sp, #0x20
 *   0x0822c744  bl #0x8306434
 *   0x0822c748  cmp r0, #0
 *   0x0822c74a  beq #0x822c832
 *   0x0822c74c  ldr r0, [pc, #0x1f0]
 *   0x0822c74e  bl #0x81cb184
 *   0x0822c752  ldr r1, [pc, #0x1ec]
 *   0x0822c754  mov r2, r0
 *   0x0822c756  add r0, sp, #0x20
 *   0x0822c758  bl #0x8306434
 *   0x0822c75c  cmp r0, #0
 *   0x0822c75e  beq #0x822c85e
 *   0x0822c760  ldr r0, [pc, #0x1e0]
 *   0x0822c762  bl #0x81cb184
 *   0x0822c766  ldr r1, [pc, #0x1dc]
 *   0x0822c768  mov r2, r0
 *   0x0822c76a  add r0, sp, #0x20
 *   0x0822c76c  bl #0x8306434
 *   0x0822c770  cmp r0, #0
 *   0x0822c772  beq #0x822c836
 *   0x0822c774  ldr r0, [pc, #0x1d0]
 *   0x0822c776  bl #0x81cb184
 *   0x0822c77a  ldr r1, [pc, #0x1cc]
 *   0x0822c77c  mov r2, r0
 *   0x0822c77e  add r0, sp, #0x20
 *   0x0822c780  bl #0x8306434
 *   0x0822c784  cmp r0, #0
 *   0x0822c786  beq.w #0x822c8fc
 *   0x0822c78a  ldr r0, [pc, #0x1c0]
 *   0x0822c78c  bl #0x81cb184
 *   0x0822c790  ldr r1, [pc, #0x1b8]
 *   0x0822c792  mov r2, r0
 *   0x0822c794  add r0, sp, #0x20
 *   0x0822c796  bl #0x8306434
 *   0x0822c79a  cmp r0, #0
 *   0x0822c79c  beq #0x822c83a
 *   0x0822c79e  ldr r0, [pc, #0x1b0]
 *   0x0822c7a0  bl #0x81cb184
 *   0x0822c7a4  ldr r1, [pc, #0x1a8]
 *   0x0822c7a6  mov r2, r0
 *   0x0822c7a8  add r0, sp, #0x20
 *   0x0822c7aa  bl #0x8306434
 *   0x0822c7ae  cmp r0, #0
 *   0x0822c7b0  beq.w #0x822c900
 *   0x0822c7b4  ldr r0, [pc, #0x19c]
 *   0x0822c7b6  bl #0x81cb184
 *   0x0822c7ba  ldr r1, [pc, #0x198]
 *   0x0822c7bc  adds r2, r0, #1
 *   0x0822c7be  mov r0, r4
 *   0x0822c7c0  bl #0x8306458
 *   0x0822c7c4  mov r0, r4
 *   0x0822c7c6  bl #0x81cb184
 *   0x0822c7ca  strh.w r0, [r4, #0x400]
 *   0x0822c7ce  movs r1, #0x2c
 *   0x0822c7d0  add r0, sp, #0x20
 *   0x0822c7d2  bl #0x83063e4
 *   0x0822c7d6  movs r2, #0
 *   0x0822c7d8  mov r1, r2
 *   0x0822c7da  adds r0, #1
 *   0x0822c7dc  bl #0x8306788
 *   0x0822c7e0  mov r5, r0
 *   0x0822c7e2  cbnz r6, #0x822c83e
 *   0x0822c7e4  ldrb r1, [r0]
 *   0x0822c7e6  ldrb r0, [r0, #1]
 *   0x0822c7e8  ldrb r3, [r5, #2]
 *   0x0822c7ea  ldrb r2, [r5, #3]
 *   0x0822c7ec  lsls r3, r3, #0x10
 *   0x0822c7ee  orr.w r3, r3, r0, lsl #8
 *   0x0822c7f2  orrs r3, r1
 *   0x0822c7f4  orr.w r3, r3, r2, lsl #24
 *   0x0822c7f8  ldr r2, [pc, #0x15c]
 *   0x0822c7fa  str r3, [sp]
 *   0x0822c7fc  mov r3, r5
 *   0x0822c7fe  mov.w r1, #0x400
 *   0x0822c802  mov r0, r4
 *   0x0822c804  bl #0x83062e0
 *   0x0822c808  ldr.w r3, [r4, #0x404]
 *   0x0822c80c  orr r3, r3, #0x40
 *   0x0822c810  str.w r3, [r4, #0x404]
 *   0x0822c814  mov r0, r4
 *   0x0822c816  bl #0x81cb184
 *   0x0822c81a  strh.w r0, [r4, #0x400]
 *   0x0822c81e  mov r0, r4
 *   0x0822c820  bl #0x822b1f4
 *   0x0822c824  mov r0, r4
 *   0x0822c826  bl #0x822adda
 *   0x0822c82a  movs r0, #0
 *   0x0822c82c  add sp, #0x124
 *   0x0822c82e  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x0822c832  mov r6, r0
 *   0x0822c834  b #0x822c7ce
 *   0x0822c836  mov r6, r5
 *   0x0822c838  b #0x822c7ce
 *   0x0822c83a  movs r6, #5
 *   0x0822c83c  b #0x822c7ce
 *   0x0822c83e  cmp r6, #2
 *   0x0822c840  bne #0x822c850
 *   0x0822c842  uxth r0, r0
 *   0x0822c844  bl #0x830a130
 *   0x0822c848  ldr r2, [pc, #0x110]
 *   0x0822c84a  str r0, [sp]
 *   0x0822c84c  mov r3, r5
 *   0x0822c84e  b #0x822c7fe
 *   0x0822c850  cmp r6, #5
 *   0x0822c852  bne #0x822c808
 *   0x0822c854  ldr r3, [r0]
 *   0x0822c856  str r3, [sp]
 *   0x0822c858  ldr r2, [pc, #0x104]
 *   0x0822c85a  mov r3, r0
 *   0x0822c85c  b #0x822c7fe
 *   0x0822c85e  movs r7, #1
 *   0x0822c860  and r3, r7, #5
 *   0x0822c864  cmp r3, #1
 *   0x0822c866  beq #0x822c86c
 *   0x0822c868  cmp r7, #6
 *   0x0822c86a  bne #0x822c81e
 *   0x0822c86c  movs r2, #0x10
 *   0x0822c86e  mov.w r8, #0
 *   0x0822c872  add.w r0, sp, r2
 *   0x0822c876  mov r1, r8
 *   0x0822c878  str.w r8, [sp, #0xc]
 *   0x0822c87c  bl #0x82665c0
 *   0x0822c880  movs r1, #0x2c
 *   0x0822c882  add r0, sp, #0x20
 *   0x0822c884  bl #0x83063e4
 *   0x0822c888  adds r5, r0, #1
 *   0x0822c88a  movs r1, #0x2c
 *   0x0822c88c  mov r0, r5
 *   0x0822c88e  bl #0x83063e4
 *   0x0822c892  mov r6, r0
 *   0x0822c894  mov r0, r5
 *   0x0822c896  bl #0x81cb184
 *   0x0822c89a  mov sb, r0
 *   0x0822c89c  mov r0, r6
 *   0x0822c89e  bl #0x81cb184
 *   0x0822c8a2  sub.w r0, sb, r0
 *   0x0822c8a6  cmp r0, #0x13
 *   0x0822c8a8  bhi #0x822c928
 *   0x0822c8aa  mov r0, r5
 *   0x0822c8ac  bl #0x81cb184
 *   0x0822c8b0  mov sb, r0
 *   0x0822c8b2  mov r0, r6
 *   0x0822c8b4  bl #0x81cb184
 *   0x0822c8b8  mov r1, r5
 *   0x0822c8ba  sub.w r2, sb, r0
 *   0x0822c8be  add r0, sp, #0xc
 *   0x0822c8c0  bl #0x8309de0
 *   0x0822c8c4  mov r2, r8
 *   0x0822c8c6  mov r1, r8
 *   0x0822c8c8  mov r0, r5
 *   0x0822c8ca  bl #0x8306788
 *   0x0822c8ce  mov r2, r8
 *   0x0822c8d0  mov r5, r0
 *   0x0822c8d2  mov r1, r8
 *   0x0822c8d4  adds r0, r6, #1
 *   0x0822c8d6  bl #0x8306788
 *   0x0822c8da  cmp r7, #1
 *   0x0822c8dc  mov r6, r0
 *   0x0822c8de  bne #0x822c904
 *   0x0822c8e0  uxtb r3, r0
 *   0x0822c8e2  strb r3, [r5]
 *   0x0822c8e4  ubfx r3, r0, #8, #8
 *   0x0822c8e8  strb r3, [r5, #1]
 *   0x0822c8ea  ubfx r3, r0, #0x10, #8
 *   0x0822c8ee  strb r3, [r5, #2]
 *   0x0822c8f0  lsrs r3, r0, #0x18
 *   0x0822c8f2  strb r3, [r5, #3]
 *   0x0822c8f4  ldr r2, [pc, #0x6c]
 *   0x0822c8f6  str r0, [sp]
 *   0x0822c8f8  adds r3, r5, #4
 *   0x0822c8fa  b #0x822c7fe
 *   0x0822c8fc  movs r7, #3
 *   0x0822c8fe  b #0x822c860
 *   0x0822c900  movs r7, #6
 *   0x0822c902  b #0x822c860
 *   0x0822c904  cmp r7, #3
 *   0x0822c906  bne #0x822c918
 *   0x0822c908  uxtb r1, r0
 *   0x0822c90a  uxth r0, r5
 *   0x0822c90c  bl #0x8309c10
 *   0x0822c910  ldr r2, [pc, #0x54]
 *   0x0822c912  str r6, [sp]
 *   0x0822c914  mov r3, r5
 *   0x0822c916  b #0x822c7fe
 *   0x0822c918  cmp r7, #6
 *   0x0822c91a  bne.w #0x822c808
 *   0x0822c91e  str r0, [r5]
 *   0x0822c920  ldr r2, [pc, #0x48]
 *   0x0822c922  str r0, [sp]
 *   0x0822c924  mov r3, r5
 *   0x0822c926  b #0x822c7fe
 *   0x0822c928  ldr r0, [pc, #0x28]
 *   0x0822c92a  bl #0x81cb184
 *   0x0822c92e  ldr r1, [pc, #0x24]
 *   0x0822c930  adds r2, r0, #1
 *   0x0822c932  b #0x822c718
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822adc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822adda(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822b1f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083063e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306434(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306458(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306788(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309c10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a130(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0822c6c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0822c6c4;
L0822c6c4:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x000000FCu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r7 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 704) + 0x00000024u;
    *(volatile uint32_t *)((_frame + 736)) = (uint32_t)r5;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = 0x00000408u;
    r0 = ext_0822adc0(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r6 = 0x08338561u;
    r4 = r0;
    r2 = 0x000000FFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 704) + 0x00000020u;
    r0 = ext_08306458(r0, r1, r2, r3);
L0822c6f0:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = r5 & 0xFFu;
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0822c720;
L0822c6fc:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r6;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 16));
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822c738;
L0822c708:
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822c928;
L0822c70e:
    r0 = 0x08311E2Au;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x08311E2Au;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
L0822c718:
    r0 = r4;
    r0 = ext_08306458(r0, r1, r2, r3);
    goto L0822c814;
L0822c720:
    r3 = (uint32_t)(uintptr_t)(_frame + 704) + 0x00000020u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r2));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r6));
    r1 = (r1 & 0x00000003u);
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 704) + 0x00000020u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r3 - 0x00000020u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r2)) = (uint8_t)r3;
    goto L0822c6f0;
L0822c738:
    r0 = 0x08311E3Cu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x08311E3Cu;
    r2 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 704) + 0x00000020u;
    r0 = ext_08306434(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822c832;
L0822c74c:
    r0 = 0x08311E47u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x08311E47u;
    r2 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 704) + 0x00000020u;
    r0 = ext_08306434(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822c85e;
L0822c760:
    r0 = 0x08311E52u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x08311E52u;
    r2 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 704) + 0x00000020u;
    r0 = ext_08306434(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822c836;
L0822c774:
    r0 = 0x08311E5Du;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x08311E5Du;
    r2 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 704) + 0x00000020u;
    r0 = ext_08306434(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822c8fc;
L0822c78a:
    r0 = 0x08311E68u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x08311E68u;
    r2 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 704) + 0x00000020u;
    r0 = ext_08306434(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822c83a;
L0822c79e:
    r0 = 0x08311E73u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x08311E73u;
    r2 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 704) + 0x00000020u;
    r0 = ext_08306434(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822c900;
L0822c7b4:
    r0 = 0x083127E1u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x083127E1u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r4;
    r0 = ext_08306458(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
L0822c7ce:
    r1 = 0x0000002Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 704) + 0x00000020u;
    r0 = ext_083063e4(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08306788(r0, r1, r2, r3);
    r5 = r0;
    if (r6 != 0) goto L0822c83e;
L0822c7e4:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r3 = sh_lsl(r3, 0x00000010u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 | sh_lsl(r0, 8u));
    r3 = (r3 | r1);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 | sh_lsl(r2, 24u));
    r2 = 0x08311E7Eu;
    *(volatile uint32_t *)((_frame + 704)) = (uint32_t)r3;
    r3 = r5;
L0822c7fe:
    r1 = 0x00000400u;
    r0 = r4;
    r0 = ext_083062e0(r0, r1, r2, r3);
L0822c808:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028));
    r3 = (r3 | 0x00000040u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
L0822c814:
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
L0822c81e:
    r0 = r4;
    r0 = ext_0822b1f4(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0822adda(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L0822c832:
    r6 = r0;
    goto L0822c7ce;
L0822c836:
    r6 = r5;
    goto L0822c7ce;
L0822c83a:
    r6 = 0x00000005u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0822c7ce;
L0822c83e:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822c850;
L0822c842:
    r0 = r0 & 0xFFFFu;
    r0 = ext_0830a130(r0, r1, r2, r3);
    r2 = 0x08311E93u;
    *(volatile uint32_t *)((_frame + 704)) = (uint32_t)r0;
    r3 = r5;
    goto L0822c7fe;
L0822c850:
    { int64_t _d = (int64_t)(r6) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000005u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822c808;
L0822c854:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint32_t *)((_frame + 704)) = (uint32_t)r3;
    r2 = 0x08311EA8u;
    r3 = r0;
    goto L0822c7fe;
L0822c85e:
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0822c860:
    r3 = (r7 & 0x00000005u);
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822c86c;
L0822c868:
    { int64_t _d = (int64_t)(r7) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000006u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822c81e;
L0822c86c:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x00000000u;
    r0 = (uint32_t)(uintptr_t)(_frame + 704) + r2;
    r1 = r8;
    *(volatile uint32_t *)((_frame + 716)) = (uint32_t)r8;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = 0x0000002Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 704) + 0x00000020u;
    r0 = ext_083063e4(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r1 = 0x0000002Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_083063e4(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r9 = r0;
    r0 = r6;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r0 = r9 - r0;
    { int64_t _d = (int64_t)(r0) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000013u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0822c928;
L0822c8aa:
    r0 = r5;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r9 = r0;
    r0 = r6;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = r5;
    r2 = r9 - r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 704) + 0x0000000Cu;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = r8;
    r1 = r8;
    r0 = r5;
    r0 = ext_08306788(r0, r1, r2, r3);
    r2 = r8;
    r5 = r0;
    r1 = r8;
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08306788(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    if (!fZ) goto L0822c904;
L0822c8e0:
    r3 = r0 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    r3 = (r0 >> 8) & 0x000000FFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1)) = (uint8_t)r3;
    r3 = (r0 >> 16) & 0x000000FFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2)) = (uint8_t)r3;
    r3 = sh_lsr(r0, 0x00000018u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3)) = (uint8_t)r3;
    r2 = 0x08311EBDu;
    *(volatile uint32_t *)((_frame + 704)) = (uint32_t)r0;
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0822c7fe;
L0822c8fc:
    r7 = 0x00000003u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0822c860;
L0822c900:
    r7 = 0x00000006u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0822c860;
L0822c904:
    { int64_t _d = (int64_t)(r7) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000003u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822c918;
L0822c908:
    r1 = r0 & 0xFFu;
    r0 = r5 & 0xFFFFu;
    r0 = ext_08309c10(r0, r1, r2, r3);
    r2 = 0x08311ED2u;
    *(volatile uint32_t *)((_frame + 704)) = (uint32_t)r6;
    r3 = r5;
    goto L0822c7fe;
L0822c918:
    { int64_t _d = (int64_t)(r7) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000006u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822c808;
L0822c91e:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r0;
    r2 = 0x08311EE7u;
    *(volatile uint32_t *)((_frame + 704)) = (uint32_t)r0;
    r3 = r5;
    goto L0822c7fe;
L0822c928:
    r0 = 0x083127E1u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x083127E1u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L0822c718;
    return r0;
}
