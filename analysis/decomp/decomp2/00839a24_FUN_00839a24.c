// 00839a24 FUN_00839a24 size=20

void FUN_00839a24(int param_1,undefined4 param_2)

{
  if ((*(byte *)(param_1 + 0x1c) & 1) == 0) {
    *(undefined1 *)(param_1 + 0x150) = 1;
  }
  *(undefined4 *)(param_1 + 0x158) = param_2;
  return;
}

