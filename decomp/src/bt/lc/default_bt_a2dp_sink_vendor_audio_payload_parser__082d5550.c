/*
 * default_bt_a2dp_sink_vendor_audio_payload_parser -- S865 stock function at 0x082d5550 (ledger extent 26 bytes).
 *
 * C conversion (Task NC3-5550, 2026-12-29) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Derivation: standalone candidate derived from this record's OWN stock
 * disassembly (Task NC3-B §2, decomp/cwork/nc3b/disasm-082d5528-082d5550.txt,
 * sha256 9763b7c72cec7e311d9761c8b572880fe9f4cf0499d91e82304c49f9ab63ab1c).
 * It replaces the previous source of record
 * (default_bt_a2dp_sink_vendor_frame_size_parser__082d5528_alt.c), whose body
 * was byte-identical to sibling 0x082d5528's: wrong log-name literal
 * (0x08330EBA, here 0x08330F1A), wrong report line (0xA6, here 0xB6) and
 * wrong return (constant 0; stock tail-calls the report callee 0x08267dd4
 * after popping {r3, lr}, so the callee's result is returned).
 * Callees are external symbols (ext_*), resolved by the link map.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t default_bt_a2dp_sink_vendor_audio_payload_parser__082d5550(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d5550;
L082d5550:
    *(uint32_t *)(_frame + 1016) = r3;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x08330F1Au;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r1 = 0x08330EFDu;
    r0 = 0x0832E881u;
    r2 = 0x000000B6u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 1016);
    r0 = ext_08267dd4(r0, r1, r2, r3);
    return r0;
}
