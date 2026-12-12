/* Ghidra decompilation of flash 0x08283A08 (FUN_08283a08) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

int FUN_08283a08(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int aiStack_1c [2];
  
  iVar5 = *(int *)(param_1 + 0x30);
  if (iVar5 == 0) {
    func_0x081fc2e4(uRam08283b10,uRam08283b0c,0);
    if (*(char *)(param_1 + 0x2e) == '\x03') {
      *(undefined1 *)(param_1 + 0x2e) = 4;
      func_0x08279f7c(param_1);
    }
    iVar3 = 0;
  }
  else {
    uVar4 = (uint)*(byte *)(param_1 + 0x2e);
    func_0x081fc2e4(uRam08283b10,uRam08283b14,2,*(undefined1 *)(iVar5 + 5),uVar4);
    iVar2 = iRam08283b24;
    iVar3 = iRam08283b2c;
    if (*(byte *)(iVar5 + 5) < 3) {
      uVar1 = *(undefined1 *)(param_1 + 0x2e);
      iVar3 = iRam08283b1c;
      switch(uVar1) {
      case 0:
        func_0x081fc2e4(uRam08283b10,uRam08283b18,0,uVar1,uVar4);
        iVar3 = iRam08283b1c;
        break;
      case 1:
        iVar3 = func_0x08279ea8(param_1);
        if (iVar3 == iRam08283b2c) {
          *(undefined1 *)(iVar5 + 5) = 1;
          *(undefined1 *)(param_1 + 0x2e) = 2;
        }
        else {
          func_0x08279ea2(param_1);
        }
        break;
      case 2:
        func_0x081fc2e4(uRam08283b10,uRam08283b28,0,uVar1,uVar4);
        iVar3 = iRam08283b2c;
        break;
      case 3:
        iVar3 = func_0x0828381c(param_1,iVar5,0);
        if (iVar3 == 0) {
          *(undefined1 *)(iVar5 + 5) = 3;
          iVar3 = iRam08283b2c;
        }
        else if (iVar3 == iRam08283b30) {
          func_0x081fc2e4(uRam08283b10,uRam08283b34,2,*(undefined1 *)(iVar5 + 5),param_1 + 0x24);
          if (*(char *)(iVar5 + 5) != '\x02') {
            *(undefined1 *)(iVar5 + 5) = 2;
            *(undefined4 *)(param_1 + 0x28) = uRam08283b38;
            func_0x08281bd8(param_1 + 0x24);
            iVar3 = iRam08283b2c;
          }
        }
        else {
          if (*(code **)(iVar5 + 0x10) != (code *)0x0) {
            aiStack_1c[0] = iVar3;
            (**(code **)(iVar5 + 0x10))(2,aiStack_1c,*(undefined4 *)(iVar5 + 0x20));
          }
          func_0x082839d4(param_1 + 0x30,iVar5);
          iVar3 = iRam08283b1c;
        }
        break;
      case 4:
        func_0x081fc2e4(uRam08283b10,uRam08283b20,0,uVar1,uVar4);
        iVar3 = iVar2;
      }
    }
  }
  return iVar3;
}

