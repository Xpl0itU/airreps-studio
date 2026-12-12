
void FUN_0002b148(short param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = param_1 * 0x4c + DAT_0002b138;
  (*DAT_0002b140)(iVar1,param_2);
  memw();
  if (*DAT_0002b13c != 0) {
    return;
  }
  (*DAT_0002b144)(iVar1,param_2);
  return;
}


