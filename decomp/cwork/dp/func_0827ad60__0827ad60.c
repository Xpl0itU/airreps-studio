/*
 * func_0827ad60 — S865 CM4 image, flash 0x0827AD60, 732 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0827ad60  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0827ad64  sub sp, #0x54
 *   0x0827ad66  mov r4, r0
 *   0x0827ad68  mov r5, r2
 *   0x0827ad6a  str r1, [sp, #4]
 *   0x0827ad6c  bl #0x827a170
 *   0x0827ad70  mov.w r3, #0x2a0
 *   0x0827ad74  strh r3, [r4, #0x1a]
 *   0x0827ad76  ldr r3, [sp, #4]
 *   0x0827ad78  movs r6, #0
 *   0x0827ad7a  movs r2, #0x2c
 *   0x0827ad7c  mov sl, r0
 *   0x0827ad7e  adds r7, r3, #4
 *   0x0827ad80  mov r1, r6
 *   0x0827ad82  ldrh r3, [r4, #0x18]
 *   0x0827ad84  strh.w r6, [sp, #0x10]
 *   0x0827ad88  add r0, sp, #0x24
 *   0x0827ad8a  strd r6, r6, [sp, #8]
 *   0x0827ad8e  subs r5, #4
 *   0x0827ad90  strh.w r3, [sp, #8]
 *   0x0827ad94  str r6, [sp, #0x20]
 *   0x0827ad96  bl #0x82665c0
 *   0x0827ad9a  ldr r2, [pc, #0x2a0]
 *   0x0827ad9c  uxth r5, r5
 *   0x0827ad9e  mov r8, r6
 *   0x0827ada0  mov.w fp, #1
 *   0x0827ada4  cbnz r5, #0x827ade8
 *   0x0827ada6  ldrb.w r3, [sl]
 *   0x0827adaa  cmp r3, #1
 *   0x0827adac  bne #0x827adb4
 *   0x0827adae  tst.w r8, #1
 *   0x0827adb2  beq #0x827adbc
 *   0x0827adb4  tst.w r8, #2
 *   0x0827adb8  beq.w #0x827afcc
 *   0x0827adbc  ldrh r3, [r4, #0x18]
 *   0x0827adbe  strh.w r3, [sp, #0x14]
 *   0x0827adc2  add r1, sp, #0x14
 *   0x0827adc4  ldrh r3, [r4, #0x16]
 *   0x0827adc6  strh.w r3, [sp, #0x16]
 *   0x0827adca  mov r0, r4
 *   0x0827adcc  bl #0x827ac08
 *   0x0827add0  ldr r3, [pc, #0x26c]
 *   0x0827add2  cmp r0, r3
 *   0x0827add4  beq.w #0x827b032
 *   0x0827add8  ldrh r3, [r4, #0x14]
 *   0x0827adda  ubfx r3, r3, #0, #0xf
 *   0x0827adde  strh r3, [r4, #0x14]
 *   0x0827ade0  movs r3, #5
 *   0x0827ade2  strb r3, [r4, #0x1e]
 *   0x0827ade4  movs r0, #0
 *   0x0827ade6  b #0x827b032
 *   0x0827ade8  ldrb r3, [r7]
 *   0x0827adea  cmp r3, #5
 *   0x0827adec  bhi #0x827ae00
 *   0x0827adee  cbz r3, #0x827ae06
 *   0x0827adf0  subs r1, r3, #1
 *   0x0827adf2  cmp r1, #4
 *   0x0827adf4  bhi #0x827ae06
 *   0x0827adf6  tbb [pc, r1]
 *   0x0827ae00  cmp r3, #0x7f
 *   0x0827ae02  beq.w #0x827afae
 *   0x0827ae06  ldr r1, [pc, #0x23c]
 *   0x0827ae08  ldr r0, [pc, #0x23c]
 *   0x0827ae0a  movs r2, #1
 *   0x0827ae0c  bl #0x81fc310
 *   0x0827ae10  ldrh r3, [r4, #0x18]
 *   0x0827ae12  strh.w r3, [sp, #0x14]
 *   0x0827ae16  movs r6, #0
 *   0x0827ae18  movs r3, #3
 *   0x0827ae1a  mov r2, r5
 *   0x0827ae1c  add r1, sp, #0x14
 *   0x0827ae1e  mov r0, r4
 *   0x0827ae20  strh.w r3, [sp, #0x18]
 *   0x0827ae24  strh.w r6, [sp, #0x16]
 *   0x0827ae28  str.w r7, [sp, #0x1a]
 *   0x0827ae2c  bl #0x827acc0
 *   0x0827ae30  ldr r3, [pc, #0x20c]
 *   0x0827ae32  cmp r0, r3
 *   0x0827ae34  beq.w #0x827b032
 *   0x0827ae38  ldrh r3, [r4, #0x14]
 *   0x0827ae3a  bic r3, r3, #0x80
 *   0x0827ae3e  strh r3, [r4, #0x14]
 *   0x0827ae40  b #0x827ade4
 *   0x0827ae42  ldrh r3, [r7, #2]
 *   0x0827ae44  ldrh.w r0, [sl, #0xe]
 *   0x0827ae48  uxth r1, r3
 *   0x0827ae4a  subs r5, #4
 *   0x0827ae4c  cmp r0, r1
 *   0x0827ae4e  uxth r5, r5
 *   0x0827ae50  add.w sb, r7, #4
 *   0x0827ae54  bls #0x827ae74
 *   0x0827ae56  add r1, sp, #0x20
 *   0x0827ae58  adds r3, r1, r6
 *   0x0827ae5a  strb.w fp, [r1, r6]
 *   0x0827ae5e  movs r1, #2
 *   0x0827ae60  strb r1, [r3, #1]
 *   0x0827ae62  ldrh.w r1, [sl, #0xe]
 *   0x0827ae66  strh r1, [r3, #2]
 *   0x0827ae68  adds r6, #4
 *   0x0827ae6a  uxth r6, r6
 *   0x0827ae6c  strh.w fp, [sp, #0xc]
 *   0x0827ae70  mov r7, sb
 *   0x0827ae72  b #0x827ada4
 *   0x0827ae74  strh r3, [r4, #0x1a]
 *   0x0827ae76  b #0x827ae70
 *   0x0827ae78  subs r5, #4
 *   0x0827ae7a  uxth r5, r5
 *   0x0827ae7c  add.w sb, r7, #4
 *   0x0827ae80  b #0x827ae70
 *   0x0827ae82  subs r5, #0x18
 *   0x0827ae84  uxth r5, r5
 *   0x0827ae86  add.w sb, r7, #0x18
 *   0x0827ae8a  b #0x827ae70
 *   0x0827ae8c  ldrb r3, [r7, #2]
 *   0x0827ae8e  ldrh r0, [r4, #0x14]
 *   0x0827ae90  subs r5, #0xb
 *   0x0827ae92  add.w sb, r7, #0xb
 *   0x0827ae96  cbnz r3, #0x827aeb2
 *   0x0827ae98  bic r0, r0, #0x4000
 *   0x0827ae9c  strh r0, [r4, #0x14]
 *   0x0827ae9e  ldrb.w r3, [sl]
 *   0x0827aea2  cmp r3, #1
 *   0x0827aea4  bne #0x827aeaa
 *   0x0827aea6  orr r8, r8, #2
 *   0x0827aeaa  orr r8, r8, #1
 *   0x0827aeae  uxth r5, r5
 *   0x0827aeb0  b #0x827ae70
 *   0x0827aeb2  lsls r1, r0, #0x10
 *   0x0827aeb4  bpl #0x827aeba
 *   0x0827aeb6  cmp r3, #3
 *   0x0827aeb8  bne #0x827aea6
 *   0x0827aeba  add r3, sp, #0x20
 *   0x0827aebc  add r3, r6
 *   0x0827aebe  movs r1, #4
 *   0x0827aec0  strb r1, [r3]
 *   0x0827aec2  movs r1, #9
 *   0x0827aec4  strb r1, [r3, #1]
 *   0x0827aec6  ldrb.w r1, [sl]
 *   0x0827aeca  adds r6, #0xb
 *   0x0827aecc  uxth r6, r6
 *   0x0827aece  cbnz r1, #0x827aeec
 *   0x0827aed0  bic r0, r0, #0x4000
 *   0x0827aed4  uxth r0, r0
 *   0x0827aed6  strh r0, [r4, #0x14]
 *   0x0827aed8  lsls r0, r0, #0x10
 *   0x0827aeda  bpl #0x827aee4
 *   0x0827aedc  uxth r5, r5
 *   0x0827aede  orr r8, r8, #2
 *   0x0827aee2  b #0x827ae70
 *   0x0827aee4  strb r1, [r3, #2]
 *   0x0827aee6  strh.w fp, [sp, #0xc]
 *   0x0827aeea  b #0x827af56
 *   0x0827aeec  subs r1, #1
 *   0x0827aeee  cmp r1, #1
 *   0x0827aef0  bhi #0x827af80
 *   0x0827aef2  orr r0, r0, #0x4000
 *   0x0827aef6  strh r0, [r4, #0x14]
 *   0x0827aef8  movs r1, #3
 *   0x0827aefa  strb r1, [r3, #2]
 *   0x0827aefc  ldrb r0, [r7, #2]
 *   0x0827aefe  ldr.w r1, [sl, #0x14]
 *   0x0827af02  cmp r0, #3
 *   0x0827af04  ldrb.w ip, [r1, #7]
 *   0x0827af08  bne #0x827af64
 *   0x0827af0a  ldrb r0, [r7, #3]
 *   0x0827af0c  cmp r0, ip
 *   0x0827af0e  it hs
 *   0x0827af10  mov r0, ip
 *   0x0827af12  strb.w r0, [r4, #0x4a]
 *   0x0827af16  strb r0, [r3, #3]
 *   0x0827af18  ldrh.w r0, [r7, #9]
 *   0x0827af1c  ldrh.w ip, [r1, #4]
 *   0x0827af20  cmp r0, ip
 *   0x0827af22  it hs
 *   0x0827af24  mov r0, ip
 *   0x0827af26  strh.w r0, [r4, #0x46]
 *   0x0827af2a  strh.w r0, [r3, #9]
 *   0x0827af2e  ldrb r0, [r7, #4]
 *   0x0827af30  strb r0, [r3, #4]
 *   0x0827af32  strb.w r0, [r4, #0x4c]
 *   0x0827af36  ldrh.w r0, [r7, #7]
 *   0x0827af3a  cbnz r0, #0x827af3e
 *   0x0827af3c  ldrh r0, [r1, #2]
 *   0x0827af3e  strh.w r0, [r3, #7]
 *   0x0827af42  strh.w r0, [r4, #0x44]
 *   0x0827af46  ldrh.w r0, [r7, #5]
 *   0x0827af4a  cbnz r0, #0x827af4e
 *   0x0827af4c  ldrh r0, [r1]
 *   0x0827af4e  strh.w r0, [r3, #5]
 *   0x0827af52  strh.w r0, [r4, #0x42]
 *   0x0827af56  ldrh r3, [r4, #0x14]
 *   0x0827af58  mvn.w r3, r3, lsl #17
 *   0x0827af5c  mvn.w r3, r3, lsr #17
 *   0x0827af60  strh r3, [r4, #0x14]
 *   0x0827af62  b #0x827aeaa
 *   0x0827af64  strb.w ip, [r3, #3]
 *   0x0827af68  ldrh r0, [r1, #4]
 *   0x0827af6a  strh.w r0, [r3, #9]
 *   0x0827af6e  ldrb r0, [r1, #6]
 *   0x0827af70  strb r0, [r3, #4]
 *   0x0827af72  ldrh r0, [r1, #2]
 *   0x0827af74  strh.w r0, [r3, #7]
 *   0x0827af78  ldrh r1, [r1]
 *   0x0827af7a  strh.w r1, [r3, #5]
 *   0x0827af7e  b #0x827aee6
 *   0x0827af80  ldr r1, [pc, #0xc8]
 *   0x0827af82  movw r3, #0x64a
 *   0x0827af86  movs r0, #0
 *   0x0827af88  bl #0x81fc7fc
 *   0x0827af8c  ldr r2, [pc, #0xac]
 *   0x0827af8e  b #0x827aee6
 *   0x0827af90  add r1, sp, #0x20
 *   0x0827af92  adds r3, r1, r6
 *   0x0827af94  movs r0, #5
 *   0x0827af96  strb r0, [r1, r6]
 *   0x0827af98  subs r5, #3
 *   0x0827af9a  adds r6, #3
 *   0x0827af9c  strb.w fp, [r3, #1]
 *   0x0827afa0  strb.w fp, [r3, #2]
 *   0x0827afa4  uxth r6, r6
 *   0x0827afa6  uxth r5, r5
 *   0x0827afa8  add.w sb, r7, #3
 *   0x0827afac  b #0x827ae70
 *   0x0827afae  strb r3, [r7]
 *   0x0827afb0  strb.w fp, [r7, #1]
 *   0x0827afb4  bl #0x8277c6c
 *   0x0827afb8  subs r0, #0
 *   0x0827afba  it ne
 *   0x0827afbc  movs r0, #1
 *   0x0827afbe  subs r5, #3
 *   0x0827afc0  ldr r2, [pc, #0x78]
 *   0x0827afc2  strb r0, [r7, #2]
 *   0x0827afc4  uxth r5, r5
 *   0x0827afc6  add.w sb, r7, #3
 *   0x0827afca  b #0x827ae70
 *   0x0827afcc  cbz r6, #0x827b00e
 *   0x0827afce  add r3, sp, #0x20
 *   0x0827afd0  str.w r3, [sp, #0xe]
 *   0x0827afd4  ldr r3, [sp, #4]
 *   0x0827afd6  ldrh r3, [r3, #2]
 *   0x0827afd8  uxth r5, r3
 *   0x0827afda  cbnz r5, #0x827b012
 *   0x0827afdc  mov r2, r6
 *   0x0827afde  add r1, sp, #8
 *   0x0827afe0  mov r0, r4
 *   0x0827afe2  strh.w r3, [sp, #0xa]
 *   0x0827afe6  bl #0x827acc0
 *   0x0827afea  ldr r3, [pc, #0x54]
 *   0x0827afec  cmp r0, r3
 *   0x0827afee  beq #0x827b032
 *   0x0827aff0  ldrh r3, [r4, #0x14]
 *   0x0827aff2  ldrh.w r6, [sp, #0xc]
 *   0x0827aff6  bic r3, r3, #0x80
 *   0x0827affa  uxth r3, r3
 *   0x0827affc  strh r3, [r4, #0x14]
 *   0x0827affe  cbnz r6, #0x827b038
 *   0x0827b000  orr r3, r3, #0x200
 *   0x0827b004  strh r3, [r4, #0x14]
 *   0x0827b006  mov r0, r4
 *   0x0827b008  bl #0x827bed0
 *   0x0827b00c  b #0x827ade4
 *   0x0827b00e  mov r3, r6
 *   0x0827b010  b #0x827afd0
 *   0x0827b012  movs r3, #1
 *   0x0827b014  mov r2, r6
 *   0x0827b016  add r1, sp, #8
 *   0x0827b018  mov r0, r4
 *   0x0827b01a  strh.w r3, [sp, #0xa]
 *   0x0827b01e  bl #0x827acc0
 *   0x0827b022  ldr r3, [pc, #0x1c]
 *   0x0827b024  cmp r0, r3
 *   0x0827b026  ldrh r3, [r4, #0x14]
 *   0x0827b028  bne.w #0x827ae3a
 *   0x0827b02c  ubfx r3, r3, #0, #0xf
 *   0x0827b030  strh r3, [r4, #0x14]
 *   0x0827b032  add sp, #0x54
 *   0x0827b034  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x0827b038  mov r0, r5
 *   0x0827b03a  b #0x827b032
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277c6c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a170(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827ac08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827acc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827bed0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0827ad60(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827ad60;
L0827ad60:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r5 = r2;
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r1;
    r0 = ext_0827a170(r0, r1, r2, r3);
    r3 = 0x000002A0u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 26)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 908));
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000002Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r0;
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r1 = r6;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    *(volatile uint16_t *)((_frame + 920)) = (uint16_t)r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000024u;
    *(volatile uint32_t *)((_frame + 912)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 912)) + 4) = r6;
    { int64_t _d = (int64_t)(r5) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000004u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint16_t *)((_frame + 912)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r6;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x060DA865u;
    r5 = r5 & 0xFFFFu;
    r8 = r6;
    r11 = 0x00000001u;
L0827ada4:
    if (r5 != 0) goto L0827ade8;
L0827ada6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827adb4;
L0827adae:
    _res = (r8 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827adbc;
L0827adb4:
    _res = (r8 & 0x00000002u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827afcc;
L0827adbc:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    *(volatile uint16_t *)((_frame + 924)) = (uint16_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000014u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    *(volatile uint16_t *)((_frame + 926)) = (uint16_t)r3;
    r0 = r4;
    r0 = ext_0827ac08(r0, r1, r2, r3);
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827b032;
L0827add8:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r3 = (r3 >> 0) & 0x00007FFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 30)) = (uint8_t)r3;
L0827ade4:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0827b032;
L0827ade8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0827ae00;
L0827adee:
    if (r3 == 0) goto L0827ae06;
L0827adf0:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r1) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000004u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0827ae06;
L0827adf6:
    switch (r1) {
    case 0: goto L0827ae42;
    case 1: goto L0827ae78;
    case 2: goto L0827ae82;
    case 3: goto L0827ae8c;
    case 4: goto L0827af90;
    default: return r0; }
L0827ae00:
    { int64_t _d = (int64_t)(r3) - (0x0000007Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000007Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827afae;
L0827ae06:
    r1 = 0x0603F989u;
    r0 = 0x0830F7B7u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    *(volatile uint16_t *)((_frame + 924)) = (uint16_t)r3;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r5;
    r1 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000014u;
    r0 = r4;
    *(volatile uint16_t *)((_frame + 928)) = (uint16_t)r3;
    *(volatile uint16_t *)((_frame + 926)) = (uint16_t)r6;
    *(volatile uint32_t *)((_frame + 930)) = (uint32_t)r7;
    r0 = ext_0827acc0(r0, r1, r2, r3);
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827b032;
L0827ae38:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
L0827ae3a:
    r3 = (r3 & ~0x00000080u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    goto L0827ade4;
L0827ae42:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 2));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 14));
    r1 = r3 & 0xFFFFu;
    { int64_t _d = (int64_t)(r5) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000004u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r0) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r1)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 & 0xFFFFu;
    r9 = r7 + 0x00000004u;
    if ((!fC || fZ)) goto L0827ae74;
L0827ae56:
    r1 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000020u;
    { uint64_t _s = (uint64_t)(r1) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r6)) = (uint8_t)r11;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 14));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint16_t)r1;
    { uint64_t _s = (uint64_t)(r6) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r6 = r6 & 0xFFFFu;
    *(volatile uint16_t *)((_frame + 916)) = (uint16_t)r11;
L0827ae70:
    r7 = r9;
    goto L0827ada4;
L0827ae74:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 26)) = (uint16_t)r3;
    goto L0827ae70;
L0827ae78:
    { int64_t _d = (int64_t)(r5) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000004u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = r5 & 0xFFFFu;
    r9 = r7 + 0x00000004u;
    goto L0827ae70;
L0827ae82:
    { int64_t _d = (int64_t)(r5) - (0x00000018u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000018u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = r5 & 0xFFFFu;
    r9 = r7 + 0x00000018u;
    goto L0827ae70;
L0827ae8c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 2));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    { int64_t _d = (int64_t)(r5) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000000Bu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r9 = r7 + 0x0000000Bu;
    if (r3 != 0) goto L0827aeb2;
L0827ae98:
    r0 = (r0 & ~0x00004000u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827aeaa;
L0827aea6:
    r8 = (r8 | 0x00000002u);
L0827aeaa:
    r8 = (r8 | 0x00000001u);
    r5 = r5 & 0xFFFFu;
    goto L0827ae70;
L0827aeb2:
    r1 = sh_lsl(r0, 0x00000010u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0827aeba;
L0827aeb6:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827aea6;
L0827aeba:
    r3 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000020u;
    r3 = r3 + r6;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r1;
    r1 = 0x00000009u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10));
    { uint64_t _s = (uint64_t)(r6) + (0x0000000Bu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x0000000Bu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r6 = r6 & 0xFFFFu;
    if (r1 != 0) goto L0827aeec;
L0827aed0:
    r0 = (r0 & ~0x00004000u);
    r0 = r0 & 0xFFFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r0;
    r0 = sh_lsl(r0, 0x00000010u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0827aee4;
L0827aedc:
    r5 = r5 & 0xFFFFu;
    r8 = (r8 | 0x00000002u);
    goto L0827ae70;
L0827aee4:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r1;
L0827aee6:
    *(volatile uint16_t *)((_frame + 916)) = (uint16_t)r11;
    goto L0827af56;
L0827aeec:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0827af80;
L0827aef2:
    r0 = (r0 | 0x00004000u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r0;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r1;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 2));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 20));
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 7));
    if (!fZ) goto L0827af64;
L0827af0a:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 3));
    { int64_t _d = (int64_t)(r0) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r12)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r0 = r12;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 74)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint8_t)r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 9));
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    { int64_t _d = (int64_t)(r0) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r12)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r0 = r12;
    }
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 70)) = (uint16_t)r0;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint16_t)r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 76)) = (uint8_t)r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 7));
    if (r0 != 0) goto L0827af3e;
L0827af3c:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2));
L0827af3e:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 7)) = (uint16_t)r0;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 68)) = (uint16_t)r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 5));
    if (r0 != 0) goto L0827af4e;
L0827af4c:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1));
L0827af4e:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint16_t)r0;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 66)) = (uint16_t)r0;
L0827af56:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r3 = ~sh_lsl(r3, 17u);
    r3 = ~sh_lsr(r3, 17u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    goto L0827aeaa;
L0827af64:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint8_t)r12;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint16_t)r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 7)) = (uint16_t)r0;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint16_t)r1;
    goto L0827aee6;
L0827af80:
    r1 = 0x060DA8AFu;
    r3 = 0x064Au;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r2 = 0x060DA865u;
    goto L0827aee6;
L0827af90:
    r1 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000020u;
    { uint64_t _s = (uint64_t)(r1) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r6)) = (uint8_t)r0;
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r11;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r11;
    r6 = r6 & 0xFFFFu;
    r5 = r5 & 0xFFFFu;
    r9 = r7 + 0x00000003u;
    goto L0827ae70;
L0827afae:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1)) = (uint8_t)r11;
    r0 = ext_08277c6c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000001u;
    }
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r2 = 0x060DA865u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 2)) = (uint8_t)r0;
    r5 = r5 & 0xFFFFu;
    r9 = r7 + 0x00000003u;
    goto L0827ae70;
L0827afcc:
    if (r6 == 0) goto L0827b00e;
L0827afce:
    r3 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000020u;
L0827afd0:
    *(volatile uint32_t *)((_frame + 918)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 908));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r5 = r3 & 0xFFFFu;
    if (r5 != 0) goto L0827b012;
L0827afdc:
    r2 = r6;
    r1 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000008u;
    r0 = r4;
    *(volatile uint16_t *)((_frame + 914)) = (uint16_t)r3;
    r0 = ext_0827acc0(r0, r1, r2, r3);
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827b032;
L0827aff0:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r6 = *(volatile uint16_t *)((_frame + 916));
    r3 = (r3 & ~0x00000080u);
    r3 = r3 & 0xFFFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    if (r6 != 0) goto L0827b038;
L0827b000:
    r3 = (r3 | 0x00000200u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r0 = r4;
    r0 = ext_0827bed0(r0, r1, r2, r3);
    goto L0827ade4;
L0827b00e:
    r3 = r6;
    goto L0827afd0;
L0827b012:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r6;
    r1 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000008u;
    r0 = r4;
    *(volatile uint16_t *)((_frame + 914)) = (uint16_t)r3;
    r0 = ext_0827acc0(r0, r1, r2, r3);
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    if (!fZ) goto L0827ae3a;
L0827b02c:
    r3 = (r3 >> 0) & 0x00007FFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
L0827b032:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827b038:
    r0 = r5;
    goto L0827b032;
    return r0;
}
