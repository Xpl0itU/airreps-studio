/* Ghidra decompilation of flash 0x082C5A2C (FUN_082c5a2c) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

undefined4 FUN_082c5a2c(undefined1 *param_1)

{
  int *piVar1;
  undefined2 uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  ushort *puVar6;
  undefined4 uVar7;
  int iVar8;
  undefined1 uVar9;
  int iVar10;
  undefined1 uStack_1c;
  undefined1 uStack_1b;
  undefined1 uStack_1a;
  
  piVar1 = piRam082c5bcc;
  iVar10 = *piRam082c5bcc;
  iVar3 = func_0x082d2d38(*(undefined1 *)(iVar10 + 4),param_1);
  if (iVar3 == 0) {
    return 1;
  }
  switch(*param_1) {
  case 0:
    uVar4 = func_0x082cf654(0x11);
    uVar5 = func_0x082cf654(3);
    if (uVar5 < uVar4) {
      uVar7 = 0x11;
    }
    else {
      uVar7 = 3;
    }
    uVar2 = func_0x082cf654(uVar7);
    *(undefined2 *)(param_1 + 8) = uVar2;
    *param_1 = 1;
    return 1;
  case 1:
    puVar6 = (ushort *)func_0x082d287c(*piVar1 + 0x334,param_1[1] | 0x10,1);
    if (puVar6 == (ushort *)0x0) {
      return 0;
    }
    if ((int)((uint)*(byte *)(iVar10 + 0x1d2) << 0x1b) < 0) {
      iVar3 = iVar10 + 0x19c;
      if (*(char *)(iRam082c5bd0 + 0x10) == '\x01') {
        func_0x08298fc4(iVar3,0x10);
        func_0x082cf614(*(undefined1 *)(iVar10 + 4),0,0x11,*(undefined4 *)(param_1 + 0xc));
        uVar9 = param_1[1];
        uVar7 = func_0x082d2e18(param_1);
        func_0x082c409c(iVar3,uVar9,uVar7);
        uVar9 = 2;
        goto code_r0x082c5ad0;
      }
      func_0x08309de0(iVar3,(int)puVar6 + *puVar6 + 1,0x10);
      func_0x082cf614(*(undefined1 *)(iVar10 + 4),1,2,*(undefined4 *)(param_1 + 0xc));
      uStack_1c = param_1[1];
      uStack_1b = 8;
      uVar7 = func_0x082d2e18(param_1);
      func_0x082bb5fc(&uStack_1c,uVar7);
    }
    else {
      func_0x082cf614(*(undefined1 *)(iVar10 + 4),1,3,*(undefined4 *)(param_1 + 0xc));
      uStack_1c = param_1[1];
      uStack_1b = 8;
      uStack_1a = 0x18;
      uVar7 = func_0x082d2e18(param_1);
      func_0x082bb61c(&uStack_1c,uVar7);
    }
    uVar9 = 3;
code_r0x082c5ad0:
    *param_1 = uVar9;
    func_0x08309150(puVar6);
    return 0;
  case 2:
    iVar3 = func_0x082d2854(*piVar1 + 0x334,param_1[1],8);
    if (iVar3 != 0) {
      uVar9 = *(undefined1 *)(iVar10 + 0xd2);
      iVar8 = iVar10 + 6;
code_r0x082c5b5e:
      func_0x082c3382(iVar10 + 0x19c,iVar10 + 0x1bc,iVar8,uVar9,iVar10 + 0xd4);
      goto code_r0x082c5b6c;
    }
    iVar3 = func_0x082d2868(*piVar1 + 0x334,param_1[1],8);
    break;
  case 3:
    iVar3 = func_0x082d285e(*piVar1 + 0x334,param_1[1],8);
    if (iVar3 != 0) {
      uVar9 = *(undefined1 *)(iVar10 + 0xd2);
      iVar8 = iRam082c5bd4;
      goto code_r0x082c5b5e;
    }
    iVar3 = func_0x082d2872(*piVar1 + 0x334,param_1[1],8);
    break;
  default:
    func_0x08267dd4(uRam082c5bdc,uRam082c5bd8,0x14f9);
    return 0;
  }
  if (iVar3 == 0) {
    return 0;
  }
code_r0x082c5b6c:
  func_0x08309150(iVar3);
  return 2;
}

