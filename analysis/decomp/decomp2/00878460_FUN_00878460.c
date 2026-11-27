// 00878460 FUN_00878460 size=53

void FUN_00878460(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = FUN_00819390(*(int *)(param_1 + 0xc),param_2);
  if (-1 < iVar1) {
    FUN_00804914("Assertion failure");
  }
  FUN_00819188(*(int **)(param_1 + 0xc),param_2);
  return;
}

