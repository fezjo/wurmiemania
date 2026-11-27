// 00882f08 FUN_00882f08 size=28

void FUN_00882f08(int *param_1,int param_2)

{
  if (param_2 != param_1[0xd]) {
    param_1[0xd] = param_2;
    if (param_2 < 1) {
      param_1[0xd] = 1;
    }
    (**(code **)(*param_1 + 0x34))(param_1,param_1);
  }
  return;
}

