// 0085a3c8 FUN_0085a3c8 size=39

void FUN_0085a3c8(int param_1)

{
  if (*(int *)(param_1 + 0x60) != 0) {
    FUN_0085a384(param_1);
    *(undefined4 *)(param_1 + 0x60) = 0;
    *(undefined1 *)(param_1 + 0x58) = 0;
    FUN_00857fc0();
    FUN_0085a214(param_1);
  }
  return;
}

