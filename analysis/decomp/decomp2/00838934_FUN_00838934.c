// 00838934 FUN_00838934 size=50

HANDLE FUN_00838934(POINT *param_1)

{
  DWORD DVar1;
  undefined4 uVar2;
  HWND hWnd;
  DWORD extraout_ECX;
  DWORD extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  HANDLE pvVar3;
  
  hWnd = WindowFromPoint(*param_1);
  pvVar3 = (HANDLE)0x0;
  DVar1 = extraout_ECX;
  uVar2 = extraout_EDX;
  while ((hWnd != (HWND)0x0 && (pvVar3 = FUN_00836f9c(hWnd,uVar2,DVar1), pvVar3 == (HANDLE)0x0))) {
    hWnd = GetParent(hWnd);
    DVar1 = extraout_ECX_00;
    uVar2 = extraout_EDX_00;
  }
  return pvVar3;
}

