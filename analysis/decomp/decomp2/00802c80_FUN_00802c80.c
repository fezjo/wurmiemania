// 00802c80 FUN_00802c80 size=15

undefined4 FUN_00802c80(HANDLE param_1)

{
  BOOL BVar1;
  
  BVar1 = CloseHandle(param_1);
  return CONCAT31((int3)((uint)(BVar1 + -1) >> 8),BVar1 + -1 == 0);
}

