// 0089370c FUN_0089370c size=40

void FUN_0089370c(int param_1,int param_2)

{
  int iVar1;
  
  if (param_2 != 0) {
    iVar1 = FUN_00819390(*(int *)(param_1 + 0x30),param_2);
    if (iVar1 < 0) {
      FUN_00819188(*(int **)(param_1 + 0x30),param_2);
      *(int *)(param_2 + 0xc) = param_1;
    }
  }
  return;
}

