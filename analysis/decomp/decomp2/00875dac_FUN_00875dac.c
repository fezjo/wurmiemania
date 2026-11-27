// 00875dac FUN_00875dac size=18

void FUN_00875dac(int *param_1)

{
  *(byte *)((int)param_1 + 0x21) = *(byte *)((int)param_1 + 0x21) | 2;
  (**(code **)(*param_1 + 0x10))(param_1,param_1);
  return;
}

