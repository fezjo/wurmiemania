// 00875f0c FUN_00875f0c size=14

void FUN_00875f0c(int *param_1,char param_2)

{
  if (param_2 != (char)param_1[10]) {
    *(char *)(param_1 + 10) = param_2;
    FUN_00875d98(param_1);
  }
  return;
}

