/*
 * fn_0826be34 — S865 CM4 image, flash 0x0826BE34.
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
uint32_t ext_081fc7fc();
#define DAT_0826be58 (*(uint32_t *)(uintptr_t)0x0826BE58)

void fn_0826be34(int param_1)

{
  if ((param_1 == 0) || (*(char *)(param_1 + 0x10) == '\0')) {
    ext_081fc7fc(0,DAT_0826be58 + 0x46,DAT_0826be58,0x406);
  }
  *(char *)(param_1 + 0x10) = *(char *)(param_1 + 0x10) + '\x01';
  return;
}

