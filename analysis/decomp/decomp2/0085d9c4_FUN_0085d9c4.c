// 0085d9c4 FUN_0085d9c4 size=76

void FUN_0085d9c4(int param_1)

{
  HWND pHVar1;
  HWND pHVar2;
  
  if (*(char *)(*(int *)(param_1 + 0x202c) + 0x30) != '\0') {
    pHVar1 = (HWND)FUN_00840888(*(int **)(*(int *)(param_1 + 0x202c) + 0x3c));
    pHVar2 = GetForegroundWindow();
    if (pHVar1 != pHVar2) {
      return;
    }
  }
  if (*(int *)(param_1 + 0x2024) != 0) {
    (**(code **)(**(int **)(param_1 + 0x2024) + 0x1c))();
  }
  FUN_0085c760(*(int *)(param_1 + 0x2030));
  return;
}

