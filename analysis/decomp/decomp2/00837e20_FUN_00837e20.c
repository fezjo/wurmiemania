// 00837e20 FUN_00837e20 size=96

bool FUN_00837e20(HWND param_1,undefined4 param_2,DWORD param_3)

{
  ATOM AVar1;
  DWORD DVar2;
  LPCSTR lpString;
  HANDLE pvVar3;
  LRESULT LVar4;
  DWORD extraout_ECX;
  undefined4 extraout_EDX;
  bool bVar5;
  DWORD local_c;
  
  bVar5 = false;
  if (param_1 != (HWND)0x0) {
    local_c = param_3;
    DVar2 = GetWindowThreadProcessId(param_1,&local_c);
    if (DVar2 != 0) {
      DVar2 = GetCurrentProcessId();
      if (DVar2 == local_c) {
        lpString = FUN_00804df4(DAT_008c5b4c);
        AVar1 = GlobalFindAtomA(lpString);
        if (AVar1 == DAT_008c5b48) {
          pvVar3 = GetPropA(param_1,(LPCSTR)(uint)DAT_008c5b48);
          bVar5 = pvVar3 != (HANDLE)0x0;
        }
        else {
          LVar4 = FUN_00836f68(param_1,extraout_EDX,extraout_ECX);
          bVar5 = LVar4 != 0;
        }
      }
    }
  }
  return bVar5;
}

