// 0080a648 FUN_0080a648 size=79

void FUN_0080a648(void)

{
  LPSYSTEMTIME lpSystemTime;
  float10 in_ST0;
  _SYSTEMTIME local_18;
  double local_8;
  
  lpSystemTime = &local_18;
  GetLocalTime(lpSystemTime);
  FUN_0080a450(CONCAT22((short)((uint)lpSystemTime >> 0x10),local_18.wYear),local_18.wMonth,
               local_18.wDay);
  local_8 = (double)in_ST0;
  FUN_0080a2b0(local_18.wHour,local_18.wMinute,local_18.wSecond,local_18.wMilliseconds);
  return;
}

