// 00869f64 FUN_00869f64 size=96

void FUN_00869f64(int *param_1,int param_2)

{
  int iVar1;
  
  if (param_2 < 0) {
    FUN_00804914("Assertion failure");
  }
  if (param_1[3] < param_2) {
    (**(code **)(*param_1 + 0x1c))(param_1,param_2);
  }
  iVar1 = param_1[2];
  if ((iVar1 < param_2) && ((*(byte *)(param_1 + 6) & 2) != 0)) {
    FUN_0080315c((undefined4 *)(param_1[7] + param_1[8] * iVar1),(param_2 - iVar1) * param_1[8],0);
  }
  param_1[2] = param_2;
  return;
}

