// 00855058 FUN_00855058 size=141

void FUN_00855058(int *param_1,int param_2)

{
  byte bVar1;
  HWND pHVar2;
  BOOL BVar3;
  HWND hWndInsertAfter;
  int X;
  int Y;
  int cx;
  int cy;
  WPARAM wParam;
  UINT UVar4;
  LPARAM lParam;
  
  if (((*(int *)(param_2 + 4) == 2) && (*(char *)((int)param_1 + 0x9b) == '\x01')) &&
     ((*(byte *)(param_1 + 7) & 0x10) == 0)) {
    pHVar2 = (HWND)FUN_00840888(param_1);
    BVar3 = IsIconic(pHVar2);
    if (BVar3 == 0) {
      UVar4 = 7;
      cy = 0;
      cx = 0;
      Y = 0;
      X = 0;
      hWndInsertAfter = (HWND)0x0;
      pHVar2 = (HWND)FUN_00840888(param_1);
      SetWindowPos(pHVar2,hWndInsertAfter,X,Y,cx,cy,UVar4);
      lParam = *(LPARAM *)(param_2 + 8);
      wParam = *(WPARAM *)(param_2 + 4);
      UVar4 = 0xa2;
      pHVar2 = (HWND)FUN_00840888(param_1);
      PostMessageA(pHVar2,UVar4,wParam,lParam);
      if (*(char *)((int)param_1 + 0x22e) == '\0') {
        return;
      }
      bVar1 = (**(code **)(*param_1 + 0x54))();
      FUN_0083a748(param_1,bVar1 ^ 1,-1);
      return;
    }
  }
  FUN_0083b770(param_1,param_2);
  return;
}

