// 00840840 FUN_00840840 size=33

undefined4 FUN_00840840(int param_1)

{
  HWND pHVar1;
  
  if (*(int *)(param_1 + 0x180) != 0) {
    pHVar1 = GetFocus();
    if (pHVar1 == *(HWND *)(param_1 + 0x180)) {
      return CONCAT31((int3)((uint)pHVar1 >> 8),1);
    }
  }
  return 0;
}

