// 00882f24 FUN_00882f24 size=28

void FUN_00882f24(int *param_1,int param_2)

{
  if (param_2 != param_1[0xe]) {
    param_1[0xe] = param_2;
    if (param_2 < 1) {
      param_1[0xe] = 1;
    }
    (**(code **)(*param_1 + 0x34))(param_1,param_1);
  }
  return;
}

