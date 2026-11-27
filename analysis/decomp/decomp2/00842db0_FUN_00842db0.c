// 00842db0 FUN_00842db0 size=20

void FUN_00842db0(int param_1)

{
  *(int *)(param_1 + 0x6c) = *(int *)(param_1 + 0x6c) + -1;
  if (*(int *)(param_1 + 0x6c) < 1) {
    *(undefined4 *)(param_1 + 0x6c) = 0;
    FUN_00844630(param_1);
  }
  return;
}

