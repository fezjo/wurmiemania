// 00892f7c FUN_00892f7c size=35

void FUN_00892f7c(int param_1,int param_2)

{
  if (param_2 != *(int *)(param_1 + 0x14)) {
    FUN_00804914("Assertion failure");
  }
  *(undefined4 *)(param_1 + 0x14) = 0;
  return;
}

