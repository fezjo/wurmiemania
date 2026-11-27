// 00885d94 FUN_00885d94 size=76

void FUN_00885d94(int *param_1)

{
  HWND hWnd;
  HDC pHVar1;
  
  FUN_0083d840(param_1);
  if (*(char *)((int)param_1 + 0x229) != '\0') {
    FUN_00881f08(param_1[0x82],param_1[0x12],param_1[0x13]);
    hWnd = (HWND)FUN_00840888(param_1);
    pHVar1 = GetDC(hWnd);
    param_1[0x84] = (int)pHVar1;
    FUN_00881cd4(param_1[0x82],pHVar1,'\0');
  }
  return;
}

