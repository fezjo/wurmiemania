// 00827298 FUN_00827298 size=24

void FUN_00827298(int param_1)

{
  *(undefined1 *)(param_1 + 0x20) = 1;
  if (*(short *)(param_1 + 0x12) != 0) {
    (**(code **)(param_1 + 0x10))(*(undefined4 *)(param_1 + 0x14),param_1);
  }
  return;
}

