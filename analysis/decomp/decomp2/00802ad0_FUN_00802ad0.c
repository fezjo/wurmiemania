// 00802ad0 FUN_00802ad0 size=37

void FUN_00802ad0(void)

{
  BOOL BVar1;
  LARGE_INTEGER local_8;
  
  BVar1 = QueryPerformanceCounter(&local_8);
  if (BVar1 == 0) {
    DAT_008c2008 = GetTickCount();
    return;
  }
  DAT_008c2008 = local_8.s.LowPart;
  return;
}

