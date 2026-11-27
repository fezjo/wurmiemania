// 0086e5ac FUN_0086e5ac size=42

void FUN_0086e5ac(int param_1)

{
  if (DAT_008c3544 == '\0') {
    FUN_0086d8b4();
    if (*(short *)(param_1 + 0x1a) != 0) {
      (**(code **)(param_1 + 0x18))(*(undefined4 *)(param_1 + 0x1c),param_1,param_1 + 8);
    }
    FUN_0086d800();
  }
  return;
}

