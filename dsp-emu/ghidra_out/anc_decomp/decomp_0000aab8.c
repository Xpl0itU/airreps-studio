
void FUN_0000aab8(void)

{
  int iVar1;
  int aiStack_24 [9];
  
  iVar1 = *(int *)(DAT_0000aaa8 + 0x78);
  if (iVar1 != 0) {
    if (*DAT_0000aaac < 0) {
      iVar1 = (*DAT_0000aae8)(iVar1,0,0,0);
      if (iVar1 == 0) {
        (*DAT_0000aafc)(DAT_0000aaf8);
        return;
      }
    }
    else {
      aiStack_24[0] = 0;
      (*DAT_0000aab0)(iVar1,aiStack_24);
      if (aiStack_24[0] != 0) {
        (*DAT_0000aab4)();
        return;
      }
    }
  }
  return;
}


