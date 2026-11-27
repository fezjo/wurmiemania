// 00854bb8 FUN_00854bb8 size=73

void FUN_00854bb8(UINT param_1,int *param_2,int *param_3)

{
  int *piVar1;
  undefined4 uVar2;
  HWND hWnd;
  WPARAM wParam;
  LPARAM lParam;
  
  if (param_2 != (int *)0x0) {
    while ((piVar1 = (int *)param_2[0xc], piVar1 != (int *)0x0 &&
           (uVar2 = FUN_00803d10(param_2,(int)PTR_PTR_0084f0ac), (char)uVar2 == '\0'))) {
      param_2 = piVar1;
    }
    if ((param_2 != (int *)0x0) && (param_3 != param_2)) {
      lParam = 0;
      wParam = 0;
      hWnd = (HWND)FUN_00840888(param_2);
      SendMessageA(hWnd,param_1,wParam,lParam);
    }
  }
  return;
}

