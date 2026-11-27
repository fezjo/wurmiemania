// 00875fb4 FUN_00875fb4 size=14

void FUN_00875fb4(int *param_1,char param_2)

{
  if (param_2 != (char)param_1[7]) {
    *(char *)(param_1 + 7) = param_2;
    FUN_00875dac(param_1);
  }
  return;
}

