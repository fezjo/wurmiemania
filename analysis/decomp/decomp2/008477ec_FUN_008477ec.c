// 008477ec FUN_008477ec size=24

void FUN_008477ec(int *param_1,undefined4 param_2,undefined4 param_3)

{
  if ((char)param_2 != (char)param_1[0x10]) {
    *(char *)(param_1 + 0x10) = (char)param_2;
    FUN_00803d80(param_1,param_2,param_3);
  }
  return;
}

