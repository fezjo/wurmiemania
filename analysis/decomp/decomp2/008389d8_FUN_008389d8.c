// 008389d8 FUN_008389d8 size=31

void FUN_008389d8(int *param_1,int param_2)

{
  FUN_008194d0((int *)*param_1,param_2);
  if (*(int *)(*param_1 + 8) == 0) {
    FUN_00803b84((int *)*param_1);
    *param_1 = 0;
  }
  return;
}

