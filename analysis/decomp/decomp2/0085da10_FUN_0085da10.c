// 0085da10 FUN_0085da10 size=102

void FUN_0085da10(int param_1)

{
  if (*(int *)(param_1 + 0x2024) != 0) {
    (**(code **)(**(int **)(param_1 + 0x2024) + 0x20))();
  }
  *(undefined1 *)(param_1 + 0x2037) = 0;
  *(undefined4 *)(param_1 + 8) = 0;
  FUN_0085c800(*(int *)(param_1 + 0x2030));
  FUN_008062d4((int *)(param_1 + 0x2024));
  FUN_008062d4((int *)(param_1 + 0x2028));
  *(undefined1 *)(param_1 + 0x2036) = 0;
  *(undefined4 *)(param_1 + 0x2038) = DAT_0085da78;
  *(undefined1 *)(param_1 + 0x203c) = DAT_0085da7c;
  return;
}

