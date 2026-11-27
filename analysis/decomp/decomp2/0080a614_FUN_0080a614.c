// 0080a614 FUN_0080a614 size=50

void FUN_0080a614(void)

{
  _SYSTEMTIME local_10;
  
  GetLocalTime(&local_10);
  FUN_0080a2b0(local_10.wHour,local_10.wMinute,local_10.wSecond,local_10.wMilliseconds);
  return;
}

