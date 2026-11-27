// 00856230 FUN_00856230 size=27

void FUN_00856230(int *param_1)

{
  HWND hWnd;
  UINT Msg;
  WPARAM wParam;
  LPARAM lParam;
  
  lParam = 0;
  wParam = 0;
  Msg = 0xb021;
  hWnd = (HWND)FUN_00840888(param_1);
  PostMessageA(hWnd,Msg,wParam,lParam);
  return;
}

