// 00837e80 FUN_00837e80 size=44

HWND FUN_00837e80(POINT *param_1)

{
  DWORD DVar1;
  undefined4 uVar2;
  bool bVar3;
  HWND hWnd;
  DWORD extraout_ECX;
  DWORD extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  
  hWnd = WindowFromPoint(*param_1);
  DVar1 = extraout_ECX;
  uVar2 = extraout_EDX;
  while ((hWnd != (HWND)0x0 && (bVar3 = FUN_00837e20(hWnd,uVar2,DVar1), !bVar3))) {
    hWnd = GetParent(hWnd);
    DVar1 = extraout_ECX_00;
    uVar2 = extraout_EDX_00;
  }
  return hWnd;
}

