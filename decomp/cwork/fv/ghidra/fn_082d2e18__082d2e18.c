/*
 * fn_082d2e18 — S865 CM4 image, flash 0x082D2E18.
 * GENERATED candidate (Ghidra 11.4.2 decompiler output,
 * Task FV mechanical adapter fv_adapt.py) — FUN_ renamed
 * to the census symbol / ext_ callees, DAT_ pool words
 * as memory reads. Proof decides: this file converts
 * nothing until the ae2_probe ladder records C-byte or
 * C-semantic for it.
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
uint32_t ext_08267dd4();
#define DAT_082d2e34 (*(uint32_t *)(uintptr_t)0x082D2E34)
#define DAT_082d2e38 (*(uint32_t *)(uintptr_t)0x082D2E38)

undefined4 fn_082d2e18(int param_1)

{
  undefined4 uVar1;
  
  if (*(int *)(param_1 + 0xc) == 0) {
    ext_08267dd4(DAT_082d2e38,DAT_082d2e34,0x38b);
  }
  uVar1 = *(undefined4 *)(param_1 + 0xc);
  *(undefined4 *)(param_1 + 0xc) = 0;
  return uVar1;
}

