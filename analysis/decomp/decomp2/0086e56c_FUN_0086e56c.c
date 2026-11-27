// 0086e56c FUN_0086e56c size=28

void FUN_0086e56c(int *param_1)

{
  if (param_1[2] != 0) {
    (**(code **)(*param_1 + 8))();
    param_1[2] = 0;
    param_1[1] = 0;
  }
  return;
}

