// 0084baec FUN_0084baec size=16

void FUN_0084baec(int *param_1,char param_2)

{
  if (param_2 != *(char *)((int)param_1 + 0x3e)) {
    *(char *)((int)param_1 + 0x3e) = param_2;
    (**(code **)(*param_1 + 0x3c))(param_1,1);
  }
  return;
}

