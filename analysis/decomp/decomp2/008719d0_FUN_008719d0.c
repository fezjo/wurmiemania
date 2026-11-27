// 008719d0 FUN_008719d0 size=11

int FUN_008719d0(int param_1,int param_2)

{
  return *(int *)(param_1 + 4) + param_2 * *(int *)(param_1 + 8) * 4;
}

