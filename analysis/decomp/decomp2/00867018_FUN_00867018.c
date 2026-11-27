// 00867018 FUN_00867018 size=22

bool FUN_00867018(void)

{
  FARPROC pFVar1;
  
  pFVar1 = GetProcAddress(DAT_008c8544,"glResizeBuffersMESA");
  return pFVar1 != (FARPROC)0x0;
}

