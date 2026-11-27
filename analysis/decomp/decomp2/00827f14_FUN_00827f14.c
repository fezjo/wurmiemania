// 00827f14 FUN_00827f14 size=34

void FUN_00827f14(int param_1)

{
  if (*(short *)(param_1 + 0x12) != 0) {
    (**(code **)(param_1 + 0x10))(*(undefined4 *)(param_1 + 0x14),param_1);
  }
  if (*(int *)(param_1 + 0x18) != 0) {
    (**(code **)(**(int **)(param_1 + 0x18) + 0xc))();
  }
  return;
}

