// 00801440 FUN_00801440 size=6

void FUN_00801440(int param_1)

{
  *(int *)param_1 = param_1;
  *(int *)(param_1 + 4) = param_1;
  return;
}

