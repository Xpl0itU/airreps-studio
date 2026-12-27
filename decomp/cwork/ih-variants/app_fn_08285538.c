/*
 * app_fn_08285538 -- S865 stock function at 0x08285538.
 *
 * C conversion (Task FV, 2026-12-20) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FV run, 2026-12-20): byte ladder across GCC
 * 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0 (no byte-identical build); semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 7/7 (full).
 * Winning candidate source: ghidra — Ghidra 11.4.2 decompiler output, mechanically adapted by tools/fv_adapt.py (FU adapter spec: FUN_ -> census symbol / ext_ callees, undefinedN typedefs, DAT_ pool words as memory reads);
 * source of record for the proof is
 * cwork/fv/ghidra/fn_08285538__08285538.c.
 */
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint32_t uint;
typedef uint16_t ushort;
typedef uint8_t uchar;
typedef uint8_t byte;
typedef uint8_t undefined;
typedef uint8_t undefined1;
typedef uint16_t undefined2;
typedef uint32_t undefined4;
typedef uint64_t undefined8;
typedef uint8_t code;
#define CONCAT88(a, b) ((uint64_t)(uint64_t)(a) << 32 | (uint32_t)(b))
#define CONCAT44(a, b) ((uint64_t)(uint32_t)(a) << 32 | (uint32_t)(b))
#define CONCAT42(a, b) ((uint64_t)(uint32_t)(a) << 16 | (uint16_t)(b))
#define CONCAT24(a, b) ((uint32_t)(uint16_t)(a) << 32 | (uint32_t)(b))
#define CONCAT22(a, b) ((uint32_t)(uint16_t)(a) << 16 | (uint16_t)(b))
#define CONCAT21(a, b) ((uint32_t)(uint16_t)(a) << 8 | (uint8_t)(b))
#define CONCAT12(a, b) ((uint32_t)(uint8_t)(a) << 16 | (uint16_t)(b))
#define CONCAT11(a, b) ((uint16_t)(uint8_t)(a) << 8 | (uint8_t)(b))
#define CARRY4(a, b) ((uint32_t)(((uint64_t)(uint32_t)(a) + \
    (uint32_t)(b)) >> 32))
uint32_t ext_082853bc(uint32_t);

char * fn_08285538(char *param_1)

{
  short sVar1;
  ushort uVar2;
  
  if (*param_1 == '\x03') {
    sVar1 = ext_082853bc((uint32_t)(uintptr_t)(param_1 + 7));
    uVar2 = sVar1 * 4 + 9;
  }
  else {
    if (*param_1 != '\x05') {
      return (char *)0x0;
    }
    sVar1 = ext_082853bc((uint32_t)(uintptr_t)(param_1 + 5));
    uVar2 = sVar1 + 7;
  }
  return param_1 + uVar2;
}

