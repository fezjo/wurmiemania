// 0085cec0 FUN_0085cec0 size=33

void FUN_0085cec0(int param_1,int param_2)

{
  if (param_2 < 0) {
    param_2 = 0;
  }
  if (10000 < param_2) {
    param_2 = 10000;
  }
  if (param_2 != *(int *)(param_1 + 0x2c)) {
    *(int *)(param_1 + 0x2c) = param_2;
    FUN_0085cc44(param_1);
  }
  return;
}

