// 00875f94 FUN_00875f94 size=14

void FUN_00875f94(int *param_1,char param_2)

{
  if (param_2 != (char)param_1[8]) {
    *(char *)(param_1 + 8) = param_2;
    FUN_00875dac(param_1);
  }
  return;
}

