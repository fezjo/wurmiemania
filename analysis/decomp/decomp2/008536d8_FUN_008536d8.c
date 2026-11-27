// 008536d8 FUN_008536d8 size=51

HANDLE FUN_008536d8(int param_1)

{
  HANDLE pvVar1;
  HWND pHVar2;
  DWORD extraout_ECX;
  undefined4 extraout_EDX;
  
  pvVar1 = (HANDLE)0x0;
  if ((*(char *)(param_1 + 0x22f) == '\x02') && (*(int *)(param_1 + 0x254) != 0)) {
    pHVar2 = (HWND)SendMessageA(*(HWND *)(param_1 + 0x254),0x229,0,0);
    pvVar1 = FUN_00836f9c(pHVar2,extraout_EDX,extraout_ECX);
  }
  return pvVar1;
}

