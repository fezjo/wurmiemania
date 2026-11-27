// 0087fca4 FUN_0087fca4 size=62

void FUN_0087fca4(int *param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 extraout_ECX;
  
  iVar1 = param_1[0x29];
  if (param_2 != iVar1) {
    if (iVar1 != 0) {
      FUN_00821d8c(iVar1,(int)param_1);
      param_3 = extraout_ECX;
    }
    param_1[0x29] = param_2;
    if (param_2 != 0) {
      FUN_00821b5c(param_2,(int)param_1,param_3);
    }
    if ((*(byte *)(param_1 + 7) & 1) == 0) {
      FUN_0087e008(param_1);
    }
  }
  return;
}

