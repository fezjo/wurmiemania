// 008274f8 FUN_008274f8 size=40

void FUN_008274f8(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined1 param_6,undefined1 param_7)

{
  if (*(short *)(param_1 + 0x1a) != 0) {
    (**(code **)(param_1 + 0x18))
              (*(undefined4 *)(param_1 + 0x1c),param_2,param_3,param_4,param_5,param_6,param_7);
  }
  return;
}

