// 00853a00 FUN_00853a00 size=33

void FUN_00853a00(int param_1,int *param_2,undefined4 param_3)

{
  *(int **)(param_1 + 0x260) = param_2;
  if (param_2 != (int *)0x0) {
    FUN_00821b5c((int)param_2,param_1,param_3);
    FUN_0084b9d0(param_2,0);
  }
  return;
}

