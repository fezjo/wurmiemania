// 0086e3d4 FUN_0086e3d4 size=101

void FUN_0086e3d4(int *param_1)

{
  int iVar1;
  
  if (param_1[2] != 0) {
    FUN_00804914("Assertion failure");
  }
  if (DAT_008c86c8 == 0) {
    FUN_00804914("Assertion failure");
  }
  iVar1 = (**(code **)(*param_1 + 4))();
  param_1[2] = iVar1;
  if (iVar1 != 0) {
    param_1[1] = DAT_008c86c8;
    FUN_00819188(*(int **)(DAT_008c86c8 + 0x34),(int)param_1);
  }
  return;
}

