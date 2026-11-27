// 008924bc FUN_008924bc size=17

void FUN_008924bc(int param_1,int param_2)

{
  if (param_2 != *(int *)(param_1 + 0x40)) {
    *(int *)(param_1 + 0x40) = param_2;
    *(byte *)(param_1 + 0x3e) = *(byte *)(param_1 + 0x3e) | 2;
  }
  return;
}

