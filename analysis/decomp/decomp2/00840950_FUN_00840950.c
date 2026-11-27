// 00840950 FUN_00840950 size=23

void FUN_00840950(int *param_1,LPRECT param_2)

{
  HWND hWnd;
  
  hWnd = (HWND)FUN_00840888(param_1);
  GetClientRect(hWnd,param_2);
  return;
}

