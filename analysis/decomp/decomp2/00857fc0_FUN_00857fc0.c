// 00857fc0 FUN_00857fc0 size=92

void FUN_00857fc0(void)

{
  DWORD DVar1;
  
  if (DAT_008c5bf4 != (HHOOK)0x0) {
    UnhookWindowsHookEx(DAT_008c5bf4);
  }
  DAT_008c5bf4 = (HHOOK)0x0;
  if (DAT_008c5bf8 != (HANDLE)0x0) {
    SetEvent(DAT_008c5bf0);
    DVar1 = GetCurrentThreadId();
    if (DVar1 != DAT_008c5bec) {
      WaitForSingleObject(DAT_008c5bf8,0xffffffff);
    }
    CloseHandle(DAT_008c5bf8);
    DAT_008c5bf8 = (HANDLE)0x0;
  }
  return;
}

