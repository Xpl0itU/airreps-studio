
undefined4 FUN_00029880(int param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  (*DAT_00029868)(DAT_00029858,DAT_0002985c,7,param_2,*(undefined4 *)(param_1 + 0x14),
                  *(undefined4 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 8),
                  *(undefined4 *)(param_1 + 0x18),1,param_3);
  if (param_3 == 0) {
    if (param_2 == 5) {
      iVar1 = *(int *)(param_1 + 0x20);
      if (iVar1 != 2) {
        if (iVar1 == 1) {
          (*DAT_00029a5c)(DAT_00029964,DAT_00029968,0);
          goto LAB_00029a7c;
        }
        if (iVar1 != 0) goto LAB_00029a8d;
      }
      (*DAT_0002996c)(DAT_0002995c,DAT_00029960,0);
LAB_00029992:
      uVar3 = 0x2b;
      uVar2 = DAT_00029958;
LAB_00029a81:
      (*DAT_00029a60)(uVar2,uVar3,1,1,param_1);
    }
    else if (param_2 == 7) {
      if (*(int *)(param_1 + 0x20) == 1) {
        (*DAT_000299a4)(DAT_0002999c,DAT_000299a0,0);
LAB_00029a7c:
        uVar3 = 0x21;
        uVar2 = DAT_00029a50;
        goto LAB_00029a81;
      }
      if (*(int *)(param_1 + 0x20) == 0) {
        (*DAT_000298f4)(DAT_000298ec,DAT_000298f0,0);
        goto LAB_00029992;
      }
    }
LAB_00029a8d:
    (*DAT_00029a64)(0,0);
    (*DAT_00029a68)();
    (*DAT_00029a6c)(0);
    uVar2 = DAT_00029a54;
    goto LAB_00029aa8;
  }
  (*DAT_0002986c)(0,*(undefined1 *)(param_1 + 0x20));
  (*DAT_00029870)(0,*(undefined4 *)(param_1 + 0x14));
  (*DAT_00029874)(1);
  (*DAT_00029878)(0,1);
  if (param_2 == 5) {
    iVar1 = *(int *)(param_1 + 0x20);
    if (iVar1 == 2) {
      (*DAT_000299c8)(DAT_000299bc,DAT_000299c0,0);
      uVar3 = 0x98;
      uVar2 = DAT_000299c4;
    }
    else {
      if (iVar1 == 1) {
        (*DAT_000299f8)(DAT_000299e8,DAT_000299ec,0);
        goto LAB_00029a16;
      }
      if (iVar1 != 0) goto LAB_00029a28;
      (*DAT_0002992c)(DAT_00029920,DAT_00029924,0);
      uVar3 = 0x97;
      uVar2 = DAT_00029928;
    }
LAB_00029a1c:
    (*DAT_000299fc)(uVar2,uVar3,1,1,param_1);
  }
  else if (param_2 == 7) {
    (*DAT_0002987c)(DAT_00029860,DAT_00029864,0);
LAB_00029a16:
    uVar3 = 0x9a;
    uVar2 = DAT_000299e4;
    goto LAB_00029a1c;
  }
LAB_00029a28:
  (*DAT_00029a00)(0xc0000000,0x10000000,0x10000000);
  (*DAT_00029a04)(DAT_000299f0,0x100,0x100);
  uVar2 = DAT_000299f4;
LAB_00029aa8:
  (*DAT_00029a70)(DAT_00029a58,uVar2,0);
  return 0;
}


