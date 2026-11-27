// 0085cf0c FUN_0085cf0c size=33

void FUN_0085cf0c(int param_1,int param_2)

{
  if (param_2 < 0) {
    param_2 = 0;
  }
  if (10000 < param_2) {
    param_2 = 10000;
  }
  if (param_2 != *(int *)(param_1 + 0x40)) {
    *(int *)(param_1 + 0x40) = param_2;
    FUN_0085cc44(param_1);
  }
  return;
}

