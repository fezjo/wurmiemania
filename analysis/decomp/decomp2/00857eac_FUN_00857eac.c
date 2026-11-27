// 00857eac FUN_00857eac size=92

void FUN_00857eac(void)

{
  HANDLE pvVar1;
  DWORD DVar2;
  tagPOINT local_c;
  
  DAT_008c5bec = GetCurrentThreadId();
  while( true ) {
    DVar2 = WaitForSingleObject(DAT_008c5bf0,100);
    if (DVar2 != 0x102) break;
    if ((DAT_008c5bdc != 0) && (*(int *)(DAT_008c5bdc + 0x60) != 0)) {
      GetCursorPos(&local_c);
      pvVar1 = FUN_00838934(&local_c);
      if (pvVar1 == (HANDLE)0x0) {
        FUN_0085a3c8(DAT_008c5bdc);
      }
    }
  }
  return;
}

