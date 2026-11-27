// 00853d80 FUN_00853d80 size=63

void FUN_00853d80(int *param_1,byte param_2)

{
  HWND hWnd;
  int nCmdShow;
  
  if (((param_2 != *(byte *)((int)param_1 + 0x22b)) &&
      (*(byte *)((int)param_1 + 0x22b) = param_2, (*(byte *)(param_1 + 7) & 0x10) == 0)) &&
     (*(char *)((int)param_1 + 0x1a6) != '\0')) {
    nCmdShow = *(int *)(&DAT_008c2db4 + (uint)param_2 * 4);
    hWnd = (HWND)FUN_00840888(param_1);
    ShowWindow(hWnd,nCmdShow);
  }
  return;
}

