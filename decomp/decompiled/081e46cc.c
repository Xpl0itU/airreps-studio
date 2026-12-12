/* Ghidra decompilation of flash 0x081E46CC (FUN_081e46cc) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

undefined4 FUN_081e46cc(int param_1,undefined4 param_2,undefined4 *param_3)

{
  int iVar1;
  undefined4 *extraout_r2;
  undefined4 uVar2;
  undefined4 uStack_14;
  undefined4 *puStack_10;
  
  iVar1 = iRam081e4744;
  if (param_1 != 0) {
    return 1;
  }
  uStack_14 = param_2;
  puStack_10 = param_3;
  switch(param_2) {
  case 4:
    func_0x081e4590();
    break;
  case 5:
    func_0x081e45a4();
    break;
  case 6:
    iVar1 = func_0x081e45d8();
    if (iVar1 == 0) {
      *extraout_r2 = 0;
      return 0;
    }
    *extraout_r2 = 1;
    break;
  case 9:
    func_0x08309840(&uStack_14);
    uVar2 = *(undefined4 *)(iVar1 + 0x38);
    goto code_r0x081e4722;
  case 10:
    func_0x08309840(&uStack_14);
    uVar2 = *(undefined4 *)(iVar1 + 0x14);
code_r0x081e4722:
    *param_3 = uVar2;
    func_0x08309270(uStack_14);
    break;
  case 0xd:
    func_0x081e45e8(0);
    break;
  case 0xe:
    if (*piRam081e4748 != 0) {
      return 0x15;
    }
    return 0;
  }
  return 0;
}

