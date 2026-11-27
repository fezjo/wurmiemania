// 008374c8 FUN_008374c8 size=24

HWND FUN_008374c8(void)

{
  HWND hWnd;
  
  hWnd = FUN_00822bd8();
  SetCapture(hWnd);
  return hWnd;
}

