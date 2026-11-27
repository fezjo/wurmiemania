// 0085a384 FUN_0085a384 size=68

void FUN_0085a384(int param_1)

{
  bool bVar1;
  HWND pHVar2;
  BOOL BVar3;
  int nCmdShow;
  
  if (*(int *)(param_1 + 0x84) != 0) {
    bVar1 = FUN_00840b60(*(int *)(param_1 + 0x84));
    if (bVar1) {
      pHVar2 = (HWND)FUN_00840888(*(int **)(param_1 + 0x84));
      BVar3 = IsWindowVisible(pHVar2);
      if (BVar3 != 0) {
        nCmdShow = 0;
        pHVar2 = (HWND)FUN_00840888(*(int **)(param_1 + 0x84));
        ShowWindow(pHVar2,nCmdShow);
      }
    }
  }
  return;
}

