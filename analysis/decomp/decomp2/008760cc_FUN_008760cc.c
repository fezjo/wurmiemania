// 008760cc FUN_008760cc size=14

void FUN_008760cc(int *param_1,char param_2)

{
  if (param_2 != (char)param_1[0x12]) {
    *(char *)(param_1 + 0x12) = param_2;
    FUN_00875dac(param_1);
  }
  return;
}

