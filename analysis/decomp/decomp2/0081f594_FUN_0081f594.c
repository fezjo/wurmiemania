// 0081f594 FUN_0081f594 size=58

void FUN_0081f594(int param_1,int param_2)

{
  int iVar1;
  undefined4 extraout_ECX;
  
  iVar1 = FUN_0081b84c(*(int **)(param_1 + 4));
  if ((param_2 < iVar1) || (*(int *)(param_1 + 0x10) + iVar1 < param_2)) {
    FUN_0081f6bc(param_1);
    FUN_0081b86c(*(int **)(param_1 + 4),param_2 >> 0x1f,extraout_ECX,param_2,param_2 >> 0x1f);
    return;
  }
  *(int *)(param_1 + 0x10) = param_2 - iVar1;
  return;
}

