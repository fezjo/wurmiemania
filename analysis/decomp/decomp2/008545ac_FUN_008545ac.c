// 008545ac FUN_008545ac size=66

void FUN_008545ac(int *param_1)

{
  WPARAM wParam;
  LPARAM lParam;
  
  if ((*(byte *)(param_1 + 0xbd) & 0x10) == 0) {
    FUN_0083dc7c((int)param_1);
  }
  else {
    lParam = 0;
    wParam = FUN_00840888(param_1);
    SendMessageA(*(HWND *)(*(int *)(DAT_008c5bdc + 0x44) + 0x254),0x221,wParam,lParam);
  }
  param_1[0x95] = 0;
  return;
}

