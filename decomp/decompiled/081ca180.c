/* Ghidra decompilation of flash 0x081CA180 (FUN_081ca180) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

void FUN_081ca180(undefined4 param_1,undefined4 *param_2,undefined4 *param_3,undefined4 *param_4)

{
  for (; param_3 < param_4; param_3 = param_3 + 1) {
    *param_3 = *param_2;
    param_2 = param_2 + 1;
  }
  return;
}

