// 008572a0 FUN_008572a0 size=75

void FUN_008572a0(int param_1)

{
  if ((*(int *)(param_1 + 0x68) != *(int *)(param_1 + 0x74)) &&
     (*(int *)(param_1 + 0x74) = *(int *)(param_1 + 0x68), *(short *)(param_1 + 0x9a) != 0)) {
    (**(code **)(param_1 + 0x98))(*(undefined4 *)(param_1 + 0x9c),param_1);
  }
  if ((*(int *)(param_1 + 100) != *(int *)(param_1 + 0x70)) &&
     (*(int *)(param_1 + 0x70) = *(int *)(param_1 + 100), *(short *)(param_1 + 0x92) != 0)) {
    (**(code **)(param_1 + 0x90))(*(undefined4 *)(param_1 + 0x94),param_1);
  }
  return;
}

