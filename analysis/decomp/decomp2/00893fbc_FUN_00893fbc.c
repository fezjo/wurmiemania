// 00893fbc FUN_00893fbc size=40

void FUN_00893fbc(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0xc);
  if (param_2 != iVar1) {
    if (iVar1 != 0) {
      FUN_00893734(iVar1,param_1);
    }
    if (param_2 != 0) {
      FUN_0089370c(param_2,param_1);
    }
  }
  return;
}

