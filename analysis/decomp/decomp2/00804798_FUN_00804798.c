// 00804798 FUN_00804798 size=127

void FUN_00804798(undefined4 param_1,undefined4 param_2,DWORD param_3)

{
  HANDLE pvVar1;
  char *lpBuffer;
  undefined *lpBuffer_00;
  DWORD DVar2;
  DWORD *lpNumberOfBytesWritten;
  DWORD *lpNumberOfBytesWritten_00;
  LPOVERLAPPED p_Var3;
  DWORD local_4;
  
  local_4 = param_3;
  if (DAT_008c5048 == '\0') {
    if (DAT_008c2034 == '\0') {
      MessageBoxA((HWND)0x0,s_Runtime_error_at_00000000_008c209c,s_Error_008c2094,0);
    }
    return;
  }
  if ((DAT_008c521c == -0x284e) && (DAT_008c5224 != 0)) {
    (*DAT_008c5234)(&DAT_008c5218);
  }
  lpNumberOfBytesWritten = &local_4;
  lpNumberOfBytesWritten_00 = &local_4;
  p_Var3 = (LPOVERLAPPED)0x0;
  DVar2 = 0x1e;
  lpBuffer = s_Runtime_error_at_00000000_008c209c;
  pvVar1 = GetStdHandle(0xfffffff5);
  WriteFile(pvVar1,lpBuffer,DVar2,lpNumberOfBytesWritten,p_Var3);
  p_Var3 = (LPOVERLAPPED)0x0;
  DVar2 = 2;
  lpBuffer_00 = &DAT_00804820;
  pvVar1 = GetStdHandle(0xfffffff5);
  WriteFile(pvVar1,lpBuffer_00,DVar2,lpNumberOfBytesWritten_00,p_Var3);
  return;
}

