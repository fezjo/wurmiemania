// 0087e008 FUN_0087e008 size=37

void FUN_0087e008(int *param_1)

{
  if ((*(byte *)(param_1 + 0x15) & 1) == 0) {
    *(byte *)(param_1 + 0x15) = *(byte *)(param_1 + 0x15) | 1;
    FUN_0087dfc0((int)param_1);
    if ((*(byte *)(param_1 + 7) & 1) == 0) {
      (**(code **)(*param_1 + 0x34))(param_1,param_1);
    }
  }
  return;
}

