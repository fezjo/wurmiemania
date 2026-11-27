// 00880eac FUN_00880eac size=49

void FUN_00880eac(int *param_1)

{
  if (param_1[0xc] < 1) {
    FUN_00804914("Assertion failure");
  }
  param_1[0xc] = param_1[0xc] + -1;
  if (param_1[0xc] == 0) {
    (**(code **)(*param_1 + 0x34))(param_1,param_1);
  }
  return;
}

