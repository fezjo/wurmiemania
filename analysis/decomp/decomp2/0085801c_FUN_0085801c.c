// 0085801c FUN_0085801c size=46

bool FUN_0085801c(void)

{
  BOOL BVar1;
  undefined4 local_8;
  int local_4;
  
  local_8 = 8;
  BVar1 = SystemParametersInfoA(0x48,8,&local_8,0);
  if (BVar1 == 0) {
    return false;
  }
  return local_4 != 0;
}

