/*
 * boot_0800acf8 — boot region, flash 0x0800ACF8, 692 bytes.
 * GENERATED candidate (Task CN, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x0800acf8  push {r4, r5, r6, lr}
 *   0x0800acfa  and r5, r0, #7
 *   0x0800acfe  cmp r5, #2
 *   0x0800ad00  beq #0x800ade0
 *   0x0800ad02  bhi #0x800add8
 *   0x0800ad04  cmp r5, #1
 *   0x0800ad06  bhi #0x800addc
 *   0x0800ad08  ldr r3, [pc, #0x280]
 *   0x0800ad0a  ldr r3, [r3, #4]
 *   0x0800ad0c  lsls r1, r3, #0x1f
 *   0x0800ad0e  bpl #0x800ad30
 *   0x0800ad10  bl #0x800a60c
 *   0x0800ad14  uxtb r4, r0
 *   0x0800ad16  cmp r5, r4
 *   0x0800ad18  beq #0x800addc
 *   0x0800ad1a  bl #0x800a60c
 *   0x0800ad1e  ldr r1, [pc, #0x270]
 *   0x0800ad20  mov r2, r0
 *   0x0800ad22  mov r3, r5
 *   0x0800ad24  movs r0, #0
 *   0x0800ad26  bl #0x80045e0
 *   0x0800ad2a  mov r0, r4
 *   0x0800ad2c  bl #0x800ac70
 *   0x0800ad30  ldr r4, [pc, #0x258]
 *   0x0800ad32  ldr r3, [r4]
 *   0x0800ad34  orr r3, r3, #0x1000000
 *   0x0800ad38  str r3, [r4]
 *   0x0800ad3a  ldr r3, [r4]
 *   0x0800ad3c  orr r3, r3, #1
 *   0x0800ad40  str r3, [r4]
 *   0x0800ad42  movs r0, #5
 *   0x0800ad44  bl #0x800b8d4
 *   0x0800ad48  ldr r3, [r4]
 *   0x0800ad4a  ldr r2, [pc, #0x248]
 *   0x0800ad4c  ldr r1, [pc, #0x248]
 *   0x0800ad4e  cmp r5, #0
 *   0x0800ad50  bfc r3, #8, #1
 *   0x0800ad54  str r3, [r4]
 *   0x0800ad56  ldr r3, [pc, #0x244]
 *   0x0800ad58  it ne
 *   0x0800ad5a  mov r3, r2
 *   0x0800ad5c  ldr r2, [pc, #0x240]
 *   0x0800ad5e  it ne
 *   0x0800ad60  mov r2, r1
 *   0x0800ad62  str r2, [r4, #0x28]
 *   0x0800ad64  str r3, [r4, #0x38]
 *   0x0800ad66  ldr r3, [r4, #4]
 *   0x0800ad68  orr r3, r3, #0x100
 *   0x0800ad6c  str r3, [r4, #4]
 *   0x0800ad6e  ldr r3, [r4, #0x40]
 *   0x0800ad70  orr r3, r3, #0x10000
 *   0x0800ad74  str r3, [r4, #0x40]
 *   0x0800ad76  ldr r3, [r4, #0x14]
 *   0x0800ad78  orr r3, r3, #0x1000000
 *   0x0800ad7c  str r3, [r4, #0x14]
 *   0x0800ad7e  ldr r3, [r4, #0x2c]
 *   0x0800ad80  orr r3, r3, #1
 *   0x0800ad84  str r3, [r4, #0x2c]
 *   0x0800ad86  ldr r3, [r4, #0x18]
 *   0x0800ad88  movs r2, #4
 *   0x0800ad8a  bfi r3, r2, #0, #3
 *   0x0800ad8e  str r3, [r4, #0x18]
 *   0x0800ad90  ldr r3, [r4, #4]
 *   0x0800ad92  orr r3, r3, #1
 *   0x0800ad96  str r3, [r4, #4]
 *   0x0800ad98  movs r0, #0x32
 *   0x0800ad9a  bl #0x800b8d4
 *   0x0800ad9e  ldr.w r3, [r4, #0x400]
 *   0x0800ada2  movs r2, #1
 *   0x0800ada4  bfi r3, r2, #0, #5
 *   0x0800ada8  str.w r3, [r4, #0x400]
 *   0x0800adac  ldr r3, [r4, #0x1c]
 *   0x0800adae  orr r3, r3, #0x100
 *   0x0800adb2  str r3, [r4, #0x1c]
 *   0x0800adb4  movs r0, #0xa
 *   0x0800adb6  bl #0x800b8d4
 *   0x0800adba  ldr.w r2, [r4, #0x404]
 *   0x0800adbe  and r3, r2, #0xf
 *   0x0800adc2  lsls r2, r2, #0x1c
 *   0x0800adc4  bmi.w #0x800aede
 *   0x0800adc8  lsls r6, r3, #0x1e
 *   0x0800adca  bpl #0x800aec4
 *   0x0800adcc  ldr r3, [r4, #0x18]
 *   0x0800adce  ubfx r3, r3, #0x10, #4
 *   0x0800add2  cmp r3, #0xf
 *   0x0800add4  bne #0x800aeb0
 *   0x0800add6  b #0x800add6
 *   0x0800add8  cmp r5, #5
 *   0x0800adda  beq #0x800ade6
 *   0x0800addc  movs r0, #0
 *   0x0800adde  pop {r4, r5, r6, pc}
 *   0x0800ade0  bl #0x8004ea0
 *   0x0800ade4  b #0x800addc
 *   0x0800ade6  ldr r4, [pc, #0x1bc]
 *   0x0800ade8  ldr.w r3, [r4, #0x100]
 *   0x0800adec  lsls r0, r3, #0x1f
 *   0x0800adee  bmi #0x800addc
 *   0x0800adf0  movs r0, #0x5a
 *   0x0800adf2  bl #0x800b84c
 *   0x0800adf6  ldr.w r6, [r4, #0x100]
 *   0x0800adfa  ands r6, r6, #1
 *   0x0800adfe  bne #0x800aea2
 *   0x0800ae00  ldr.w r3, [r4, #0x120]
 *   0x0800ae04  orr r3, r3, #1
 *   0x0800ae08  str.w r3, [r4, #0x120]
 *   0x0800ae0c  mov r0, r5
 *   0x0800ae0e  bl #0x800b8d4
 *   0x0800ae12  ldr.w r3, [r4, #0x11c]
 *   0x0800ae16  orr r3, r3, #1
 *   0x0800ae1a  str.w r3, [r4, #0x11c]
 *   0x0800ae1e  ldr.w r3, [r4, #0x124]
 *   0x0800ae22  orr r3, r3, #0x100
 *   0x0800ae26  str.w r3, [r4, #0x124]
 *   0x0800ae2a  ldr.w r3, [r4, #0x100]
 *   0x0800ae2e  bfi r3, r6, #8, #2
 *   0x0800ae32  str.w r3, [r4, #0x100]
 *   0x0800ae36  ldr.w r3, [r4, #0x104]
 *   0x0800ae3a  movs r2, #0x18
 *   0x0800ae3c  bfi r3, r2, #0, #8
 *   0x0800ae40  str.w r3, [r4, #0x104]
 *   0x0800ae44  ldr.w r3, [r4, #0x100]
 *   0x0800ae48  movs r2, #1
 *   0x0800ae4a  bfi r3, r2, #0x10, #2
 *   0x0800ae4e  str.w r3, [r4, #0x100]
 *   0x0800ae52  ldr.w r3, [r4, #0x100]
 *   0x0800ae56  orrs r3, r2
 *   0x0800ae58  str.w r3, [r4, #0x100]
 *   0x0800ae5c  ldr.w r3, [r4, #0x104]
 *   0x0800ae60  orr r3, r3, #0x10000
 *   0x0800ae64  str.w r3, [r4, #0x104]
 *   0x0800ae68  movs r0, #0x14
 *   0x0800ae6a  bl #0x800b8d4
 *   0x0800ae6e  ldr r3, [r4, #4]
 *   0x0800ae70  orr r3, r3, #0x1000000
 *   0x0800ae74  str r3, [r4, #4]
 *   0x0800ae76  ldr r3, [pc, #0x130]
 *   0x0800ae78  ldr r2, [r3]
 *   0x0800ae7a  lsls r0, r2, #0x1f
 *   0x0800ae7c  bpl #0x800aefc
 *   0x0800ae7e  ldr r2, [r3]
 *   0x0800ae80  ldr.w r1, [r4, #0x11c]
 *   0x0800ae84  ubfx r2, r2, #1, #4
 *   0x0800ae88  bfi r1, r2, #0x10, #4
 *   0x0800ae8c  str.w r1, [r4, #0x11c]
 *   0x0800ae90  ldr r3, [r3]
 *   0x0800ae92  ldr.w r2, [r4, #0x128]
 *   0x0800ae96  ubfx r3, r3, #5, #3
 *   0x0800ae9a  bfi r2, r3, #0, #3
 *   0x0800ae9e  str.w r2, [r4, #0x128]
 *   0x0800aea2  movs r0, #0x14
 *   0x0800aea4  bl #0x800b8d4
 *   0x0800aea8  movs r0, #0x5a
 *   0x0800aeaa  bl #0x800ba4c
 *   0x0800aeae  b #0x800addc
 *   0x0800aeb0  ldr r3, [r4, #0x18]
 *   0x0800aeb2  ubfx r3, r3, #0x10, #4
 *   0x0800aeb6  adds r3, #1
 *   0x0800aeb8  ldr r2, [r4, #0x18]
 *   0x0800aeba  bfi r2, r3, #0x10, #4
 *   0x0800aebe  str r2, [r4, #0x18]
 *   0x0800aec0  movs r0, #0x32
 *   0x0800aec2  b #0x800adb6
 *   0x0800aec4  lsls r5, r3, #0x1d
 *   0x0800aec6  bpl #0x800aedc
 *   0x0800aec8  ldr r3, [r4, #0x18]
 *   0x0800aeca  tst.w r3, #0xf0000
 *   0x0800aece  bne #0x800aed2
 *   0x0800aed0  b #0x800aed0
 *   0x0800aed2  ldr r3, [r4, #0x18]
 *   0x0800aed4  ubfx r3, r3, #0x10, #4
 *   0x0800aed8  subs r3, #1
 *   0x0800aeda  b #0x800aeb8
 *   0x0800aedc  b #0x800aedc
 *   0x0800aede  ldr.w r3, [r4, #0x400]
 *   0x0800aee2  bfc r3, #0, #5
 *   0x0800aee6  str.w r3, [r4, #0x400]
 *   0x0800aeea  ldr r3, [r4, #0x1c]
 *   0x0800aeec  bfc r3, #8, #1
 *   0x0800aef0  str r3, [r4, #0x1c]
 *   0x0800aef2  ldr r3, [r4, #0x34]
 *   0x0800aef4  orr r3, r3, #1
 *   0x0800aef8  str r3, [r4, #0x34]
 *   0x0800aefa  b #0x800addc
 *   0x0800aefc  ldr.w r3, [r4, #0x504]
 *   0x0800af00  movs r2, #0x16
 *   0x0800af02  bfi r3, r2, #0, #8
 *   0x0800af06  str.w r3, [r4, #0x504]
 *   0x0800af0a  ldr.w r3, [r4, #0x118]
 *   0x0800af0e  orr r3, r3, #0x10000
 *   0x0800af12  str.w r3, [r4, #0x118]
 *   0x0800af16  movs r0, #0xa
 *   0x0800af18  bl #0x800b8d4
 *   0x0800af1c  ldr.w r2, [r4, #0x50c]
 *   0x0800af20  lsls r1, r2, #0x1d
 *   0x0800af22  and r3, r2, #0xf
 *   0x0800af26  bmi #0x800af72
 *   0x0800af28  lsls r2, r3, #0x1e
 *   0x0800af2a  bpl #0x800af54
 *   0x0800af2c  ldr.w r3, [r4, #0x11c]
 *   0x0800af30  ubfx r3, r3, #0x10, #4
 *   0x0800af34  cmp r3, #0xf
 *   0x0800af36  bne #0x800af3a
 *   0x0800af38  b #0x800af38
 *   0x0800af3a  ldr.w r3, [r4, #0x11c]
 *   0x0800af3e  ubfx r3, r3, #0x10, #4
 *   0x0800af42  adds r3, #1
 *   0x0800af44  ldr.w r2, [r4, #0x11c]
 *   0x0800af48  bfi r2, r3, #0x10, #4
 *   0x0800af4c  str.w r2, [r4, #0x11c]
 *   0x0800af50  movs r0, #0x32
 *   0x0800af52  b #0x800af18
 *   0x0800af54  lsls r3, r3, #0x1f
 *   0x0800af56  bpl #0x800af70
 *   0x0800af58  ldr.w r3, [r4, #0x11c]
 *   0x0800af5c  tst.w r3, #0xf0000
 *   0x0800af60  bne #0x800af64
 *   0x0800af62  b #0x800af62
 *   0x0800af64  ldr.w r3, [r4, #0x11c]
 *   0x0800af68  ubfx r3, r3, #0x10, #4
 *   0x0800af6c  subs r3, #1
 *   0x0800af6e  b #0x800af44
 *   0x0800af70  b #0x800af70
 *   0x0800af72  ldr.w r3, [r4, #0x504]
 *   0x0800af76  bfc r3, #0, #8
 *   0x0800af7a  str.w r3, [r4, #0x504]
 *   0x0800af7e  ldr.w r3, [r4, #0x118]
 *   0x0800af82  bfc r3, #0x10, #1
 *   0x0800af86  str.w r3, [r4, #0x118]
 *   0x0800af8a  b #0x800aea2
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080045e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004ea0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a60c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800ac70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b84c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b8d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800ba4c(uint32_t, uint32_t, uint32_t, uint32_t);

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
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
__attribute__((section(".text.func_0800acf8"), used))
uint32_t boot_0800acf8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int _itfN = 0, _itfZ = 0, _itfC = 0, _itfV = 0;
    uint8_t _frame[2048];
    (void)_frame; (void)lr_;
    for (int _k = 0; _k < 2048; _k++) _frame[_k] = (uint8_t)((_k - 1024) & 0xFF);
    goto L0800acf8;
L0800acf8:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = (r0 & 0x00000007u);
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800ade0;
L0800ad02:
    if ((fC && !fZ)) goto L0800add8;
L0800ad04:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0800addc;
L0800ad08:
    r3 = 0xA2050000u;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r1 = sh_lsl(r3, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0800ad30;
L0800ad10:
    r0 = ext_0800a60c(r0, r1, r2, r3);
    r4 = r0 & 0xFFu;
    { int64_t _d = (int64_t)(r5) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r4)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800addc;
L0800ad1a:
    r0 = ext_0800a60c(r0, r1, r2, r3);
    r1 = 0x040062C0u;
    r2 = r0;
    r3 = r5;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0800ac70(r0, r1, r2, r3);
L0800ad30:
    r4 = 0xA2050000u;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 | 0x01000000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 | 0x00000001u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b8d4(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = 0x0F1FAA4Cu;
    r1 = 0x0F1FAA4Eu;
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 &= ~0x00000100u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = 0x0DE517A9u;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!fZ) {
        r3 = r2;
    }
    r2 = 0x0DE517ABu;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!fZ) {
        r2 = r1;
    }
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r2;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = (r3 | 0x00000100u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r3 = (r3 | 0x00010000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r3 = (r3 | 0x01000000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r3 = (r3 | 0x00000001u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x00000007u) | ((r2 << 0) & 0x00000007u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = (r3 | 0x00000001u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r3;
    r0 = 0x00000032u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b8d4(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1024));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x0000001Fu) | ((r2 << 0) & 0x0000001Fu);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r3 = (r3 | 0x00000100u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r3;
    r0 = 0x0000000Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800adb6:
    r0 = ext_0800b8d4(r0, r1, r2, r3);
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028));
    r3 = (r2 & 0x0000000Fu);
    r2 = sh_lsl(r2, 0x0000001Cu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0800aede;
L0800adc8:
    r6 = sh_lsl(r3, 0x0000001Eu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0800aec4;
L0800adcc:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = (r3 >> 16) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r3) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800aeb0;
L0800add6:
    goto L0800add6;
L0800add8:
    { int64_t _d = (int64_t)(r5) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000005u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800ade6;
L0800addc:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800ade0:
    r0 = ext_08004ea0(r0, r1, r2, r3);
    goto L0800addc;
L0800ade6:
    r4 = 0xA2040000u;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256));
    r0 = sh_lsl(r3, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0800addc;
L0800adf0:
    r0 = 0x0000005Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b84c(r0, r1, r2, r3);
    r6 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256));
    r6 = (r6 & 0x00000001u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800aea2;
L0800ae00:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 288));
    r3 = (r3 | 0x00000001u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 288)) = (uint32_t)r3;
    r0 = r5;
    r0 = ext_0800b8d4(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r3 = (r3 | 0x00000001u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 292));
    r3 = (r3 | 0x00000100u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 292)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256));
    r3 = (r3 & ~0x00000300u) | ((r6 << 8) & 0x00000300u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 260));
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x000000FFu) | ((r2 << 0) & 0x000000FFu);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 260)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x00030000u) | ((r2 << 16) & 0x00030000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 260));
    r3 = (r3 | 0x00010000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 260)) = (uint32_t)r3;
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b8d4(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = (r3 | 0x01000000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r3;
    r3 = 0xA20A0444u;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = sh_lsl(r2, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0800aefc;
L0800ae7e:
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r2 = (r2 >> 1) & 0x0000000Fu;
    r1 = (r1 & ~0x000F0000u) | ((r2 << 16) & 0x000F0000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284)) = (uint32_t)r1;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 296));
    r3 = (r3 >> 5) & 0x00000007u;
    r2 = (r2 & ~0x00000007u) | ((r3 << 0) & 0x00000007u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 296)) = (uint32_t)r2;
L0800aea2:
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b8d4(r0, r1, r2, r3);
    r0 = 0x0000005Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800ba4c(r0, r1, r2, r3);
    goto L0800addc;
L0800aeb0:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = (r3 >> 16) & 0x0000000Fu;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L0800aeb8:
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r2 = (r2 & ~0x000F0000u) | ((r3 << 16) & 0x000F0000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r2;
    r0 = 0x00000032u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800adb6;
L0800aec4:
    r5 = sh_lsl(r3, 0x0000001Du);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0800aedc;
L0800aec8:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    _res = (r3 & 0x000F0000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800aed2;
L0800aed0:
    goto L0800aed0;
L0800aed2:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = (r3 >> 16) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0800aeb8;
L0800aedc:
    goto L0800aedc;
L0800aede:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1024));
    r3 &= ~0x0000001Fu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r3 &= ~0x00000100u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    r3 = (r3 | 0x00000001u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52)) = (uint32_t)r3;
    goto L0800addc;
L0800aefc:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1284));
    r2 = 0x00000016u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x000000FFu) | ((r2 << 0) & 0x000000FFu);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1284)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 280));
    r3 = (r3 | 0x00010000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 280)) = (uint32_t)r3;
    r0 = 0x0000000Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800af18:
    r0 = ext_0800b8d4(r0, r1, r2, r3);
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1292));
    r1 = sh_lsl(r2, 0x0000001Du);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r2 & 0x0000000Fu);
    if (fN) goto L0800af72;
L0800af28:
    r2 = sh_lsl(r3, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0800af54;
L0800af2c:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r3 = (r3 >> 16) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r3) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800af3a;
L0800af38:
    goto L0800af38;
L0800af3a:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r3 = (r3 >> 16) & 0x0000000Fu;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L0800af44:
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r2 = (r2 & ~0x000F0000u) | ((r3 << 16) & 0x000F0000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284)) = (uint32_t)r2;
    r0 = 0x00000032u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800af18;
L0800af54:
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0800af70;
L0800af58:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    _res = (r3 & 0x000F0000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800af64;
L0800af62:
    goto L0800af62;
L0800af64:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r3 = (r3 >> 16) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0800af44;
L0800af70:
    goto L0800af70;
L0800af72:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1284));
    r3 &= ~0x000000FFu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1284)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 280));
    r3 &= ~0x00010000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 280)) = (uint32_t)r3;
    goto L0800aea2;
    return r0;
}
