// 00875d98 FUN_00875d98 size=18

void FUN_00875d98(int *param_1)

{
  *(byte *)((int)param_1 + 0x21) = *(byte *)((int)param_1 + 0x21) | 1;
  (**(code **)(*param_1 + 0x10))(param_1,param_1);
  return;
}

