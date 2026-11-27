// 0084bafc FUN_0084bafc size=16

void FUN_0084bafc(int *param_1,int param_2)

{
  if (param_2 != param_1[0x10]) {
    param_1[0x10] = param_2;
    (**(code **)(*param_1 + 0x3c))(param_1,1);
  }
  return;
}

