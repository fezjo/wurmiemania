// 0085cf30 FUN_0085cf30 size=38

void FUN_0085cf30(int param_1,int param_2)

{
  if ((param_2 != -1) && (param_2 < 0)) {
    param_2 = 0;
  }
  if (param_2 != *(int *)(param_1 + 0x44)) {
    *(int *)(param_1 + 0x44) = param_2;
    FUN_0085d078(param_1);
    FUN_0085cc44(param_1);
  }
  return;
}

