// 00840968 FUN_00840968 size=64

void FUN_00840968(int *param_1)

{
  bool bVar1;
  HWND hWnd;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  HWND hWndInsertAfter;
  int X;
  int Y;
  int cx;
  int cy;
  UINT uFlags;
  
  if ((*(byte *)(param_1 + 7) & 1) == 0) {
    bVar1 = FUN_00840b60((int)param_1);
    if (bVar1) {
      uFlags = 0x16;
      cy = param_1[0x13];
      cx = param_1[0x12];
      Y = 0;
      X = 0;
      hWndInsertAfter = (HWND)0x0;
      hWnd = (HWND)FUN_00840888(param_1);
      SetWindowPos(hWnd,hWndInsertAfter,X,Y,cx,cy,uFlags);
      FUN_00803d80(param_1,extraout_EDX,extraout_ECX);
    }
  }
  return;
}

