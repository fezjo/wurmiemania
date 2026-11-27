// 008253f4 FUN_008253f4 size=20

void FUN_008253f4(int *param_1,undefined4 param_2,undefined4 param_3)

{
  if ((char)param_2 != (char)param_1[6]) {
    *(char *)(param_1 + 6) = (char)param_2;
    FUN_00803d80(param_1,param_2,param_3);
  }
  return;
}

