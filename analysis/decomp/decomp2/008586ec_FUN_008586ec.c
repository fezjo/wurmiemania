// 008586ec FUN_008586ec size=44

void FUN_008586ec(int param_1)

{
  *(int *)(param_1 + 0xb8) = *(int *)(param_1 + 0xb8) + 1;
  if ((*(int *)(param_1 + 0xb8) == 1) && (*(short *)(param_1 + 0xe2) != 0)) {
    (**(code **)(param_1 + 0xe0))(*(undefined4 *)(param_1 + 0xe4),param_1);
  }
  return;
}

