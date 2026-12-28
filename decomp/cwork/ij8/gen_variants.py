#!/usr/bin/env python3
"""Task IJ8 variants. Each body hand-transcribed from the shipped
source in before/<addr>.c per IJ/IJ5/IJ7 rules."""
import json, os
D = os.path.dirname(os.path.abspath(__file__))
HDR = """/*
 * {sym} — S865 stock function at 0x{addr}.
 *
 * Task IJ8 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ8 / adjudication-ij8.json).
 *
 * {desc}
 */
"""
def emit(addr, sym, desc, includes, code):
    txt = HDR.format(sym=sym, addr=addr[2:].upper(), desc=desc)
    txt += "".join(f"#include <{h}>\n" for h in includes) + "\n" + code
    open(os.path.join(D, 'variants', addr + '.c'), 'w').write(txt)

att = {r['address']: r for r in json.load(open(os.path.join(D, 'attempt.json')))}
def sym_of(a):
    return att[a]['symbol'] or f"fn_{a[2:]}"

RET0 = "Returns 0 unconditionally; no parameter is read."
RET1 = "Returns 1 unconditionally; no parameter is read."
IDENT = "Identity: returns its first argument unchanged."
SIG = "(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)"

for a in ['0x081e458c','0x082832b2','0x08285804','0x082832be','0x08265648',
          '0x08265654','0x082961fe','0x081f4e84','0x08203e40','0x08305344',
          '0x0828329e','0x082972f2','0x08297eb0','0x081ce834','0x082961da',
          '0x082961e6','0x082961ea','0x0828196c']:
    s = sym_of(a)
    emit(a, s, RET0, ['stdint.h'],
         f"uint32_t {s}{SIG}\n{{\n    return 0;\n}}\n")

for a in ['0x082972d0','0x082693ac','0x0820300e','0x08202d5e','0x081efdd2',
          '0x0821bd66','0x082d3aae','0x081e4964','0x082dfc28','0x083441e0',
          '0x082e269a','0x082972c2','0x083466c4','0x083611f4','0x082ddf70',
          '0x082972ea']:
    s = sym_of(a)
    emit(a, s, IDENT, ['stdint.h', 'stddef.h'],
         f"uint32_t {s}(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)\n"
         f"{{\n    return value;\n}}\n")

emit('0x081fdb2e', sym_of('0x081fdb2e'), RET1, ['stdint.h'],
     f"uint32_t {sym_of('0x081fdb2e')}{SIG}\n{{\n    return 1;\n}}\n")
emit('0x081fd168', sym_of('0x081fd168'),
     "Returns 7 unconditionally; no parameter is read.", ['stdint.h'],
     f"uint32_t {sym_of('0x081fd168')}{SIG}\n{{\n    return 7;\n}}\n")
emit('0x08296bbc', sym_of('0x08296bbc'),
     "Returns 0x13 (19) unconditionally; no parameter is read.", ['stdint.h'],
     f"uint32_t {sym_of('0x08296bbc')}{SIG}\n{{\n    return 19;\n}}\n")
emit('0x0823691c', sym_of('0x0823691c'),
     "Returns the bitwise complement of 0x1b00 (mvn.w r0, #0x1b00); "
     "no parameter is read.", ['stdint.h', 'stddef.h'],
     f"uint32_t {sym_of('0x0823691c')}{SIG}\n{{\n    return ~0x1b00u;\n}}\n")
emit('0x08235d1c', sym_of('0x08235d1c'),
     "Stores the low byte of value at byte offset 0xe3 of obj and returns obj.",
     ['stdint.h', 'stddef.h'],
     f"uint32_t {sym_of('0x08235d1c')}(uint32_t obj, uint32_t value, uint32_t a2, uint32_t a3)\n"
     f"{{\n    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 0xe3) = (uint8_t)value;\n"
     f"    return obj;\n}}\n")
emit('0x08346df4', sym_of('0x08346df4'),
     "Returns obj when obj is null; otherwise returns the 32-bit word "
     "at obj - 12 (cbz / ldr [r0, #-0xc] leaf).", ['stdint.h'],
     f"uint32_t {sym_of('0x08346df4')}(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)\n"
     f"{{\n    if (obj == 0) {{\n        return obj;\n    }}\n"
     f"    return *(uint32_t *)((uint8_t *)(uintptr_t)obj + -12);\n}}\n")
emit('0x0829b5d8', sym_of('0x0829b5d8'),
     "Returns (value + 12) truncated to 16 bits (adds/uxth leaf); "
     "the other parameters are not read.", ['stdint.h'],
     f"uint32_t {sym_of('0x0829b5d8')}(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)\n"
     f"{{\n    return ((value + 12) & 0xffff);\n}}\n")
emit('0x0833edd2', sym_of('0x0833edd2'),
     "Stores value in the word 8 bytes before obj (str r1, [r0, #-0x8] leaf).",
     ['stdint.h'],
     f"void {sym_of('0x0833edd2')}(uint32_t obj, uint32_t value, uint32_t a2, uint32_t a3)\n"
     f"{{\n    *(uint32_t *)((uint8_t *)(uintptr_t)obj + -8) = value;\n}}\n")
emit('0x0828ea78', sym_of('0x0828ea78'),
     "Stores the constant 3 in the word pointed to by obj and returns 0; "
     "the first argument is not read.", ['stdint.h', 'stddef.h'],
     f"uint32_t {sym_of('0x0828ea78')}(uint32_t a0, uint32_t obj, uint32_t a2, uint32_t a3)\n"
     f"{{\n    *(uint32_t *)(uintptr_t)obj = 3;\n    return 0;\n}}\n")
emit('0x081e48e6', sym_of('0x081e48e6'),
     "The subs/rsbs/adcs leaf chain on value: negates (value - 1), then "
     "adds (value - 1) back with the carry out of the negation; the "
     "other parameters are not read.", ['stdint.h', 'stddef.h'],
     f"uint32_t {sym_of('0x081e48e6')}(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)\n"
     f"{{\n    uint32_t decremented = value - 1u;\n"
     f"    uint32_t result = 0u - decremented;\n"
     f"    uint32_t carry = (decremented == 0u) ? 1u : 0u; /* C out of rsbs: no borrow */\n"
     f"\n    result = result + decremented + carry;\n"
     f"    return result;\n}}\n")
for a, callee in [('0x0826bbac', 'ext_0826bba8'), ('0x082786cc', 'ext_08277e78')]:
    s = sym_of(a)
    emit(a, s,
         f"Wrapper: forwards all four arguments to {callee} and returns its result.",
         ['stdint.h', 'stddef.h'],
         f"uint32_t {callee}(uint32_t, uint32_t, uint32_t, uint32_t);\n\n"
         f"uint32_t {s}{SIG}\n{{\n    return {callee}(a0, a1, a2, a3);\n}}\n")
print('variants written:', len(os.listdir(os.path.join(D, 'variants'))))
