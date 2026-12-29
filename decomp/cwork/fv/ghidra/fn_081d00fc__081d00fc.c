/*
 * fn_081d00fc — S865 CM4 image, flash 0x081D00FC.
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
uint32_t ext_08309fb0();
uint32_t ext_0830a390();

undefined4 fn_081d00fc(uint param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  undefined4 local_14;
  undefined4 uStack_10;
  
  if ((param_1 & 0xe0) == 0) {
    local_14 = param_2;
    uStack_10 = param_3;
    ext_08309fb0(&local_14);
    *(uint32_t *)(*(uint32_t *)(uintptr_t)0x081D0130) = *(uint32_t *)(*(uint32_t *)(uintptr_t)0x081D0130) & ~(1 << (param_1 & 0xff));
    ext_0830a390(local_14);
    uVar1 = 0;
  }
  else {
    uVar1 = 0xfffffffc;
  }
  return uVar1;
}

