// 00857f4c FUN_00857f4c size=115

void FUN_00857f4c(undefined4 param_1,undefined4 param_2,DWORD param_3)

{
  DWORD dwThreadId;
  DWORD DStack_4;
  
  if (*(char *)(DAT_008c5bdc + 0xa5) == '\0') {
    DStack_4 = param_3;
    if (DAT_008c5bf4 == (HHOOK)0x0) {
      dwThreadId = GetCurrentThreadId();
      DAT_008c5bf4 = SetWindowsHookExA(3,FUN_00857f08,(HINSTANCE)0x0,dwThreadId);
    }
    if (DAT_008c5bf0 == (HANDLE)0x0) {
      DAT_008c5bf0 = CreateEventA((LPSECURITY_ATTRIBUTES)0x0,0,0,(LPCSTR)0x0);
    }
    if (DAT_008c5bf8 == (HANDLE)0x0) {
      DAT_008c5bf8 = CreateThread((LPSECURITY_ATTRIBUTES)0x0,1000,FUN_00857eac,(LPVOID)0x0,0,
                                  &DStack_4);
    }
  }
  return;
}

