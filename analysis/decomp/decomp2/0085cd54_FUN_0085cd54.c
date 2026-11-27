// 0085cd54 FUN_0085cd54 size=33

void FUN_0085cd54(int param_1,int param_2)

{
  if (param_2 < 0) {
    param_2 = 0;
  }
  if (10000 < param_2) {
    param_2 = 10000;
  }
  if (param_2 != *(int *)(param_1 + 0x10)) {
    *(int *)(param_1 + 0x10) = param_2;
    FUN_0085cc44(param_1);
  }
  return;
}

