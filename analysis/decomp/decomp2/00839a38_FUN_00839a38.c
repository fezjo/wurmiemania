// 00839a38 FUN_00839a38 size=35

void FUN_00839a38(int param_1,undefined4 *param_2)

{
  if ((*(byte *)(param_1 + 0x1c) & 1) == 0) {
    *(undefined1 *)(param_1 + 0x150) = 0;
  }
  FUN_00804988((int *)(param_1 + 0x154),param_2);
  return;
}

