// 00853984 FUN_00853984 size=121

void FUN_00853984(int *param_1)

{
  HWND pHVar1;
  HMENU pHVar2;
  HMENU wParam;
  LPARAM lParam;
  
  if ((*(char *)((int)param_1 + 0x22f) == '\x02') && (param_1[0x95] != 0)) {
    wParam = (HMENU)0x0;
    if ((int *)param_1[0x92] != (int *)0x0) {
      wParam = (HMENU)(**(code **)(*(int *)param_1[0x92] + 0x34))();
    }
    lParam = 0;
    if (param_1[0x96] != 0) {
      lParam = FUN_0084a038(param_1[0x96]);
    }
    pHVar1 = (HWND)FUN_00840888(param_1);
    pHVar2 = GetMenu(pHVar1);
    SendMessageA((HWND)param_1[0x95],0x230,(WPARAM)wParam,lParam);
    if (wParam != pHVar2) {
      pHVar1 = (HWND)FUN_00840888(param_1);
      DrawMenuBar(pHVar1);
    }
  }
  return;
}

