// 00875fa4 FUN_00875fa4 size=14

void FUN_00875fa4(int *param_1,char param_2)

{
  if (param_2 != *(char *)((int)param_1 + 0x1f)) {
    *(char *)((int)param_1 + 0x1f) = param_2;
    FUN_00875dac(param_1);
  }
  return;
}

