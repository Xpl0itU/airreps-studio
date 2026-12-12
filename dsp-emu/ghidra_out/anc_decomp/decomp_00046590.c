
/* WARNING: Control flow encountered bad instruction data */

undefined4 FUN_00046590(undefined4 param_1,int param_2,uint param_3)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  uint uVar4;
  int iStack_28;
  int aiStack_24 [9];
  
  uVar1 = 0;
  iStack_28 = 0;
  aiStack_24[0] = 0;
  if (param_3 != 6) {
    puVar2 = (undefined4 *)(*DAT_00046578)(100);
    if (puVar2 != (undefined4 *)0x0) {
      iVar3 = 0x30;
      uVar4 = param_3 - 8;
      if (5 < param_3 - 8) {
        if (5 < param_3) {
          (*DAT_00046658)(DAT_00046650,DAT_00046654);
          cust0();
                    /* WARNING: Bad instruction - Truncating control flow here */
          halt_baddata();
        }
        iVar3 = 1;
        uVar4 = param_3;
        if ((param_3 & 1) != 0) {
          iVar3 = 2;
        }
      }
      aiStack_24[0] = 1 << 0x20 - (0x20 - (uVar4 >> 1 & 0x1f));
      iStack_28 = iVar3;
      (*DAT_0004657c)(puVar2,0,100);
      (*DAT_00046580)(&iStack_28,aiStack_24,puVar2);
      uVar1 = DAT_00046574;
      puVar2[3] = param_2 + 0x61;
      (*DAT_00046584)(0,uVar1,5,param_1,param_2,param_3,iStack_28,aiStack_24[0]);
      (*DAT_00046588)(puVar2,*puVar2,param_1);
      (*DAT_0004658c)(puVar2);
      uVar1 = 0xffffffff;
      if (iStack_28 != 0) {
        uVar1 = 0;
      }
      return uVar1;
    }
    (*DAT_00046638)(0,DAT_00046634,0);
    uVar1 = 0xffffffff;
  }
  return uVar1;
}


