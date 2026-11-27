// 00870ee8 FUN_00870ee8 size=17

bool FUN_00870ee8(LARGE_INTEGER *param_1)

{
  BOOL BVar1;
  
  BVar1 = QueryPerformanceFrequency(param_1);
  return (bool)('\x01' - (BVar1 == 0));
}

