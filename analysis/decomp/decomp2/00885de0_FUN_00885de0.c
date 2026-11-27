// 00885de0 FUN_00885de0 size=60

void FUN_00885de0(int *param_1)

{
  HWND hWnd;
  HDC hDC;
  
  FUN_00881ecc(param_1[0x82]);
  if (param_1[0x84] != 0) {
    hDC = (HDC)param_1[0x84];
    hWnd = (HWND)FUN_00840888(param_1);
    ReleaseDC(hWnd,hDC);
    param_1[0x84] = 0;
  }
  FUN_0083dc24(param_1);
  return;
}

