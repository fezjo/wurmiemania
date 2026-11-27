// 008478a8 FUN_008478a8 size=18

void FUN_008478a8(int param_1,int param_2)

{
  *(int *)(param_2 + 4) = param_1;
  if (*(int **)(param_1 + 0x4c) != (int *)0x0) {
    FUN_00819188(*(int **)(param_1 + 0x4c),param_2);
  }
  return;
}

