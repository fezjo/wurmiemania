// 00836f68 FUN_00836f68 size=49

LRESULT FUN_00836f68(HWND param_1,undefined4 param_2,DWORD param_3)

{
  DWORD DVar1;
  LRESULT LVar2;
  DWORD local_8;
  
  local_8 = param_3;
  DVar1 = GetWindowThreadProcessId(param_1,&local_8);
  if (DVar1 != 0) {
    DVar1 = GetCurrentProcessId();
    if (DVar1 == local_8) {
      LVar2 = SendMessageA(param_1,DAT_008c5b54,0,0);
      return LVar2;
    }
  }
  return 0;
}

