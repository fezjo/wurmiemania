// 00892444 FUN_00892444 size=46

void FUN_00892444(int param_1,int param_2)

{
  if (param_2 != *(int *)(param_1 + 0x34)) {
    *(int *)(param_1 + 0x34) = param_2;
    if (param_2 == 0) {
      FUN_00804934((int *)(param_1 + 0x30));
    }
    else {
      FUN_00804988((int *)(param_1 + 0x30),*(undefined4 **)(param_2 + 8));
    }
    *(byte *)(param_1 + 0x3e) = *(byte *)(param_1 + 0x3e) | 2;
  }
  return;
}

