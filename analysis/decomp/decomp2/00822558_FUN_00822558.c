// 00822558 FUN_00822558 size=43

void FUN_00822558(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 extraout_ECX;
  
  iVar1 = *(int *)(param_1 + 0x30);
  if (param_2 != iVar1) {
    if (iVar1 != 0) {
      FUN_00821d8c(iVar1,param_1);
      param_3 = extraout_ECX;
    }
    *(int *)(param_1 + 0x30) = param_2;
    if (param_2 != 0) {
      FUN_00821b5c(param_2,param_1,param_3);
    }
  }
  return;
}

