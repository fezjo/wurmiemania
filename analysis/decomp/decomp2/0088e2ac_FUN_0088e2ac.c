// 0088e2ac FUN_0088e2ac size=43

void FUN_0088e2ac(int *param_1,undefined4 param_2,undefined4 param_3)

{
  if ((char)param_1[0x2a] != (char)param_2) {
    *(char *)(param_1 + 0x2a) = (char)param_2;
    FUN_00803d80(param_1,param_2,param_3);
  }
  return;
}

