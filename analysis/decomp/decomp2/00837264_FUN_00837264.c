// 00837264 FUN_00837264 size=40

HANDLE FUN_00837264(void)

{
  HWND pHVar1;
  HANDLE pvVar2;
  DWORD extraout_ECX;
  undefined4 extraout_EDX;
  
  pHVar1 = GetCapture();
  pvVar2 = FUN_00836f9c(pHVar1,extraout_EDX,extraout_ECX);
  if (((pvVar2 != (HANDLE)0x0) && (DAT_008c2bcc != (HANDLE)0x0)) &&
     (pvVar2 == *(HANDLE *)((int)DAT_008c2bcc + 0x30))) {
    pvVar2 = DAT_008c2bcc;
  }
  return pvVar2;
}

