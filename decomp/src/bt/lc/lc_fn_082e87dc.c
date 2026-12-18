/*
 * lc_fn_082e87dc -- S865 stock function at 0x082e87dc (ledger extent 650 bytes).
 *
 * C conversion (Task EI, 2026-12-16) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ei.py, 2026-12-16): span 650; standard seeded differential PASS (128 cases); generic directed corpora 148+96 compared, zero failures; bespoke corpus 9 cases, zero failures; block coverage 17/17. Task EG's attribution of the 6 residual blocks to entry APSR state is REFUTED by audit: no residual gate consumes entry flags (the first flag-affecting instruction in the span is the orrs at 0x082e87fe, inside the span). The gates consume CALLER stack arguments and entry registers: the entry push.w (9 registers) + sub 0x54 place the loads at [sp+0x78..0x90] onto caller memory at [entry_sp+0x00..0x18], which the frame-poke model forms directly (frame offsets >= FRAME_PAD are the caller-memory region). 3 hand-built cases close the 6 residuals: word[E+0] == 0 with r1(entry) != the 0x082e886e global (0x082e88de, 0x082e88e8); halfwords [E+4] == [E+8] with entry r2 == entry r3 == 0 (0x082e88ac via the bne at 0x082e88aa -- the gate compares register r3 against [sp+8], both ldrsh loads -- then 0x082e8902), and words [E+0xc] == [E+0x10] == 0 (0x082e8906); word[E+0x10] == word[E+0x14] (0x082e890c). No entry-flag model was needed.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>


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
uint32_t lc_fn_082e87dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082e87dc;
L082e87dc:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = *(volatile uint32_t *)((_frame + 1044));
    r4 = (uint32_t)(int32_t)(*(volatile int16_t *)((_frame + 1032)));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r6;
    r3 = *(volatile uint32_t *)((_frame + 1024));
    r6 = *(volatile uint32_t *)((_frame + 1048));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r6;
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)((_frame + 1028)));
    r6 = *(volatile uint32_t *)((_frame + 912));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r0;
    r6 = (r6 | r3);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r1;
    r5 = *(volatile uint32_t *)((_frame + 1036));
    r4 = *(volatile uint32_t *)((uint8_t *)((_frame + 1036)) + 4);
    if (!fZ) goto L082e881c;
L082e8808:
    { int64_t _d = (int64_t)(r1) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r0)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e8a60;
L082e880e:
    r3 = *(volatile uint32_t *)((_frame + 940));
    r2 = sh_lsl(r3, 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
L082e8812:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L082e881c:
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0 * r5;
    r6 = 0x0833189Cu;
    r0 = r4 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = r6 + r1;
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + r1));
    r1 = 0x00004000u;
    r12 = (uint32_t)((int32_t)(int16_t)(r3 & 0xFFFFu) * (int32_t)(int16_t)(r12 & 0xFFFFu) + (int32_t)r1);
    r7 = (uint32_t)((int32_t)(r12 << 1) >> 16);
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)lr_ + 2));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r7;
    r12 = (uint32_t)((int32_t)(int16_t)(r3 & 0xFFFFu) * (int32_t)(int16_t)(r12 & 0xFFFFu) + (int32_t)r1);
    r7 = (uint32_t)((int32_t)(r12 << 1) >> 16);
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)lr_ + 4));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r7;
    r12 = (uint32_t)((int32_t)(int16_t)(r3 & 0xFFFFu) * (int32_t)(int16_t)(r12 & 0xFFFFu) + (int32_t)r1);
    r7 = (uint32_t)((int32_t)(r12 << 1) >> 16);
    r12 = r6 + r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + r0));
    r6 = *(volatile uint32_t *)((_frame + 912));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r7;
    r0 = (uint32_t)((int32_t)(int16_t)(r6 & 0xFFFFu) * (int32_t)(int16_t)(r0 & 0xFFFFu) + (int32_t)r1);
    r0 = (uint32_t)((int32_t)(r0 << 1) >> 16);
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 2));
    r0 = (uint32_t)((int32_t)(int16_t)(r6 & 0xFFFFu) * (int32_t)(int16_t)(r0 & 0xFFFFu) + (int32_t)r1);
    r0 = (uint32_t)((int32_t)(r0 << 1) >> 16);
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 4));
    r1 = (uint32_t)((int32_t)(int16_t)(r6 & 0xFFFFu) * (int32_t)(int16_t)(r0 & 0xFFFFu) + (int32_t)r1);
    r0 = ~0x00000003u;
    r1 = (uint32_t)((int32_t)(r1 << 1) >> 16);
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)((_frame + 928));
    r0 = r1 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)((_frame + 908));
    r1 = r1 + r0;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -8));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r6;
    r6 = *(volatile uint32_t *)((_frame + 908));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + r0));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -4));
    r1 = *(volatile uint32_t *)((_frame + 912));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e88b2;
L082e88ac:
    r3 = *(volatile uint32_t *)((_frame + 928));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e8902;
L082e88b2:
    r3 = *(volatile uint32_t *)((_frame + 928));
    r1 = *(volatile uint32_t *)((_frame + 908));
    r3 = 0x40000000u - r3;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r1 + sh_lsl(r3, 2u);
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r3 = ~0x00000003u;
    r2 = r3 * r2 + r1;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082e88cc:
    r3 = *(volatile uint32_t *)((_frame + 916));
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L082e890c;
L082e88d2:
    r0 = (r3 & ~sh_asr(r3, 31u));
L082e88d6:
    r3 = *(volatile uint32_t *)((_frame + 912));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e8a38;
L082e88de:
    r3 = *(volatile uint32_t *)((_frame + 920));
    r2 = *(volatile uint32_t *)((_frame + 908));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e8a60;
L082e88e8:
    r3 = *(volatile uint32_t *)((_frame + 940));
    r2 = *(volatile uint32_t *)((_frame + 916));
    r1 = *(volatile uint32_t *)((_frame + 908));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = *(volatile uint32_t *)((_frame + 916));
    r2 = sh_lsl(r2, 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = r1 + sh_lsl(r3, 2u);
    r0 = *(volatile uint32_t *)((_frame + 916));
    r3 = *(volatile uint32_t *)((uint8_t *)((_frame + 916)) + 4);
    r0 = r3 + sh_lsl(r0, 2u);
    goto L082e8812;
L082e8902:
    { int64_t _d = (int64_t)(r5) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r4)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e88b2;
L082e8906:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r0;
    goto L082e88d6;
L082e890c:
    r3 = *(volatile uint32_t *)((_frame + 948));
    r4 = 0x7FFFu;
    r0 = r3;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r0 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r0 = (uint32_t)_ea;
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 980));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r0;
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r3 + (r1 << 1))));
    r11 = (uint32_t)((int32_t)r8 >> (0x00000010u & 0xFFu));
    r3 = r3 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)((int32_t)(r3 << 1) >> 16);
    r3 = r4 - sh_asr(r3, 15u);
    r4 = *(volatile uint32_t *)((_frame + 968));
    r3 = (uint32_t)((int32_t)(r3 << 16) >> 16);
    r6 = r3 * r4;
    r4 = *(volatile uint32_t *)((_frame + 972));
    r6 = (uint32_t)((int32_t)(r6 << 1) >> 16);
    r5 = r3 * r4;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r2 + 4));
    r4 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r2 = (uint32_t)_ea;
    r8 = r8 & 0xFFFFu;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -8));
    r8 = r6 * r8;
    r12 = r4 + r7;
    r4 = *(volatile uint32_t *)((_frame + 976));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -12));
    r3 = r4 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r11 = r6 * r11;
    r9 = r4 + r7;
    r7 = *(volatile uint32_t *)((_frame + 956));
    r6 = *(volatile uint32_t *)((_frame + 908));
    lr_ = r0 * r7;
    r7 = (uint32_t)((int32_t)(lr_ << 1) >> 16);
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r7;
    r7 = *(volatile uint32_t *)((_frame + 932));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + (r1 << 2)));
    lr_ = r7;
    r8 = (uint32_t)((int32_t)r8 >> (0x0000000Fu & 0xFFu));
    r11 = r8 + sh_lsl(r11, 1u);
    r5 = (uint32_t)((int32_t)(r5 << 1) >> 16);
    r11 = r11 + r6;
    r6 = (uint32_t)((int32_t)r12 >> (0x00000010u & 0xFFu));
    r12 = r12 & 0xFFFFu;
    r3 = (uint32_t)((int32_t)(r3 << 1) >> 16);
    r6 = r5 * r6;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = r5 * r12;
    r5 = (uint32_t)((int32_t)r9 >> (0x00000010u & 0xFFu));
    r9 = r9 & 0xFFFFu;
    r9 = r3 * r9;
    r5 = r3 * r5;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint32_t *)((_frame + 952));
    r12 = (uint32_t)((int32_t)r12 >> (0x0000000Fu & 0xFFu));
    r4 = r0 * r4;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = r12 + sh_lsl(r6, 1u);
    r9 = (uint32_t)((int32_t)r9 >> (0x0000000Fu & 0xFFu));
    r3 = *(volatile uint32_t *)((_frame + 924));
    r5 = r9 + sh_lsl(r5, 1u);
    r11 = r11 + r12;
    r11 = r11 + r5;
    r5 = *(volatile uint16_t *)((_frame + 924));
    r4 = (uint32_t)((int32_t)(r4 << 1) >> 16);
    r3 = sh_asr(r3, 0x00000010u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r4 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r5 * r4;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = *(volatile uint32_t *)((_frame + 936));
    r4 = sh_asr(r4, 0x0000000Fu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = r4 + sh_lsl(r3, 1u);
    lr_ = lr_ + r7;
    r11 = r11 + r4;
    r4 = *(volatile uint32_t *)((_frame + 944));
    r7 = *(volatile uint32_t *)((_frame + 960));
    r3 = (uint32_t)((int32_t)lr_ >> (0x00000010u & 0xFFu));
    lr_ = lr_ & 0xFFFFu;
    lr_ = r4 * lr_;
    r0 = r7 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = *(volatile uint32_t *)((_frame + 964));
    lr_ = (uint32_t)((int32_t)lr_ >> (0x0000000Fu & 0xFFu));
    r10 = r10 + r7;
    r0 = (uint32_t)((int32_t)(r0 << 1) >> 16);
    lr_ = lr_ + sh_lsl(r3, 1u);
    r3 = (uint32_t)((int32_t)r10 >> (0x00000010u & 0xFFu));
    r10 = r10 & 0xFFFFu;
    r3 = r0 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 * r10;
    r0 = sh_asr(r0, 0x0000000Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r0 + sh_lsl(r3, 1u);
    r11 = r11 + lr_;
    r3 = *(volatile uint32_t *)((_frame + 920));
    r0 = r0 + r11;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r1 << 2))) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)((_frame + 924));
    r10 = *(volatile uint32_t *)((_frame + 936));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 932));
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r7;
    goto L082e88cc;
L082e8a38:
    r3 = *(volatile uint32_t *)((_frame + 960));
    r1 = *(volatile uint32_t *)((_frame + 908));
    *(volatile uint32_t *)((_frame + 1032)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 956));
    r4 = *(volatile uint32_t *)((_frame + 920));
    *(volatile uint32_t *)((_frame + 1028)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 952));
    r2 = *(volatile uint32_t *)((_frame + 928));
    *(volatile uint32_t *)((_frame + 1024)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 940));
    r1 = r1 + sh_lsl(r0, 2u);
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = r4 + sh_lsl(r0, 2u);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L082e8a60:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
